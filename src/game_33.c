/**
 *    Name:        game_33.c
 *    Description: the game's functions, part 33 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    30-11-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

void func_05C52C(void)
{
	uint8_t d7 = 0;
	uint16_t d7_2 = 0;

	unk_106157 = 0x10u;
	unk_106185 = 0u;
	unk_10615C = object_frames_06afc0_ADDRESS;
	d7 = 0x94u;
	func_00B18C(d7, 0u);
	d7_2 = 0u;
	func_05AE3A(d7_2);
	unk_10400B++;
}

void func_05C55E(void)
{
	uint16_t d7 = 0;

	if (unk_1060AC == 0u)
	{
		unk_104136++;
		d7 = 6u;
		func_002666(d7);
		unk_10400B++;
	}
}

void func_05C57E(void)
{
	if (unk_104136 == 0u)
	{
		unk_105800 = 0u;
		unk_10400B++;
	}
}

void func_05C594(void)
{
	uint32_t carry = 0;
	uint16_t d7_2 = 0;
	uint32_t d7 = 0;

	d7 = unk_106157;
	func_05BED0(&d7, &carry);
	if (carry == 0u)
	{
		d7_2 = unk_106157;
		func_05AE0A(d7_2);
		unk_10400B++;
	}
}

void func_05C5BC(void)
{
	uint16_t d7 = 0;

	if (unk_1060AC == 0u)
	{
		d7 = 0x81u;
		func_05AE3A(d7);
		unk_10400B++;
	}
}

void func_05C5D6(void)
{
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;

	if (unk_1060AC == 0u)
	{
		a6 = fade_06f27e_ADDRESS;
		func_00CCA0(a6, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7);
		unk_10400B++;
	}
}

void func_05C5F2(void)
{
	uint32_t carry = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	func_00CD40(&ignored, &ignored_2, &ignored_3, &carry);
	if (carry)
	{
		a6 = colour_cycles_010f7a_ADDRESS;
		func_00CDE0(a6);
		unk_10400A = 0xB0u;
		unk_10400B++;
	}
}

void func_05C616(void)
{
	uint16_t d7 = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	func_00CEA4(&ignored, &ignored_2);
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 != 1u)
		return;
	a6 = colour_cycles_010f7a_ADDRESS;
	func_00CE6A(a6);
	unk_106157++;
	d7 = 0u;
	func_05AE3A(d7);
	unk_10400B++;
}

void func_05C63A(void)
{
	uint32_t a6 = 0;

	if (unk_1060AC == 0u)
	{
		a6 = colour_cycles_011074_ADDRESS;
		func_00CDE0(a6);
		unk_10400C = 1u;
		unk_10400D = 0x42u;
		unk_10400B++;
	}
}

void func_05C65E(void)
{
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;
	uint32_t unk_10400C_halfword = 0;

	func_00CEA4(&ignored, &ignored_2);
	t1 = (((uint32_t)unk_10400C << 8u) | unk_10400D);
	unk_10400C_halfword = t1 - 1u;
	unk_10400C = (uint8_t)(unk_10400C_halfword >> 8u);
	unk_10400D = (uint8_t)unk_10400C_halfword;
	if (t1 == 1u)
		unk_10400B++;
}

void func_05C674(void)
{
	uint32_t a1 = 0, ignored = 0, ignored_2 = 0;

	func_00CEA4(&ignored, &ignored_2);
	unk_1040F8 += (uint32_t)(int16_t)unk_106114 << 8;
	unk_104100 += (uint32_t)(int16_t)unk_106116 << 8;
	unk_10612E += unk_1061A0;
	unk_106130 += unk_1061A0;
	if ((int16_t)(uint16_t)(unk_1040F8 >> 16u) < (int16_t)unk_10611A)
		return;
	io_write16(SPRITES_180078, 0xFFFCu);
	io_write16(SPRITES_1800F8, 0xFFFCu);
	io_write16(SPRITES_180178, 0xFFFCu);
	a1 = data_06ad78_ADDRESS;
	if (unk_104160 != 0u)
		a1 = data_06ad26_ADDRESS;
	func_05C7CA(a1);
}

void func_05C6F2(void)
{
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint8_t t1 = 0;

	func_00CEA4(&ignored, &ignored_2);
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		a6 = mem_read32(unk_106158);
		func_05C750(a6);
		a6 = fade_06f294_ADDRESS;
		func_00CCA0(a6, &ignored_3, &ignored_4, &ignored, &ignored_2, &ignored_5, &ignored_6, &ignored_7);
		unk_10400B++;
	}
}

void func_05C722(void)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	func_00CEA4(&ignored, &ignored_2);
	func_00CD40(&ignored, &ignored_3, &ignored_4, &carry);
	if (carry)
	{
		unk_106185 = 1u;
		unk_10400A = (uint8_t)mem_read16(unk_106158 + 4u);
		unk_10400B++;
	}
}

void func_05C750(uint32_t a6)
{
	uint8_t d6 = 0, d7 = 0;
	uint32_t a4 = 0;

	for (;;)
	{
		a4 = mem_read32(a6);
		a6 += 4u;
		d7 = mem_read8(a6);
		a6++;
		for (;;)
		{
			d6 = mem_read8(a6);
			a6++;
			if (d6 == 0x3Fu)
				return;
			if (d6 == 0x2Fu)
				break;
			mem_write8(a4, d7);
			a4++;
			mem_write8(a4, d6 - 0x30u);
			a4++;
		}
	}
}

void func_05C76E(uint32_t a6)
{
	uint8_t d6 = 0, d7 = 0;
	uint32_t a4 = 0;

	for (;;)
	{
		a4 = mem_read32(a6);
		a6 += 4u;
		d7 = mem_read8(a6);
		a6++;
		for (;;)
		{
			d6 = mem_read8(a6);
			a6++;
			if (d6 == 0x3Fu)
				return;
			if (d6 == 0x2Fu)
				break;
			mem_write8(a4, d7);
			a4++;
			mem_write8(a4, 0x10u);
			a4++;
		}
	}
}

void func_05C788(void)
{
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint8_t t1 = 0;

	func_00CEA4(&ignored, &ignored_2);
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		a6 = fade_06f2aa_ADDRESS;
		func_00CCA0(a6, &ignored_3, &ignored_4, &ignored, &ignored_2, &ignored_5, &ignored_6, &ignored_7);
		unk_10400B++;
	}
}

void func_05C7AA(void)
{
	uint32_t carry = 0;
	uint32_t a1 = 0, a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	func_00CEA4(&ignored, &ignored_2);
	func_00CD40(&ignored, &ignored_3, &ignored_4, &carry);
	if (carry == 0u)
		return;
	a1 = unk_106158;
	a6 = mem_read32(a1);
	a1 += 6u;
	func_05C76E(a6);
	func_05C7CA(a1);
}

void func_05C7CA(uint32_t a1)
{
	uint16_t d0 = 0;

	d0 = mem_read16(a1);
	a1 += 2u;
	if (d0 == 0xFFFFu)
	{
		unk_10400B++;
		unk_10400A = 0x30u;
		return;
	}
	unk_10400A = (uint8_t)d0;
	unk_106158 = a1;
	unk_10400B = 0xFu;
}

void func_05C7F8(void)
{
	uint16_t d7 = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	func_00CEA4(&ignored, &ignored_2);
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 != 1u)
		return;
	a6 = colour_cycles_011074_ADDRESS;
	func_00CE6A(a6);
	unk_106157++;
	d7 = 0u;
	func_05AE3A(d7);
	unk_10400B++;
}

void func_05C81C(void)
{
	uint32_t a1 = 0, a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	if (unk_1060AC == 0u)
	{
		a1 = SPRITE_RAM + 0x180u;
		func_05C84C(a1);
		func_05CA0E(&ignored, &ignored_2, &ignored_3, &ignored_4);
		a6 = colour_cycles_011086_ADDRESS;
		func_00CDE0(a6);
		unk_10400A = 0x32u;
		unk_10400B++;
	}
}

void func_05C84C(uint32_t a1)
{
	uint16_t count = 0, d1 = 0;
	uint16_t t1 = 0;

	d1 = 0xD0u;
	count = 2u;
	do
	{
		io_write16(a1 + 0x7Cu, d1);
		a1 += 0x80u;
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
}

void func_05C860(void)
{
	uint32_t a1 = 0, a3 = 0, a4 = 0, d6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0, ignored_9 = 0;
	uint8_t t1 = 0;

	func_00CEA4(&ignored, &ignored_2);
	func_05CA0E(&ignored_2, &ignored_3, &ignored_4, &ignored_5);
	a1 = 0x180000u;
	func_05CA84(a1);
	a1 = SPRITE_RAM + 0x180u;
	func_05CA84(a1);
	a1 = SPRITE_RAM + 0x300u;
	func_05CA84(a1);
	a1 = SPRITES_180480;
	func_05CA84(a1);
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		a3 = object_list_069dc0_ADDRESS;
		a4 = SPRITE_RAM + 0x300u;
		d6 = 7u;
		func_05BF08(&ignored_6, &ignored_7, &ignored, &ignored_2, &d6, &a3, &a4, &ignored_8, &ignored_9);
		a1 = SPRITE_RAM + 0x300u;
		func_05C84C(a1);
		func_05CA0E(&ignored_2, &ignored_3, &ignored_4, &ignored_5);
		unk_10400B++;
		unk_10400A = 0x1Fu;
	}
}

void func_05C8CA(void)
{
	uint32_t a1 = 0, a3 = 0, ignored = 0, ignored_10 = 0, ignored_11 = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0, ignored_9 = 0;
	uint8_t t1 = 0;

	func_00CEA4(&ignored, &ignored_2);
	func_05CA0E(&ignored_2, &ignored_3, &ignored_4, &ignored_5);
	a1 = 0x180000u;
	func_05CA84(a1);
	a1 = SPRITE_RAM + 0x180u;
	func_05CA84(a1);
	a1 = SPRITE_RAM + 0x300u;
	func_05CA84(a1);
	a1 = SPRITES_180480;
	func_05CA84(a1);
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		a3 = object_list_069d8c_ADDRESS;
		func_05BF00(&ignored_6, &ignored_7, &ignored, &ignored_2, &ignored_8, &a3, &ignored_9, &ignored_10, &ignored_11);
		a1 = 0x180000u;
		func_05C84C(a1);
		func_05CA0E(&ignored_2, &ignored_3, &ignored_4, &ignored_5);
		unk_10400B++;
		unk_10400A = 0x23u;
	}
}

void func_05C92E(void)
{
	uint32_t a1 = 0, a3 = 0, a4 = 0, d6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0, ignored_9 = 0;
	uint8_t t1 = 0;

	func_00CEA4(&ignored, &ignored_2);
	func_05CA0E(&ignored_2, &ignored_3, &ignored_4, &ignored_5);
	a1 = 0x180000u;
	func_05CA84(a1);
	a1 = SPRITE_RAM + 0x180u;
	func_05CA84(a1);
	a1 = SPRITE_RAM + 0x300u;
	func_05CA84(a1);
	a1 = SPRITES_180480;
	func_05CA84(a1);
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		a3 = object_list_069dda_ADDRESS;
		a4 = SPRITES_180480;
		d6 = 0xAu;
		func_05BF08(&ignored_6, &ignored_7, &ignored, &ignored_2, &d6, &a3, &a4, &ignored_8, &ignored_9);
		a1 = SPRITES_180480;
		func_05C84C(a1);
		func_05CA0E(&ignored_2, &ignored_3, &ignored_4, &ignored_5);
		unk_10400B++;
		unk_10400A = 0x3Cu;
	}
}

void func_05C99A(void)
{
	uint32_t a1 = 0, a3 = 0, ignored = 0, ignored_10 = 0, ignored_11 = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0, ignored_9 = 0;
	uint8_t t1 = 0;

	func_00CEA4(&ignored, &ignored_2);
	func_05CA0E(&ignored_2, &ignored_3, &ignored_4, &ignored_5);
	a1 = 0x180000u;
	func_05CA84(a1);
	a1 = SPRITE_RAM + 0x180u;
	func_05CA84(a1);
	a1 = SPRITE_RAM + 0x300u;
	func_05CA84(a1);
	a1 = SPRITES_180480;
	func_05CA84(a1);
	if (io_read8(SPRITES_180480) == 0u)
	{
		t1 = unk_10400A;
		unk_10400A = t1 - 1u;
		if (t1 == 1u)
		{
			func_05A50C(0u);
			a3 = object_list_069df4_ADDRESS;
			func_05BF00(&ignored_7, &ignored_8, &ignored, &ignored_2, &ignored_6, &a3, &ignored_9, &ignored_10, &ignored_11);
			io_write8(SPRITES_18000F, 4u);
			io_write16(SPRITES_180072, 0x400u);
			unk_10400A = 0xFFu;
			unk_10400B++;
		}
	}
}

void func_05CA0E(uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a1, uint32_t *p_a2)
{
	uint32_t d5 = *p_d5;
	uint32_t a1 = 0;

	a1 = 0x180000u;
	func_05CA2C(a1, p_d4, &d5, p_a2);
	a1 = SPRITE_RAM + 0x180u;
	func_05CA2C(a1, p_d4, &d5, p_a2);
	a1 = SPRITE_RAM + 0x300u;
	func_05CA2C(a1, p_d4, &d5, p_a2);
	a1 = SPRITES_180480;
	func_05CA2C(a1, p_d4, &d5, p_a2);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_a1 = a1;
}

void func_05CA2C(uint32_t a1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a2)
{
	uint32_t d4 = *p_d4;
	uint16_t d5 = (uint16_t)*p_d5;
	uint8_t d1 = 0;
	uint16_t t1 = 0;

	if (io_read8(a1) != 0u)
	{
		t1 = io_read16(a1 + 0x54u);
		d5 = (uint16_t)(t1 - 0x58u);
		if (t1 >= 0x58u)
			d5 = 0u;
		d5 = (uint16_t)(0u - d5);
		if (d5 >= 0x59u)
			d5 = 0x58u;
		*p_a2 = data_05caea_ADDRESS;
		d1 = TABLE8(data_05caea, (uint32_t)(int16_t)d5);
		io_write8(a1 + 0xFu, d1);
		io_write8(a1 + 0x8Fu, d1);
		io_write8(a1 + 0x10Fu, d1);
		d4 = io_read16(a1 + 0x72u);
		d4 = ((d4 << 16) | (d4 >> 16)) + (((uint32_t)(int16_t)io_read16(a1 + 0x70u) * (int16_t)d5) << 8);
		io_write32(a1 + 0x50u, d4);
		io_write32(a1 + 0xD0u, d4);
		io_write32(a1 + 0x150u, d4);
	}
	*p_d4 = d4;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
}

void func_05CA84(uint32_t a1)
{
	uint16_t count = 0;
	uint32_t a2 = 0;
	uint16_t t1 = 0;

	if (io_read8(a1) == 0u)
		return;
	if (io_read16(a1 + 0x54u) < 0x10u)
	{
		if (io_read16(a1 + 0x54u) < 0x58u)
			return;
		a2 = a1;
		count = 0x5Fu;
		do
		{
			io_write16(a2 + 2u, 0u);
			io_write16(a2, 0u);
			t1 = count - 1u;
			count = t1;
			a2 += 4u;
		} while (t1 != 0xFFFFu);
		return;
	}
	if (io_read16(a1 + 0x7Cu) < 0x31u)
	{
		io_write16(a1 + 0x7Eu, 0u);
		io_write16(a1 + 0xFEu, 0u);
		io_write16(a1 + 0x17Eu, 0u);
		if (io_read16(a1 + 0x54u) < 0x58u)
			return;
		a2 = a1;
		count = 0x5Fu;
		do
		{
			io_write16(a2 + 2u, 0u);
			io_write16(a2, 0u);
			t1 = count - 1u;
			count = t1;
			a2 += 4u;
		} while (t1 != 0xFFFFu);
		return;
	}
	if (io_read16(a1 + 0x54u) >= 0x20u)
	{
		io_write16(a1 + 0x7Eu, 0xFFFFu);
		io_write16(a1 + 0xFEu, 0xFFFFu);
		io_write16(a1 + 0x17Eu, 0xFFFFu);
		if (io_read16(a1 + 0x54u) < 0x58u)
			return;
		a2 = a1;
		count = 0x5Fu;
		do
		{
			io_write16(a2 + 2u, 0u);
			io_write16(a2, 0u);
			t1 = count - 1u;
			count = t1;
			a2 += 4u;
		} while (t1 != 0xFFFFu);
		return;
	}
	io_write16(a1 + 0x7Eu, 0xFFFEu);
	io_write16(a1 + 0xFEu, 0xFFFEu);
	io_write16(a1 + 0x17Eu, 0xFFFEu);
	if (io_read16(a1 + 0x54u) < 0x58u)
		return;
	a2 = a1;
	count = 0x5Fu;
	do
	{
		io_write16(a2 + 2u, 0u);
		io_write16(a2, 0u);
		t1 = count - 1u;
		count = t1;
		a2 += 4u;
	} while (t1 != 0xFFFFu);
}

void func_05CB44(void)
{
	uint32_t a1 = 0, a6 = 0, ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	func_00CEA4(&ignored, &ignored_2);
	a1 = SPRITE_RAM;
	if (io_read8(SPRITES_18000F) < 0x20u)
	{
		io_write16(a1 + 0x72u, io_read16(a1 + 0x72u) + 0x40u);
		io_write8(a1 + 0xFu, io_read8(a1 + 0x72u));
		return;
	}
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 != 1u)
		return;
	a6 = colour_cycles_011086_ADDRESS;
	func_00CE6A(a6);
	unk_104009++;
}

void func_05CB96(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t carry = 0;
	uint16_t d0 = 0;
	uint32_t a1 = 0, d6 = 0, d7 = 0;
	uint16_t t1 = 0, t2 = 0;

	for (;;)
	{
		a1 = unk_10610C;
		t1 = unk_106032;
		t2 = mem_read16(a1);
		d0 = (uint16_t)(t2 - t1);
		a1 += 2u;
		if (t1 < t2)
			break;
		func_05CBDC(d0, &d6, &d7, &a1, p_a2, &carry);
		if (carry)
			break;
		unk_10610C = a1;
		*p_d5 = 1u;
		func_05CC30((uint8_t)*p_d5, (uint16_t)d6, (uint16_t)d7, p_d2, p_d3, p_a2, p_a5);
	}
}

void func_05CBBA(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t carry = 0;
	uint16_t d0 = 0;
	uint32_t a1 = 0, d6 = 0, d7 = 0;
	uint16_t t1 = 0, t2 = 0;

	for (;;)
	{
		a1 = unk_106110;
		t1 = (uint16_t)(unk_106036 >> 16u);
		t2 = mem_read16(a1);
		d0 = (uint16_t)(t2 - t1);
		a1 += 2u;
		if (t1 < t2)
			break;
		func_05CBDC(d0, &d6, &d7, &a1, p_a2, &carry);
		if (carry)
			break;
		unk_106110 = a1;
		*p_d5 = 2u;
		func_05CC30((uint8_t)*p_d5, (uint16_t)d6, (uint16_t)d7, p_d2, p_d3, p_a2, p_a5);
	}
}

void func_05CBDC(uint16_t d0, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_carry)
{
	uint32_t a1 = *p_a1;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t count = 0, d0_2 = 0, d1 = 0, d6 = 0, d7 = 0;
	uint32_t a3 = 0;
	uint16_t t1 = 0, t2 = 0;

	d6 = mem_read16(a1);
	d1 = (uint16_t)d0;
	a1 += 2u;
	if ((uint16_t)(unk_1040F8 >> 16u) != 0u)
	{
		if ((int16_t)(uint16_t)(unk_1040F8 >> 16u) < 0)
			d0 = (uint16_t)(0u - d0);
		d6 += d0;
	}
	d7 = mem_read16(a1);
	a1 += 2u;
	if ((uint16_t)(unk_1040FC >> 16u) != 0u)
	{
		if ((int16_t)(uint16_t)(unk_1040FC >> 16u) < 0)
			d1 = (uint16_t)(0u - d1);
		d7 += d1;
	}
	*p_a2 = data_068996_ADDRESS + (int16_t)mem_read16(a1);
	d0_2 = DATA16(*p_a2);
	d0_2 = (uint16_t)((d0_2 & ~0xFFu) | (uint8_t)(d0_2 + 1u));
	a3 = unk_1061D8_ADDRESS;
	d1 = 0x2Du;
	carry = 0u;
	a1 += 2u;
	if (unk_1061D8 != 0u)
	{
		t1 = d1 - 1u;
		count = t1;
		a3 += 0xCu;
		if (t1 != 0xFFFFu)
		{
			for (;;)
			{
				carry = 0u;
				if (mem_read8(a3) == 0u)
					break;
				t2 = count - 1u;
				count = t2;
				a3 += 0xCu;
				if (t2 == 0xFFFFu)
				{
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
					break;
				}
			}
		}
		else
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	}
	else
	{
		carry = d0_2 == 0u;
		if (d0_2 != 1u)
		{
			t1 = d1 - 1u;
			count = t1;
			a3 += 0xCu;
			if (t1 != 0xFFFFu)
			{
				for (;;)
				{
					carry = 0u;
					if (mem_read8(a3) == 0u)
						break;
					t2 = count - 1u;
					count = t2;
					a3 += 0xCu;
					if (t2 == 0xFFFFu)
					{
						carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
						break;
					}
				}
			}
			else
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
	*p_d7 = (*p_d7 & 0xFFFF0000u) | d7;
	*p_a1 = a1;
	*p_carry = carry;
}

void func_05CC30(uint8_t d5, uint16_t d6, uint16_t d7, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t a2 = *p_a2;
	uint32_t carry = 0;
	uint16_t count = 0;
	uint32_t a1 = 0, a3 = 0, a6 = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, stack_10 = 0, stack_14 = 0;
	uint16_t t1 = 0;

	count = mem_read16(a2);
	a2 += 2u;
	do
	{
		stack_10 = count;
		stack_C = d5;
		stack_8 = d6;
		stack = d7;
		func_05CC7A(&a3, &carry);
		if (carry == 0u)
		{
			*p_a5 = func_05CC98(a3);
			mem_write8(a3, d5);
			d6 += mem_read16(a2);
			a2 += 2u;
			d7 += mem_read16(a2);
			mem_write16(a3 + 2u, d6);
			mem_write16(a3 + 4u, d7);
			a2 += 2u;
			a6 = data_068be4_ADDRESS + (int16_t)mem_read16(a2);
			a2 += 2u;
			stack_14 = a2;
			mem_write32(a3 + 8u, a6);
			a1 = a3;
			func_05CD86(a1, p_d2, p_d3, &ignored, &ignored_2, &a2, p_a5);
			a2 = stack_14;
		}
		d5 = (uint8_t)stack_C;
		d6 = (uint16_t)stack_8;
		d7 = (uint16_t)stack;
		t1 = stack_10 - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	*p_a2 = a2;
}

void func_05CC7A(uint32_t *p_a3, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t count = 0;
	uint32_t a3 = 0;
	uint16_t t1 = 0;

	a3 = unk_1061D8_ADDRESS;
	count = 0x2Du;
	for (;;)
	{
		carry = 0u;
		if (mem_read8(a3) == 0u)
			break;
		t1 = count - 1u;
		count = t1;
		a3 += 0xCu;
		if (t1 == 0xFFFFu)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			break;
		}
	}
	*p_a3 = a3;
	*p_carry = carry;
}

uint32_t func_05CC98(uint32_t a3)
{
	uint16_t count = 0;
	uint32_t a5 = 0;
	uint16_t t1 = 0;

	a5 = a3;
	count = 2u;
	do
	{
		mem_write16(a5 + 2u, 0u);
		mem_write16(a5, 0u);
		t1 = count - 1u;
		count = t1;
		a5 += 4u;
	} while (t1 != 0xFFFFu);
	return a5;
}

void func_05CCA4(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t carry = 0;
	uint16_t count = 0;
	uint32_t a1 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	a1 = unk_1061D8_ADDRESS;
	count = 0x2Du;
	do
	{
		if (mem_read8(a1) != 0u)
		{
			func_05CE66(a1);
			func_05CCE4(a1, p_d2, &carry);
			if (carry == 0u)
				mem_write8(a1, 0u);
			else
			{
				func_05CD36(a1, p_d2, &carry);
				if (carry == 0u)
					mem_write8(a1, 0u);
				else if ((unk_106104 & 0x80u) == 0u)
				{
					t1 = mem_read8(a1 + 1u);
					mem_write8(a1 + 1u, t1 - 1u);
					if (t1 == 1u)
						func_05CD86(a1, p_d2, p_d3, p_d5, p_d6, p_a2, p_a5);
				}
			}
		}
		a1 += 0xCu;
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
	*p_a1 = a1;
}

void func_05CCE4(uint32_t a1, uint32_t *p_d2, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t d2 = 0;

	d2 = (uint16_t)(mem_read16(a1 + 2u) - 0x60u);
	if (mem_read8(a1) != 1u)
	{
		carry = 0u;
		if ((int16_t)(uint16_t)(unk_104100 >> 16u) >= 0)
		{
			if ((uint16_t)(unk_104100 >> 16u) == 0u)
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			else
			{
				carry = 0u;
				if ((int16_t)d2 < 0)
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
				else
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			}
		}
		else
		{
			carry = 0u;
			if ((int16_t)d2 < 0)
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			else
				carry = d2 < 0x160u;
		}
	}
	else
	{
		carry = 0u;
		if ((int16_t)(uint16_t)(unk_1040F8 >> 16u) >= 0)
		{
			if ((uint16_t)(unk_1040F8 >> 16u) == 0u)
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			else
			{
				carry = 0u;
				if ((int16_t)d2 < 0)
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
				else
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			}
		}
		else
		{
			carry = 0u;
			if ((int16_t)d2 < 0)
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			else
				carry = d2 < 0x160u;
		}
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
	*p_carry = carry;
}

void func_05CD36(uint32_t a1, uint32_t *p_d2, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t d2 = 0;

	d2 = mem_read16(a1 + 4u);
	if (mem_read8(a1) != 1u)
	{
		if ((int16_t)(uint16_t)(unk_104104 >> 16u) >= 0)
		{
			if ((int16_t)d2 < 0)
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			else
			{
				carry = d2 < 0x10u;
				if (d2 < 0x10u)
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
				else
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			}
		}
		else
		{
			carry = 0u;
			if ((int16_t)d2 < 0)
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			else
				carry = d2 < 0xE0u;
		}
	}
	else if ((int16_t)(uint16_t)(unk_1040FC >> 16u) >= 0)
	{
		if ((int16_t)d2 < 0)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		else
		{
			carry = d2 < 0x10u;
			if (d2 < 0x10u)
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			else
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		}
	}
	else
	{
		carry = 0u;
		if ((int16_t)d2 < 0)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		else
			carry = d2 < 0xE0u;
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
	*p_carry = carry;
}

void func_05CD86(uint32_t a1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t d5 = *p_d5;
	uint32_t a5 = *p_a5;
	uint8_t d7 = 0;
	uint16_t d6_2 = 0;
	uint32_t a1_2 = 0, a4 = 0, a6 = 0, count = 0, d0 = 0, ignored = 0;
	uint32_t stack_C = 0;

	a6 = mem_read32(a1 + 8u);
	for (;;)
	{
		d2 = (d2 & ~0xFFu) | mem_read8(a6);
		a6++;
		d3 = (d3 & ~0xFFu) | mem_read8(a6);
		a6++;
		if ((d2 & 0x80u) != 0u)
			break;
		if ((d2 & 0x40u) != 0u)
		{
			a6 = mem_read32(a6);
			continue;
		}
		mem_write8(a1 + 1u, d3);
		if (mem_read8(a1) != 1u)
		{
			d0 = TILE_RAM + 0x3000u;
			a5 = unk_10603E;
		}
		else
		{
			d0 = TILE_RAM + 0x2000u;
			a5 = unk_10603A;
		}
		d2 = (d2 & ~0xFFFFu) | mem_read16(a1 + 2u);
		if ((uint16_t)d2 >= 0x200u)
		{
			mem_write32(a1 + 8u, a6 + 2u);
			break;
		}
		d3 = (d3 & ~0xFFFFu) | mem_read16(a1 + 4u);
		d3 = (d3 & ~0xFFFFu) | (uint16_t)(d3 - 0x20u);
		if ((uint16_t)d3 >= 0xE0u)
		{
			mem_write32(a1 + 8u, a6 + 2u);
			break;
		}
		if (mem_read16(a1 + 6u) == 0u)
		{
			stack_C = a1;
			d6_2 = mem_read16(a1 + 2u);
			d7 = (uint8_t)mem_read16(a1 + 4u);
			d5 = mem_read8(a1);
			d5 = (uint8_t)(d5 - 1u) * 0x14u;
			a4 = data_00c3aa_ADDRESS + d5;
			a1_2 = DATA32(a4);
			a4 += 4u;
			*p_a2 = DATA32(a4);
			a4 = DATA32(a4 + 4u);
			func_00C4CC(d6_2, d7, *p_a2, &d0, &a1_2, &a4);
			a1 = stack_C;
			mem_write16(a1 + 6u, a4 - 0x600000u);
		}
		a4 = mem_read16(a1 + 6u) + 0x600000u;
		stack_C = a1;
		d3 = 2u;
		count = 0u;
		d2 = 0u;
		func_00C3F4(d0, (uint16_t)d2, (uint8_t)d3, a5, &count, &d5, p_d6, &ignored, &a1, p_a2, &a4, &a6);
		mem_write32(stack_C + 8u, a6);
		break;
	}
	*p_d2 = d2;
	*p_d3 = d3;
	*p_d5 = d5;
	*p_a5 = a5;
}

void func_05CE66(uint32_t a1)
{
	if (mem_read8(a1) != 1u)
	{
		mem_write16(a1 + 4u, mem_read16(a1 + 4u) + unk_104116);
		mem_write16(a1 + 2u, mem_read16(a1 + 2u) + (0u - unk_104114));
		return;
	}
	mem_write16(a1 + 4u, mem_read16(a1 + 4u) + unk_104112);
	mem_write16(a1 + 2u, mem_read16(a1 + 2u) + (0u - unk_104110));
}

void unreached_05ce9e(void)
{
	switch ((uint32_t)(int8_t)unk_10400B)
	{
	case 0:
		func_05CEC0();
		return;
	case 1:
		func_05CF76();
		return;
	case 2:
		func_05D23C();
		return;
	}
}

void func_05CEC0(void)
{
	uint8_t d0 = 0, d7 = 0;
	uint16_t count = 0, d1 = 0, d4 = 0;
	uint32_t a1 = 0, a5 = 0, a6 = 0, ignored = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint16_t t1 = 0;

	d7 = 0x98u;
	func_00B18C(d7, 0u);
	a6 = data_05df9a_ADDRESS;
	func_05D29C(a6);
	unk_1061AC = 0x4B0u;
	unk_1041A4 = 0u;
	unk_1041A5 = 1u;
	unk_1041A6 = 2u;
	unk_1041A7 = 3u;
	a6 = palette_record_00dcce_ADDRESS;
	func_00D04E(a6, &ignored, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7);
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
	unk_10400D = 1u;
	unk_10400A = 0u;
	unk_10400C = 0u;
	unk_10400B++;
	d0 = 0u;
	a1 = SPRITE_RAM;
	do
	{
		io_write8(a1 + 1u, d0);
		a1 += 0x80u;
		d0++;
	} while (d0 < 0x80u);
	a6 = 0x180000u;
	a5 = data_05d24c_ADDRESS;
	d1 = 0x94u;
	d4 = 0x68u;
	count = 3u;
	do
	{
		a5 = func_05D102(d1, d4, a5, a6);
		d1 += 0x48u;
		a6 += 0x100u;
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	func_05D03E();
}

void func_05CF76(void)
{
	uint8_t d5 = 0, d6 = 0;
	uint16_t d0 = 0;
	uint32_t a1 = 0, a2 = 0, a3 = 0, a4 = 0, a5 = 0, a6 = 0;
	uint16_t t1 = 0;

	t1 = unk_1061AC;
	unk_1061AC = t1 - 1u;
	if (t1 == 1u)
	{
		func_05D224();
		return;
	}
	a1 = unk_1041A4_ADDRESS;
	a2 = unk_1041A5_ADDRESS;
	a3 = unk_104058_ADDRESS;
	a4 = unk_10405C_ADDRESS;
	a5 = unk_10400A_ADDRESS;
	a6 = SPRITE_RAM + 0x80u;
	d0 = 0u;
	d6 = unk_104200;
	d5 = unk_104240;
	func_05CFE6(d0, d5, d6, a1, a2, a3, a4, a5, a6);
	a1 = unk_1041A5_ADDRESS;
	a2 = unk_1041A4_ADDRESS;
	a3 = unk_104059_ADDRESS;
	a4 = unk_10405D_ADDRESS;
	a5 = unk_10400C_ADDRESS;
	a6 = SPRITE_RAM + 0x180u;
	d0 = 1u;
	d6 = unk_104240;
	d5 = unk_104200;
	func_05CFE6(d0, d5, d6, a1, a2, a3, a4, a5, a6);
}

void func_05CFE6(uint16_t d0, uint8_t d5, uint8_t d6, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)
{
	uint8_t d6_2 = 0, d7 = 0;
	uint16_t d1 = 0, d4 = 0, d5_2 = 0;
	uint32_t a2_2 = 0, a5_2 = 0;

	if (d6 == 0u)
	{
		func_05D122();
		return;
	}
	if (mem_read8(a5) != 0u)
	{
		d5_2 = mem_read8(a1) & 3u;
		d1 = (uint16_t)(d5_2 * 0x48u + 0x94u);
		d4 = 0xB4u;
		a5_2 = data_05d25c_ADDRESS + (uint16_t)((uint32_t)d0 << 4) + (uint16_t)((uint32_t)d5_2 << 2);
		func_05D102(d1, d4, a5_2, a6);
		func_05D03E();
		return;
	}
	d6_2 = mem_read8(a3);
	d7 = (mem_read8(a4) ^ d6_2) & d6_2;
	if ((d7 & 0x30u) == 0u)
	{
		switch ((uint16_t)((d7 & 3u) << 2))
		{
		case 0:
		case 12:
			func_05D122();
			break;
		case 4:
			func_05D134(d5, a1, a2);
			break;
		case 8:
			func_05D15A(d5, a1, a2);
			break;
		}
		d5_2 = mem_read8(a1) & 3u;
		d1 = (uint16_t)(d5_2 * 0x48u + 0x94u);
		d4 = 0xB4u;
		a5_2 = data_05d25c_ADDRESS + (uint16_t)((uint32_t)d0 << 4) + (uint16_t)((uint32_t)d5_2 << 2);
		func_05D102(d1, d4, a5_2, a6);
		func_05D03E();
		return;
	}
	d7 = (uint8_t)data_05d1ec[mem_read8(a1)];
	func_00B18C(d7, a6);
	a2_2 = 0x180000u + (int16_t)((uint32_t)mem_read8(a1) << 8);
	io_write8(a2_2 + 3u, io_read8(a2_2 + 3u) | 0x80u);
	mem_write8(a5, 1u);
	if (d5 != 0u)
	{
		if ((uint8_t)(unk_10400A + unk_10400C) < 2u)
			return;
		func_05D224();
		return;
	}
	func_05D224();
	if (d0 != 0u)
	{
		if (unk_104200 != 0u)
			return;
		unk_1041A4 = (unk_1041A5 + 2u) & 3u;
		return;
	}
	if (unk_104240 != 0u)
		return;
	unk_1041A5 = (unk_1041A4 + 2u) & 3u;
}

void func_05D03E(void)
{
	uint8_t d5 = 0;
	uint16_t d6 = 0;
	uint32_t a1 = 0, a5 = 0, a6 = 0, d0 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;

	a1 = SPRITE_RAM;
	d5 = 0u;
	do
	{
		if ((io_read8(a1 + 3u) & 0x80u) == 0u || (unk_104176 & 4u) != 0u)
			io_write8(a1, io_read8(a1) | 0x80u);
		else
			io_write8(a1, io_read8(a1) & 0x7Fu);
		if ((unk_104200 == 0u || d5 != unk_1041A4) && (unk_104240 == 0u || d5 != unk_1041A5))
		{
			io_write8(a1 + 0x19u, io_read8(a1 + 0x19u) & 0xE0u);
			io_write8(a1 + 0x19u, io_read8(a1 + 0x19u) | (d5 + 0xCu));
			d6 = 0x80u;
		}
		else
		{
			io_write8(a1 + 0x19u, io_read8(a1 + 0x19u) & 0xE0u);
			io_write8(a1 + 0x19u, io_read8(a1 + 0x19u) | (d5 + 4u));
			d6 = 0x40u;
		}
		io_write16(a1 + 0x10u, d6);
		io_write16(a1 + 0x14u, d6);
		d5++;
		a1 += 0x100u;
	} while (d5 < 4u);
	d0 = (int16_t)unk_1061AC;
	d0 = 0x3Cu == 0u ? d0 : d0 / 0x3Cu;
	if (0x3Cu == 0u)
		func_001ED4();
	a6 = TABLE32(data_05dfe2, (uint32_t)(int16_t)(d0 << 2));
	a5 = mem_read32(a6);
	t1 = a5;
	a5++;
	a6 += 4u;
	mem_write8(t1, mem_read8(a6));
	t2 = a5;
	a5++;
	a6++;
	mem_write8(t2, mem_read8(a6));
	t3 = a5;
	a5++;
	a6++;
	mem_write8(t3, mem_read8(a6));
	t4 = a5;
	a5++;
	a6++;
	mem_write8(t4, mem_read8(a6));
	t5 = a5;
	a5++;
	a6++;
	mem_write8(t5, mem_read8(a6));
	t6 = a5;
	a5++;
	a6++;
	mem_write8(t6, mem_read8(a6));
	t7 = a5;
	a5++;
	a6++;
	mem_write8(t7, mem_read8(a6));
	t8 = a5;
	a6++;
	mem_write8(t8, mem_read8(a6));
	a6++;
	a5 += 0x79u;
	mem_write8(a5, mem_read8(a6));
	a6++;
	a5++;
	mem_write8(a5, mem_read8(a6));
	a6++;
	a5++;
	mem_write8(a5, mem_read8(a6));
	a6++;
	a5++;
	mem_write8(a5, mem_read8(a6));
	a6++;
	a5++;
	mem_write8(a5, mem_read8(a6));
	a6++;
	a5++;
	mem_write8(a5, mem_read8(a6));
	a6++;
	a5++;
	mem_write8(a5, mem_read8(a6));
	mem_write8(a5 + 1u, mem_read8(a6 + 1u));
}

uint32_t func_05D102(uint16_t d1, uint16_t d4, uint32_t a5, uint32_t a6)
{
	io_write8(a6, mem_read8(a5));
	a5++;
	io_write8(a6 + 0x19u, mem_read8(a5));
	a5++;
	io_write16(a6 + 4u, mem_read16(a5));
	io_write16(a6 + 0xCu, d1);
	io_write16(a6 + 8u, d4);
	io_write16(a6 + 0x10u, 0x40u);
	io_write16(a6 + 0x14u, 0x40u);
	a5 += 2u;
	func_05D122();
	return a5;
}

void func_05D122(void)
{
}

void func_05D134(uint8_t d5, uint32_t a1, uint32_t a2)
{
	uint8_t d7 = 0;
	uint8_t t1 = 0;

	d7 = 0x70u;
	func_00B18C(d7, 0u);
	do
	{
		t1 = mem_read8(a1);
		mem_write8(a1, t1 - 1u);
		if (t1 == 0u)
			mem_write8(a1, 3u);
		if (d5 == 0u)
		{
			mem_write8(a2, (mem_read8(a1) + 2u) & 3u);
			return;
		}
	} while (mem_read8(a2) == mem_read8(a1));
}

void func_05D15A(uint8_t d5, uint32_t a1, uint32_t a2)
{
	uint8_t d7 = 0;

	d7 = 0x70u;
	func_00B18C(d7, 0u);
	do
	{
		mem_write8(a1, mem_read8(a1) + 1u);
		if (mem_read8(a1) >= 4u)
			mem_write8(a1, 0u);
		if (d5 == 0u)
		{
			mem_write8(a2, (mem_read8(a1) + 2u) & 3u);
			return;
		}
	} while (mem_read8(a2) == mem_read8(a1));
}

void func_05D224(void)
{
	unk_10400D = 0u;
}

void unreached_05d22c(void)
{
	unk_10400B++;
	unk_10400A = 0x28u;
}

void func_05D23C(void)
{
	uint8_t t1 = 0;

	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
		unk_10400D = 0u;
}

void func_05D29C(uint32_t a6)
{
	uint8_t d5 = 0;

	d5 = 0u;
	func_05D2A2(d5, a6);
}

void unreached_05d2a0(uint32_t a6)
{
	uint8_t d5 = 0;

	d5 = 0xFFu;
	func_05D2A2(d5, a6);
}

void func_05D2A2(uint8_t d5, uint32_t a6)
{
	uint8_t d4 = 0, d6_2 = 0, d7 = 0;
	uint16_t d6 = 0;
	uint32_t a4 = 0;

	for (;;)
	{
		a4 = mem_read32(a6);
		a6 += 4u;
		d4 = (uint8_t)((uint32_t)mem_read16(a6) << 5);
		a6 += 2u;
		for (;;)
		{
			d6 = mem_read16(a6);
			a6 += 2u;
			if (d6 == 0xFFFFu)
				return;
			if (d6 == 0u)
				break;
			d6_2 = mem_read8(a6 - 2u) | d4;
			d7 = mem_read8(a6 - 1u);
			a4 = func_05D2C8(d5, d6_2, d7, a4);
		}
	}
}

uint32_t func_05D2C8(uint8_t d5, uint8_t d6, uint8_t d7, uint32_t a4)
{
	if ((uint8_t)d5 != 0u)
	{
		mem_write8(a4, 0u);
		mem_write8(a4 + 1u, 0x10u);
		mem_write8(a4 + 2u, 0u);
		mem_write8(a4 + 3u, 0x10u);
		mem_write8(a4 + 0x80u, 0u);
		mem_write8(a4 + 0x81u, 0x10u);
		mem_write8(a4 + 0x82u, 0u);
		mem_write8(a4 + 0x83u, 0x10u);
		a4 += 4u;
		return a4;
	}
	mem_write8(a4, d6);
	mem_write8(a4 + 1u, d7);
	d7++;
	mem_write8(a4 + 2u, d6);
	mem_write8(a4 + 3u, d7);
	d7 += 0xFu;
	mem_write8(a4 + 0x80u, d6);
	mem_write8(a4 + 0x81u, d7);
	mem_write8(a4 + 0x82u, d6);
	mem_write8(a4 + 0x83u, d7 + 1u);
	a4 += 4u;
	return a4;
}

void func_05D322(uint32_t a1, uint32_t a2)
{
	switch ((uint32_t)(int8_t)unk_10400B)
	{
	case 0:
		func_05D356();
		break;
	case 1:
		func_05D39C();
		break;
	case 2:
		func_05D3BC();
		break;
	case 3:
		func_05D3FC(a1, a2);
		break;
	case 4:
		func_05D414(a1, a2);
		break;
	case 5:
		func_05D440();
		break;
	}
	func_05BF3C();
}

void func_05D356(void)
{
	uint16_t d7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	unk_106157 = 1u;
	io_write8(TILES_603B00, 0x70u);
	io_write8(TILES_603E00, 0x98u);
	func_0024BA(&ignored, &ignored_2, &ignored_3);
	func_05A50C(0u);
	unk_10615C = object_frames_06fc08_ADDRESS;
	unk_104136++;
	d7 = 7u;
	func_002666(d7);
	unk_10400B++;
}

void func_05D39C(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if (unk_104136 == 0u)
	{
		unk_105800 = 0u;
		func_05D4F0();
		func_02AC28(&ignored, &ignored_2);
		unk_10400B++;
	}
}

void func_05D3BC(void)
{
	uint32_t a3 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0;

	func_05D3D8();
	a3 = object_list_06fbe0_ADDRESS;
	func_05BF00(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &a3, &ignored_6, &ignored_7, &ignored_8);
	unk_10400B++;
	unk_10400D = 0u;
}

void func_05D3D8(void)
{
	uint8_t d0 = 0, d1 = 0;
	uint16_t count = 0, count_2 = 0;
	uint32_t a3 = 0;
	uint16_t t1 = 0, t2 = 0;

	a3 = TILE_RAM + 0x1118u;
	d0 = 0u;
	d1 = 0x31u;
	count = 0x1Bu;
	do
	{
		count_2 = 0x27u;
		do
		{
			io_write8(a3, d0);
			a3++;
			io_write8(a3, d1);
			t1 = count_2 - 1u;
			count_2 = t1;
			a3++;
		} while (t1 != 0xFFFFu);
		a3 += 0x30u;
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
}

void func_05D3FC(uint32_t a1, uint32_t a2)
{
	uint32_t carry = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;

	func_05D450(&a1, &carry);
	if (carry == 0u)
	{
		a6 = picture_script_0710a6_ADDRESS;
		func_00C75C(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &a1, &a2, &ignored_6, &ignored_7, &a6);
		unk_10400B++;
	}
}

void func_05D414(uint32_t a1, uint32_t a2)
{
	uint8_t d7 = 0;

	func_00C7BC(a1, a2);
	if ((uint8_t)unk_105900 == 0u)
	{
		d7 = 0x6Au;
		func_00B18C(d7, 0u);
		unk_10400A = 0x96u;
		unk_10400B++;
	}
}

void func_05D440(void)
{
	uint8_t t1 = 0;

	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 != 1u)
		return;
	unk_106157 = 0u;
}

void func_05D450(uint32_t *p_a1, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	switch ((uint32_t)(int8_t)unk_10400D)
	{
	case 0:
		func_05D472(p_a1, &carry);
		break;
	case 1:
		func_05D4A4(p_a1, &carry);
		break;
	case 2:
		func_05D4D4(p_a1, &carry);
		break;
	}
	*p_carry = carry;
}

void func_05D472(uint32_t *p_a1, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t a1 = 0;
	uint8_t t1 = 0;

	a1 = SPRITE_RAM;
	carry = 0u;
	if (io_read8(SPRITES_180017) == 0u)
	{
		io_write16(a1 + 0x78u, 0xFF58u);
		io_write16(a1 + 0x7Cu, 0xC0u);
		io_write16(a1 + 0x7Eu, 0xFFFAu);
		unk_10400C = 0x18u;
		t1 = unk_10400D;
		carry = (uint8_t)(t1 + 1u) < t1;
		unk_10400D = t1 + 1u;
	}
	carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	*p_a1 = a1;
	*p_carry = carry;
}

void func_05D4A4(uint32_t *p_a1, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t t1 = 0, t2 = 0;

	t1 = unk_10400C;
	carry = t1 == 0u;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		*p_a1 = 0x180000u;
		io_write16(SPRITES_180078, 0xFE80u);
		io_write16(SPRITES_18007C, 0u);
		io_write16(SPRITES_18007E, 0xFFF0u);
		unk_10400C = 8u;
		t2 = unk_10400D;
		carry = (uint8_t)(t2 + 1u) < t2;
		unk_10400D = t2 + 1u;
	}
	carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	*p_carry = carry;
}

void func_05D4D4(uint32_t *p_a1, uint32_t *p_carry)
{
	uint32_t a1 = *p_a1;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t count = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	t1 = unk_10400C;
	carry = t1 == 0u;
	unk_10400C = t1 - 1u;
	if (t1 != 1u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	else
	{
		a1 = SPRITE_RAM;
		count = 0x1Fu;
		do
		{
			io_write16(a1 + 2u, 0u);
			io_write16(a1, 0u);
			t2 = count - 1u;
			count = t2;
			a1 += 4u;
		} while (t2 != 0xFFFFu);
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	}
	*p_a1 = a1;
	*p_carry = carry;
}

void func_05D4F0(void)
{
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	a6 = palette_record_00dea4_ADDRESS;
	func_00D04E(a6, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
}
