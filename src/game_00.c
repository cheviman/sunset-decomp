/**
 *    Name:        game_00.c
 *    Description: the game's functions, part 00 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    30-11-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

void func_001000(void)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint8_t d5 = 0, d6_2 = 0;
	uint16_t count = 0;
	uint32_t a0 = 0, a1 = 0, a2 = 0, a3 = 0, a4 = 0, a5 = 0, a6 = 0, d1 = 0, d2 = 0, d6 = 0, d7 = 0, ignored = 0, ignored_10 = 0, ignored_11 = 0, ignored_12 = 0, ignored_13 = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0, ignored_9 = 0;
	uint8_t t1 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;
	uint16_t t2 = 0;

	write_status(0x2600u);
	take_interrupts();
	mem_write8(0x60B801u, 0x13u);
	t1 = io_read8(IO_1C0401);
	io_write8(TILES_603A00, 0u);
	func_0197DE(&ignored, &ignored_2, &ignored_3, &carry);
	io_write8(PRIORITY_5C0717, 0u);
	io_write8(PRIORITY_5C0719, 4u);
	io_write8(PRIORITY_5C0705, 0x24u);
	io_write8(PRIORITY_5C0709, 0x2Cu);
	io_write8(PRIORITY_5C0707, 0x34u);
	io_write8(PRIORITY_5C070B, 0x2Au);
	io_write8(PRIORITY_5C070D, 0x32u);
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
	d7 = 0u;
	unk_1040A4 = d7;
	io_write8(TILES_603E00, d7);
	d7 = d7 >> 8;
	io_write8(TILES_603B00, d7);
	io_write8(IO_1C0301, 0u);
	io_write8(IO_1C0201, 0x10u);
	io_write8(SPRITE_CONTROL_5A0008, 0xF4u);
	io_write8(SPRITE_CONTROL_5A000D, 0u);
	io_write8(TILES_603900, 0u);
	io_write8(TILES_603402, 0u);
	io_write8(TILES_603400, 0u);
	io_write8(TILES_603403, 0u);
	io_write8(TILES_603401, 0u);
	io_write8(TILES_603018, 0u);
	io_write8(TILES_603019, 0u);
	io_write8(0x5A0000u, 3u);
	io_write8(SPRITE_CONTROL_5A0001, 0xA3u);
	io_write8(SPRITE_CONTROL_5A0004, 2u);
	io_write8(SPRITE_CONTROL_5A0005, 0xF9u);
	if ((io_read8(IO_1C0103) & 0x80u) != 0u)
	{
		func_001102(d7, &ignored, &d2, &ignored_6, &ignored_2, &ignored_4, &ignored_5, &ignored_8, &a2, &a3, &a4, &ignored_3, &ignored_12, &ignored_13);
		return;
	}
	func_0017EA(&ignored_4, &ignored_5);
	a5 = checking_eeprom_text_ADDRESS;
	func_001870(a5, &ignored_4, &a4, &extend);
	a0 = func_0016A8_ADDRESS;
	a6 = PALETTE_RAM;
	a1 = palettes_00e1c0_ADDRESS;
	count = 0xFu;
	do
	{
		io_write16(a6, DATA16(a1));
		t2 = count - 1u;
		count = t2;
		a1 += 2u;
		a6 += 2u;
	} while (t2 != 0xFFFFu);
	func_01977A();
	d7 = 0xFE00u;
	d5 = 0u;
	do
	{
		d6 = d5;
		func_0197EE((uint16_t)d7, &ignored_6, &d6);
		t3 = io_read8(IO_1C0401);
		d7 = (uint16_t)(d7 - 0x200u);
		d5++;
	} while (d5 < 0x80u);
	d7 = 0xFE00u;
	d6_2 = 0u;
	for (;;)
	{
		func_0196CE((uint16_t)d7, &ignored, &d1, &ignored_2, &ignored_3);
		t4 = io_read8(IO_1C0401);
		if ((uint8_t)d1 == d6_2)
		{
			d7 = (uint16_t)(d7 - 0x200u);
			d6_2++;
			if (d6_2 >= 0x80u)
				break;
			continue;
		}
		func_0197DE(&ignored, &ignored_2, &ignored_3, &carry);
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		switch (a0)
		{
		case func_00110E_ADDRESS:
			func_00110E((uint8_t)d7, &ignored, &ignored_7, &ignored_6, &ignored_2, &ignored_4, &ignored_5, &ignored_8, &ignored_9, &ignored_10, &ignored_11, &ignored_3, &ignored_12, &ignored_13);
			return;
		case func_0016A8_ADDRESS:
			func_0016A8(d7, carry, &ignored, &ignored_7, &ignored_6, &ignored_2, &ignored_4, &ignored_5, &ignored_8, &ignored_9, &ignored_10, &ignored_11, &ignored_3, &ignored_12, &ignored_13);
			return;
		case func_0016B8_ADDRESS:
			func_0016B8(d7, &ignored, &d2, &ignored_6, &ignored_2, &ignored_4, &ignored_5, &ignored_8, &a2, &a3, &ignored_11, &ignored_3, &ignored_12, &ignored_13);
			return;
		case func_0019A4_ADDRESS:
			func_0019A4(d7, carry, &ignored, &d2, &ignored_6, &ignored_2, &ignored_4, &ignored_5, &ignored_8, &a2, &a3, &a4, &ignored_3, &ignored_12, &ignored_13);
			return;
		case func_05AFFE_ADDRESS:
			func_05AFFE((uint8_t)d7, carry);
			return;
		}
	}
	d7 = 0xFE00u;
	d5 = 0xFFu;
	do
	{
		d6 = d5;
		func_0197EE((uint16_t)d7, &ignored_6, &d6);
		t5 = io_read8(IO_1C0401);
		d7 = (uint16_t)(d7 - 0x200u);
		d5--;
	} while (d5 >= 0x80u);
	d7 = 0xFE00u;
	d6_2 = 0xFFu;
	for (;;)
	{
		func_0196CE((uint16_t)d7, &ignored, &d1, &ignored_2, &ignored_3);
		t6 = io_read8(IO_1C0401);
		if ((uint8_t)d1 == d6_2)
		{
			d7 = (uint16_t)(d7 - 0x200u);
			d6_2--;
			if (d6_2 < 0x80u)
				break;
			continue;
		}
		func_0197DE(&ignored, &ignored_2, &ignored_3, &carry);
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		switch (a0)
		{
		case func_00110E_ADDRESS:
			func_00110E((uint8_t)d7, &ignored, &ignored_7, &ignored_6, &ignored_2, &ignored_4, &ignored_5, &ignored_8, &ignored_9, &ignored_10, &ignored_11, &ignored_3, &ignored_12, &ignored_13);
			return;
		case func_0016A8_ADDRESS:
			func_0016A8(d7, carry, &ignored, &ignored_7, &ignored_6, &ignored_2, &ignored_4, &ignored_5, &ignored_8, &ignored_9, &ignored_10, &ignored_11, &ignored_3, &ignored_12, &ignored_13);
			return;
		case func_0016B8_ADDRESS:
			func_0016B8(d7, &ignored, &d2, &ignored_6, &ignored_2, &ignored_4, &ignored_5, &ignored_8, &a2, &a3, &ignored_11, &ignored_3, &ignored_12, &ignored_13);
			return;
		case func_0019A4_ADDRESS:
			func_0019A4(d7, carry, &ignored, &d2, &ignored_6, &ignored_2, &ignored_4, &ignored_5, &ignored_8, &a2, &a3, &a4, &ignored_3, &ignored_12, &ignored_13);
			return;
		case func_05AFFE_ADDRESS:
			func_05AFFE((uint8_t)d7, carry);
			return;
		}
	}
	func_0197DE(&ignored, &ignored_2, &ignored_3, &carry);
	carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	switch (a0)
	{
	case func_00110E_ADDRESS:
		func_00110E((uint8_t)d7, &ignored, &ignored_7, &ignored_6, &ignored_2, &ignored_4, &ignored_5, &ignored_8, &ignored_9, &ignored_10, &ignored_11, &ignored_3, &ignored_12, &ignored_13);
		return;
	case func_0016A8_ADDRESS:
		func_0016A8(d7, carry, &ignored, &ignored_7, &ignored_6, &ignored_2, &ignored_4, &ignored_5, &ignored_8, &ignored_9, &ignored_10, &ignored_11, &ignored_3, &ignored_12, &ignored_13);
		return;
	case func_0016B8_ADDRESS:
		func_0016B8(d7, &ignored, &d2, &ignored_6, &ignored_2, &ignored_4, &ignored_5, &ignored_8, &a2, &a3, &ignored_11, &ignored_3, &ignored_12, &ignored_13);
		return;
	case func_0019A4_ADDRESS:
		func_0019A4(d7, carry, &ignored, &d2, &ignored_6, &ignored_2, &ignored_4, &ignored_5, &ignored_8, &a2, &a3, &a4, &ignored_3, &ignored_12, &ignored_13);
		return;
	case func_05AFFE_ADDRESS:
		func_05AFFE((uint8_t)d7, carry);
		return;
	}
}

void func_001102(uint32_t d7, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_left_caller)
{
	uint32_t carry = 0;
	uint32_t a0 = 0, d1 = 0;
	uint8_t t1 = 0;

	a0 = func_00110E_ADDRESS;
	d7 = (d7 & ~0xFFFFu) | 0x3C00u;
	*p_a6 = 0x1942Au;
	func_0196CE((uint16_t)d7, p_d0, &d1, p_d4, p_a5);
	t1 = io_read8(IO_1C0401);
	carry = 0u;
	d7 |= (uint8_t)d1;
	switch (a0)
	{
	case func_00110E_ADDRESS:
		func_00110E((uint8_t)d7, p_d0, p_d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a3, p_a4, p_a5, p_a6, p_left_caller);
		break;
	case func_0016A8_ADDRESS:
		func_0016A8(d7, carry, p_d0, p_d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a3, p_a4, p_a5, p_a6, p_left_caller);
		break;
	case func_0016B8_ADDRESS:
		func_0016B8(d7, p_d0, p_d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a3, p_a4, p_a5, p_a6, p_left_caller);
		break;
	case func_0019A4_ADDRESS:
		func_0019A4(d7, carry, p_d0, p_d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a3, p_a4, p_a5, p_a6, p_left_caller);
		break;
	case func_05AFFE_ADDRESS:
		func_05AFFE((uint8_t)d7, carry);
		break;
	}
}

void func_00110E(uint8_t d7, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_left_caller)
{
	uint8_t d1 = 0, d2 = 0;

	d1 = 0u;
	d2 = 0u;
	if ((uint8_t)d7 != 0u)
	{
		io_write8(0x5A0000u, 0u);
		io_write8(SPRITE_CONTROL_5A0001, 0x5Du);
		io_write8(SPRITE_CONTROL_5A0004, 3u);
		io_write8(SPRITE_CONTROL_5A0005, 0xF9u);
		d1 |= 1u;
		d2 |= 3u;
	}
	io_write8(TILES_603D00, d1);
	io_write8(SPRITE_CONTROL_5A0009, d2);
	func_001150(p_d0, p_d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a3, p_a4, p_a5, p_a6, p_left_caller);
}

void func_001150(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_left_caller)
{
	uint32_t extend = 0;
	uint8_t d0_2 = 0;
	uint16_t d0 = 0;
	uint32_t a0 = 0, a2 = 0, d6 = 0, d7 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0;

	d7 = 0u;
	a2 = ram_test_bits_ADDRESS;
	a0 = 0x140000u;
	d0 = 0u;
	func_001A5C(d0, a0, a2, p_d4, &d7);
	a2 = ram_test_bits_ADDRESS + 0x4u;
	a0 = 0x600000u;
	d0 = 0u;
	func_001B30(d0, a0, a2, p_d4, &d7);
	a0 = TILE_RAM + 0x1000u;
	d0 = 0u;
	func_001B32(d0, a0, a2, p_d4, &d7);
	a0 = TILE_RAM + 0x2000u;
	d0 = 0u;
	func_001B32(d0, a0, a2, p_d4, &d7);
	func_0017EA(&ignored, &ignored_2);
	*p_a5 = rom_ram_check_text_ADDRESS;
	func_001870(*p_a5, &ignored, &ignored_3, &extend);
	a2 = ram_test_bits_ADDRESS + 0x8u;
	a0 = unk_104000_ADDRESS;
	d0 = 3u;
	func_001A5C(d0, a0, a2, &ignored_4, &d7);
	a2 = ram_test_bits_ADDRESS + 0xCu;
	a0 = 0x180000u;
	d0 = 3u;
	func_001A5C(d0, a0, a2, &ignored_4, &d7);
	do
	{
		t1 = io_read8(SOUND_5C0601);
		d0_2 = t1;
	} while ((int8_t)t1 >= 0);
	d7 = d7 << 2;
	d7 = d7 | (uint8_t)((d0_2 & 3u) << 1);
	*p_a4 = checksum_areas_ADDRESS;
	func_001C30(&d6, &d7, p_a4);
	a0 = d6;
	func_001C30(&d6, &d7, p_a4);
	*p_a1 = d6;
	func_001C30(&d6, &d7, p_a4);
	a2 = d6;
	func_001C30(&d6, &d7, p_a4);
	*p_a3 = d6;
	*p_d2 = a0;
	*p_a4 = *p_a1;
	a0 = func_0019A4_ADDRESS;
	*p_d6 = d6;
	*p_a2 = a2;
	func_019578((uint16_t)d7, a0, p_d0, p_d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a3, p_a4, p_a5, p_a6, p_left_caller);
}

void func_001156(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_left_caller)
{
	uint8_t d0 = (uint8_t)*p_d0;
	uint32_t negative = 0;
	uint8_t d1_3 = 0, d7 = 0;
	uint16_t count = 0, count_2 = 0, count_3 = 0, count_4 = 0, d1_2 = 0, d7_2 = 0;
	uint32_t a0 = 0, a6 = 0, d0_2 = 0, d1 = 0, d2 = 0, d4 = 0, d5 = 0, d6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint8_t t3 = 0, t5 = 0, t7 = 0;
	uint16_t t1 = 0, t2 = 0, t4 = 0, t6 = 0, t8 = 0, t9 = 0, t10 = 0;

	unk_1041B0 = 0u;
	func_00117A(d0);
	func_00118C();
	func_0062F0();
	a6 = palette_record_00d1aa_ADDRESS;
	func_00D04E(a6, &ignored_2, &ignored_3, &ignored, p_a3, p_a4, &ignored_4);
	a6 = TILE_RAM;
	d0_2 = 0u;
	d1 = 0x2C2D2C2Du;
	d2 = 0x2E2F2E2Fu;
	count_4 = 0xFu;
	do
	{
		count = 0xFu;
		do
		{
			io_write8(a6 + 0x80u, d0_2 >> 24);
			io_write8(a6 + 0x82u, d0_2 >> 16);
			io_write8(a6 + 0x84u, d0_2 >> 8);
			io_write8(a6 + 0x86u, d0_2);
			io_write8(a6 + 0x81u, d2 >> 24);
			io_write8(a6 + 0x83u, d2 >> 16);
			io_write8(a6 + 0x85u, d2 >> 8);
			io_write8(a6 + 0x87u, d2);
			io_write8(a6, d0_2 >> 24);
			io_write8(a6 + 2u, d0_2 >> 16);
			io_write8(a6 + 4u, d0_2 >> 8);
			io_write8(a6 + 6u, d0_2);
			io_write8(a6 + 1u, d1 >> 24);
			io_write8(a6 + 3u, d1 >> 16);
			io_write8(a6 + 5u, d1 >> 8);
			io_write8(a6 + 7u, d1);
			t1 = count - 1u;
			count = t1;
			a6 += 8u;
		} while (t1 != 0xFFFFu);
		t2 = count_4 - 1u;
		count_4 = t2;
		a6 += 0x80u;
	} while (t2 != 0xFFFFu);
	t3 = io_read8(IO_1C0401);
	count_2 = 0x80u;
	do
	{
		d1_2 = 0x3000u;
		do
		{
			t4 = d1_2;
			d1_2 = (uint16_t)(t4 - 1u);
		} while (t4 != 1u);
		t5 = io_read8(IO_1C0401);
		t6 = count_2 - 1u;
		count_2 = t6;
	} while (t6 != 0xFFFFu);
	a6 = 0x104A00u;
	count_2 = 9u;
	func_001202(count_2, a6, &d1, &d2, p_d3, &d4, &d5, &d6, p_a1, p_a2);
	a6 = 0x108000u;
	count_2 = 0x31u;
	func_001212(count_2, d1, d2, *p_d3, d4, d5, d6, *p_a1, *p_a2, a6);
	t7 = io_read8(IO_1C0401);
	unk_1058FC = 0u;
	a0 = 0x104540u;
	unk_104014 = 0x104540u;
	unk_104010 = 0x104540u;
	d0_2 = 0xFFFFFFFFu;
	count_3 = 0x6Fu;
	do
	{
		mem_write32(a0, d0_2);
		t8 = count_3 - 1u;
		count_3 = t8;
		a0 += 4u;
	} while (t8 != 0xFFFFu);
	a0 = 0x1044C0u;
	unk_10401C = 0x1044C0u;
	unk_104018 = 0x1044C0u;
	count_3 = 0x1Fu;
	do
	{
		mem_write32(a0, d0_2);
		t9 = count_3 - 1u;
		count_3 = t9;
		a0 += 4u;
	} while (t9 != 0xFFFFu);
	func_00AC1C();
	func_019434(&d4, &d5, p_a5, &a6);
	d6 = unk_104382;
	d7 = unk_104383;
	d4 = (d4 & ~0xFFu) | d6;
	d5 = (d5 & ~0xFFu) | d7;
	d4 = (d4 & ~0xFFu) | (uint8_t)(d4 + unk_104381);
	unk_104021 = d4;
	unk_104022 = d5;
	unk_104023 = d6;
	unk_104024 = d7;
	unk_104026 = d4;
	unk_104027 = d5;
	unk_104028 = d6;
	unk_104029 = d7;
	unk_10402B = d4;
	unk_10402C = d5;
	unk_10402D = d6;
	unk_10402E = d7;
	*p_a1 = 0x10402Fu;
	unk_104030 = d4;
	unk_104031 = d5;
	unk_104032 = d6;
	unk_104033 = d7;
	unk_104050 = 0u;
	unk_104051 = 0xA1u;
	unk_104052 = 0u;
	d0_2 = 0u;
	unk_1040A0 = 0u;
	io_write8(IO_1C0301, 0u);
	unk_1040AD = 0x10u;
	io_write8(IO_1C0201, 0x10u);
	io_write8(SOUND_5C0601, 0u);
	io_write8(SOUND_5C0605, 0u);
	io_write8(0x5A0000u, 3u);
	io_write8(SPRITE_CONTROL_5A0001, 0xA3u);
	io_write8(SPRITE_CONTROL_5A0004, 2u);
	io_write8(SPRITE_CONTROL_5A0005, 0xF9u);
	d1_3 = 0u;
	d2 = 0u;
	if (unk_10439E != 0u)
	{
		io_write8(0x5A0000u, 0u);
		io_write8(SPRITE_CONTROL_5A0001, 0x5Du);
		io_write8(SPRITE_CONTROL_5A0004, 3u);
		io_write8(SPRITE_CONTROL_5A0005, 0xF9u);
		d1_3 |= 1u;
		d2 = d2 | 3u;
	}
	io_write8(TILES_603D00, d1_3);
	unk_1040A7 = d1_3;
	io_write8(SPRITE_CONTROL_5A0009, d2);
	unk_1040AC = d2;
	write_status(0u);
	take_interrupts();
	unk_1040A1 |= 4u;
	io_write8(TILES_603A00, unk_1040A1);
	for (;;)
	{
		a0 = unk_104014;
		frame_wait();
		t10 = mem_read16(a0);
		negative = t10 >> 15;
		d1_2 = t10;
		take_interrupts();
		if (negative)
			continue;
		d7_2 = (uint8_t)d1_2;
		d1_2 = (d1_2 & 0x3F00u) >> 6;
		mem_write16(a0, 0xFFFFu);
		a0 += 2u;
		if (a0 > 0x1046FFu)
			a0 = 0x104540u;
		unk_104014 = a0;
		*p_left_caller = 0u;
		switch (d1_2)
		{
		case 0:
			func_008476((uint8_t)d7_2, &d0_2, &d2, p_d3, &a6);
			break;
		case 4:
			func_00863A(d7_2, &d6, p_a4, &a6);
			break;
		case 8:
			func_0086A8((uint8_t)d7_2);
			break;
		case 12:
			func_0086B0((uint8_t)d7_2);
			break;
		case 16:
			func_0086B8((uint8_t)d7_2, p_d3, &d4, &d5, &d6, p_a4, p_a5, &a6);
			break;
		case 20:
			func_00894E((uint8_t)d7_2);
			break;
		case 24:
			func_00898C((uint8_t)d7_2, &d4, &d5, &d6, p_a4, p_a5, &a6);
			break;
		case 28:
			func_008D5A((uint8_t)d7_2, &d0_2, &d2, p_d3, &d4, &d5, &d6, p_a1, p_a2, p_a3, p_a4, p_a5, &a6);
			break;
		case 32:
			func_008DFE((uint8_t)d7_2, &d0_2, p_d3, &d4, &d6, p_a1, p_a2, p_a3, p_a4, p_a5, &a6);
			break;
		case 36:
			func_008E1C(d7_2, p_d3, &d4, &d6, p_a4, p_a5, &a6);
			break;
		case 40:
			func_008E50(&d4, &d5, &d6, p_a3, p_a4, p_a5, &a6, p_left_caller);
			break;
		case 44:
			func_008E90(&d5, &d6, p_a3, p_a4, p_a5, &a6);
			break;
		case 48:
			func_008F02((uint8_t)d7_2, &d4, &d5, &d6, p_a4, p_a5, &a6);
			break;
		case 52:
			func_008F5E();
			break;
		case 56:
			func_008F60(&d6, p_a4, &a6);
			break;
		case 60:
			func_008FF4(d7_2, &d4, &d5, &d6, p_a4, p_a5, &a6);
			break;
		case 64:
			func_0093F6((uint8_t)d7_2, &d4, &d6, p_a4, p_a5, &a6);
			break;
		case 68:
		case 92:
			func_0097AC((uint8_t)d7_2, &d0_2, &d2, &d6, &a6);
			break;
		case 72:
			func_00CA86(&d0_2, &d2, p_d3, &d4, &d5, p_a1, p_a2, p_a3, p_a4, p_a5, &a6);
			break;
		case 76:
			func_04E8D6(&d0_2, &ignored_5, &d2, p_d3, &d4, &d5, &d6, p_a1, p_a2, p_a3, p_a4, p_a5, &a6);
			break;
		case 80:
			func_05A432(d7_2, &d0_2, &d2, p_d3, &d4, &d5, &d6, p_a1, p_a3, p_a4, p_a5, &a6);
			break;
		case 84:
			func_05A520(d7_2, &d0_2, &d2, p_d3, &d4, &d5, &d6, p_a1, p_a2, p_a3, p_a4, p_a5, &a6);
			break;
		case 88:
			func_05ABA4((uint8_t)d7_2, &d0_2, &d5, &d6, &a6);
			break;
		case 96:
			func_05AC0E(d7_2, &d0_2, &d2, p_d3, &d4, &d5, &d6, p_a1, p_a3, p_a4, p_a5, &a6);
			break;
		case 100:
			func_05ACA8(d7_2, &d6, p_a4, &a6);
			break;
		case 104:
			func_05ACFC(d7_2, &d0_2, &d2, p_d3, &d4, &d5, &d6, p_a1, p_a3, p_a4, &a6);
			break;
		case 108:
			func_05AD4A(d7_2, &d0_2, &d2, p_d3, &d4, &d5, &d6, p_a1, p_a3, p_a4, &a6);
			break;
		case 112:
			func_05AF22(&d0_2, p_a4, &a6);
			break;
		case 116:
			func_05AF46(&d0_2, &d2, p_d3, &d4, &d5, &d6, p_a1, p_a2, p_a3, p_a4, p_a5, &a6);
			break;
		case 120:
			func_05AFCA(d7_2, &d0_2, &d2, p_d3, &d4, &d5, &d6, p_a1, p_a2, p_a3, p_a4, p_a5, &a6, p_left_caller);
			break;
		case 124:
			func_05B024(&d0_2, &d2, p_d3, &d4, &d5, &d6, p_a1, p_a2, p_a3, p_a4, p_a5, &a6, p_left_caller);
			break;
		case 128:
			func_05B026(&d0_2, &d2, p_d3, &d4, &d5, &d6, p_a1, p_a2, p_a3, p_a4, p_a5, &a6, p_left_caller);
			break;
		}
		if (*p_left_caller != 0u)
			break;
	}
	*p_d0 = d0_2;
	*p_d2 = d2;
	*p_d4 = d4;
	*p_d5 = d5;
	*p_d6 = d6;
	*p_a6 = a6;
}

void func_00117A(uint8_t d0)
{
	do
	{
	} while ((io_read8(IO_1C0103) & 4u) != 0u);
	io_write8(SPRITE_CONTROL_5A000D, d0);
}

void func_00118C(void)
{
	uint16_t count = 0;
	uint32_t a6 = 0, d1 = 0, d2 = 0;

	d1 = 0u;
	d2 = 0x10101010u;
	a6 = TILE_RAM + 0x1000u;
	count = 0xFu;
	func_00123C(count, d1, d2, a6);
	a6 = TILE_RAM + 0x2000u;
	count = 0xFu;
	func_00123C(count, d1, d2, a6);
	a6 = TILE_RAM + 0x3000u;
	count = 0xFu;
	func_00123C(count, d1, d2, a6);
	io_write8(TILES_603900, 0u);
	io_write8(TILES_603402, 0u);
	io_write8(TILES_603400, 0u);
	io_write8(TILES_603018, 0u);
	io_write8(TILES_603403, 0u);
	io_write8(TILES_603401, 0u);
	io_write8(TILES_603019, 0u);
}

void unreached_0011f0(void)
{
}

void func_001202(uint16_t count, uint32_t a6, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2)
{
	*p_d1 = 0u;
	*p_d2 = 0u;
	*p_d3 = 0u;
	*p_d4 = 0u;
	*p_d5 = 0u;
	*p_d6 = 0u;
	*p_a1 = 0u;
	*p_a2 = 0u;
	func_001212(count, *p_d1, *p_d2, *p_d3, *p_d4, *p_d5, *p_d6, *p_a1, *p_a2, a6);
}

void func_001212(uint16_t count, uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t d6, uint32_t a1, uint32_t a2, uint32_t a6)
{
	uint16_t t65 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0, t23 = 0, t24 = 0, t25 = 0, t26 = 0, t27 = 0, t28 = 0, t29 = 0, t30 = 0, t31 = 0, t32 = 0, t33 = 0, t34 = 0, t35 = 0, t36 = 0, t37 = 0, t38 = 0, t39 = 0, t40 = 0, t41 = 0, t42 = 0, t43 = 0, t44 = 0, t45 = 0, t46 = 0, t47 = 0, t48 = 0, t49 = 0, t50 = 0, t51 = 0, t52 = 0, t53 = 0, t54 = 0, t55 = 0, t56 = 0, t57 = 0, t58 = 0, t59 = 0, t60 = 0, t61 = 0, t62 = 0, t63 = 0, t64 = 0;

	do
	{
		t1 = a6 - 4u;
		mem_write16(t1 + 2u, a2);
		mem_write16(t1, a2 >> 16);
		t2 = t1 - 4u;
		mem_write16(t2 + 2u, a1);
		mem_write16(t2, a1 >> 16);
		t3 = t2 - 4u;
		mem_write16(t3 + 2u, d6);
		mem_write16(t3, d6 >> 16);
		t4 = t3 - 4u;
		mem_write16(t4 + 2u, d5);
		mem_write16(t4, d5 >> 16);
		t5 = t4 - 4u;
		mem_write16(t5 + 2u, d4);
		mem_write16(t5, d4 >> 16);
		t6 = t5 - 4u;
		mem_write16(t6 + 2u, d3);
		mem_write16(t6, d3 >> 16);
		t7 = t6 - 4u;
		mem_write16(t7 + 2u, d2);
		mem_write16(t7, d2 >> 16);
		t8 = t7 - 4u;
		mem_write16(t8 + 2u, d1);
		mem_write16(t8, d1 >> 16);
		t9 = t8 - 4u;
		mem_write16(t9 + 2u, a2);
		mem_write16(t9, a2 >> 16);
		t10 = t9 - 4u;
		mem_write16(t10 + 2u, a1);
		mem_write16(t10, a1 >> 16);
		t11 = t10 - 4u;
		mem_write16(t11 + 2u, d6);
		mem_write16(t11, d6 >> 16);
		t12 = t11 - 4u;
		mem_write16(t12 + 2u, d5);
		mem_write16(t12, d5 >> 16);
		t13 = t12 - 4u;
		mem_write16(t13 + 2u, d4);
		mem_write16(t13, d4 >> 16);
		t14 = t13 - 4u;
		mem_write16(t14 + 2u, d3);
		mem_write16(t14, d3 >> 16);
		t15 = t14 - 4u;
		mem_write16(t15 + 2u, d2);
		mem_write16(t15, d2 >> 16);
		t16 = t15 - 4u;
		mem_write16(t16 + 2u, d1);
		mem_write16(t16, d1 >> 16);
		t17 = t16 - 4u;
		mem_write16(t17 + 2u, a2);
		mem_write16(t17, a2 >> 16);
		t18 = t17 - 4u;
		mem_write16(t18 + 2u, a1);
		mem_write16(t18, a1 >> 16);
		t19 = t18 - 4u;
		mem_write16(t19 + 2u, d6);
		mem_write16(t19, d6 >> 16);
		t20 = t19 - 4u;
		mem_write16(t20 + 2u, d5);
		mem_write16(t20, d5 >> 16);
		t21 = t20 - 4u;
		mem_write16(t21 + 2u, d4);
		mem_write16(t21, d4 >> 16);
		t22 = t21 - 4u;
		mem_write16(t22 + 2u, d3);
		mem_write16(t22, d3 >> 16);
		t23 = t22 - 4u;
		mem_write16(t23 + 2u, d2);
		mem_write16(t23, d2 >> 16);
		t24 = t23 - 4u;
		mem_write16(t24 + 2u, d1);
		mem_write16(t24, d1 >> 16);
		t25 = t24 - 4u;
		mem_write16(t25 + 2u, a2);
		mem_write16(t25, a2 >> 16);
		t26 = t25 - 4u;
		mem_write16(t26 + 2u, a1);
		mem_write16(t26, a1 >> 16);
		t27 = t26 - 4u;
		mem_write16(t27 + 2u, d6);
		mem_write16(t27, d6 >> 16);
		t28 = t27 - 4u;
		mem_write16(t28 + 2u, d5);
		mem_write16(t28, d5 >> 16);
		t29 = t28 - 4u;
		mem_write16(t29 + 2u, d4);
		mem_write16(t29, d4 >> 16);
		t30 = t29 - 4u;
		mem_write16(t30 + 2u, d3);
		mem_write16(t30, d3 >> 16);
		t31 = t30 - 4u;
		mem_write16(t31 + 2u, d2);
		mem_write16(t31, d2 >> 16);
		t32 = t31 - 4u;
		mem_write16(t32 + 2u, d1);
		mem_write16(t32, d1 >> 16);
		t33 = t32 - 4u;
		mem_write16(t33 + 2u, a2);
		mem_write16(t33, a2 >> 16);
		t34 = t33 - 4u;
		mem_write16(t34 + 2u, a1);
		mem_write16(t34, a1 >> 16);
		t35 = t34 - 4u;
		mem_write16(t35 + 2u, d6);
		mem_write16(t35, d6 >> 16);
		t36 = t35 - 4u;
		mem_write16(t36 + 2u, d5);
		mem_write16(t36, d5 >> 16);
		t37 = t36 - 4u;
		mem_write16(t37 + 2u, d4);
		mem_write16(t37, d4 >> 16);
		t38 = t37 - 4u;
		mem_write16(t38 + 2u, d3);
		mem_write16(t38, d3 >> 16);
		t39 = t38 - 4u;
		mem_write16(t39 + 2u, d2);
		mem_write16(t39, d2 >> 16);
		t40 = t39 - 4u;
		mem_write16(t40 + 2u, d1);
		mem_write16(t40, d1 >> 16);
		t41 = t40 - 4u;
		mem_write16(t41 + 2u, a2);
		mem_write16(t41, a2 >> 16);
		t42 = t41 - 4u;
		mem_write16(t42 + 2u, a1);
		mem_write16(t42, a1 >> 16);
		t43 = t42 - 4u;
		mem_write16(t43 + 2u, d6);
		mem_write16(t43, d6 >> 16);
		t44 = t43 - 4u;
		mem_write16(t44 + 2u, d5);
		mem_write16(t44, d5 >> 16);
		t45 = t44 - 4u;
		mem_write16(t45 + 2u, d4);
		mem_write16(t45, d4 >> 16);
		t46 = t45 - 4u;
		mem_write16(t46 + 2u, d3);
		mem_write16(t46, d3 >> 16);
		t47 = t46 - 4u;
		mem_write16(t47 + 2u, d2);
		mem_write16(t47, d2 >> 16);
		t48 = t47 - 4u;
		mem_write16(t48 + 2u, d1);
		mem_write16(t48, d1 >> 16);
		t49 = t48 - 4u;
		mem_write16(t49 + 2u, a2);
		mem_write16(t49, a2 >> 16);
		t50 = t49 - 4u;
		mem_write16(t50 + 2u, a1);
		mem_write16(t50, a1 >> 16);
		t51 = t50 - 4u;
		mem_write16(t51 + 2u, d6);
		mem_write16(t51, d6 >> 16);
		t52 = t51 - 4u;
		mem_write16(t52 + 2u, d5);
		mem_write16(t52, d5 >> 16);
		t53 = t52 - 4u;
		mem_write16(t53 + 2u, d4);
		mem_write16(t53, d4 >> 16);
		t54 = t53 - 4u;
		mem_write16(t54 + 2u, d3);
		mem_write16(t54, d3 >> 16);
		t55 = t54 - 4u;
		mem_write16(t55 + 2u, d2);
		mem_write16(t55, d2 >> 16);
		t56 = t55 - 4u;
		mem_write16(t56 + 2u, d1);
		mem_write16(t56, d1 >> 16);
		t57 = t56 - 4u;
		mem_write16(t57 + 2u, a2);
		mem_write16(t57, a2 >> 16);
		t58 = t57 - 4u;
		mem_write16(t58 + 2u, a1);
		mem_write16(t58, a1 >> 16);
		t59 = t58 - 4u;
		mem_write16(t59 + 2u, d6);
		mem_write16(t59, d6 >> 16);
		t60 = t59 - 4u;
		mem_write16(t60 + 2u, d5);
		mem_write16(t60, d5 >> 16);
		t61 = t60 - 4u;
		mem_write16(t61 + 2u, d4);
		mem_write16(t61, d4 >> 16);
		t62 = t61 - 4u;
		mem_write16(t62 + 2u, d3);
		mem_write16(t62, d3 >> 16);
		t63 = t62 - 4u;
		mem_write16(t63 + 2u, d2);
		mem_write16(t63, d2 >> 16);
		t64 = t63 - 4u;
		mem_write16(t64 + 2u, d1);
		mem_write16(t64, d1 >> 16);
		a6 = t64;
		t65 = count - 1u;
		count = t65;
	} while (t65 != 0xFFFFu);
}

void unreached_001238(uint16_t count, uint32_t a6)
{
	uint32_t d1 = 0, d2 = 0;

	d1 = 0u;
	d2 = 0u;
	func_00123C(count, d1, d2, a6);
}

void func_00123C(uint16_t count, uint32_t d1, uint32_t d2, uint32_t a6)
{
	uint16_t t1 = 0;

	do
	{
		io_write8(a6 - 8u, d1 >> 24);
		io_write8(a6 - 6u, d1 >> 16);
		io_write8(a6 - 4u, d1 >> 8);
		io_write8(a6 - 2u, d1);
		io_write8(a6 - 7u, d2 >> 24);
		io_write8(a6 - 5u, d2 >> 16);
		io_write8(a6 - 3u, d2 >> 8);
		io_write8(a6 - 1u, d2);
		io_write8(a6 - 0x10u, d1 >> 24);
		io_write8(a6 - 0xEu, d1 >> 16);
		io_write8(a6 - 0xCu, d1 >> 8);
		io_write8(a6 - 0xAu, d1);
		io_write8(a6 - 0xFu, d2 >> 24);
		io_write8(a6 - 0xDu, d2 >> 16);
		io_write8(a6 - 0xBu, d2 >> 8);
		io_write8(a6 - 9u, d2);
		io_write8(a6 - 0x18u, d1 >> 24);
		io_write8(a6 - 0x16u, d1 >> 16);
		io_write8(a6 - 0x14u, d1 >> 8);
		io_write8(a6 - 0x12u, d1);
		io_write8(a6 - 0x17u, d2 >> 24);
		io_write8(a6 - 0x15u, d2 >> 16);
		io_write8(a6 - 0x13u, d2 >> 8);
		io_write8(a6 - 0x11u, d2);
		io_write8(a6 - 0x20u, d1 >> 24);
		io_write8(a6 - 0x1Eu, d1 >> 16);
		io_write8(a6 - 0x1Cu, d1 >> 8);
		io_write8(a6 - 0x1Au, d1);
		io_write8(a6 - 0x1Fu, d2 >> 24);
		io_write8(a6 - 0x1Du, d2 >> 16);
		io_write8(a6 - 0x1Bu, d2 >> 8);
		io_write8(a6 - 0x19u, d2);
		io_write8(a6 - 0x28u, d1 >> 24);
		io_write8(a6 - 0x26u, d1 >> 16);
		io_write8(a6 - 0x24u, d1 >> 8);
		io_write8(a6 - 0x22u, d1);
		io_write8(a6 - 0x27u, d2 >> 24);
		io_write8(a6 - 0x25u, d2 >> 16);
		io_write8(a6 - 0x23u, d2 >> 8);
		io_write8(a6 - 0x21u, d2);
		io_write8(a6 - 0x30u, d1 >> 24);
		io_write8(a6 - 0x2Eu, d1 >> 16);
		io_write8(a6 - 0x2Cu, d1 >> 8);
		io_write8(a6 - 0x2Au, d1);
		io_write8(a6 - 0x2Fu, d2 >> 24);
		io_write8(a6 - 0x2Du, d2 >> 16);
		io_write8(a6 - 0x2Bu, d2 >> 8);
		io_write8(a6 - 0x29u, d2);
		io_write8(a6 - 0x38u, d1 >> 24);
		io_write8(a6 - 0x36u, d1 >> 16);
		io_write8(a6 - 0x34u, d1 >> 8);
		io_write8(a6 - 0x32u, d1);
		io_write8(a6 - 0x37u, d2 >> 24);
		io_write8(a6 - 0x35u, d2 >> 16);
		io_write8(a6 - 0x33u, d2 >> 8);
		io_write8(a6 - 0x31u, d2);
		io_write8(a6 - 0x40u, d1 >> 24);
		io_write8(a6 - 0x3Eu, d1 >> 16);
		io_write8(a6 - 0x3Cu, d1 >> 8);
		io_write8(a6 - 0x3Au, d1);
		io_write8(a6 - 0x3Fu, d2 >> 24);
		io_write8(a6 - 0x3Du, d2 >> 16);
		io_write8(a6 - 0x3Bu, d2 >> 8);
		io_write8(a6 - 0x39u, d2);
		io_write8(a6 - 0x48u, d1 >> 24);
		io_write8(a6 - 0x46u, d1 >> 16);
		io_write8(a6 - 0x44u, d1 >> 8);
		io_write8(a6 - 0x42u, d1);
		io_write8(a6 - 0x47u, d2 >> 24);
		io_write8(a6 - 0x45u, d2 >> 16);
		io_write8(a6 - 0x43u, d2 >> 8);
		io_write8(a6 - 0x41u, d2);
		io_write8(a6 - 0x50u, d1 >> 24);
		io_write8(a6 - 0x4Eu, d1 >> 16);
		io_write8(a6 - 0x4Cu, d1 >> 8);
		io_write8(a6 - 0x4Au, d1);
		io_write8(a6 - 0x4Fu, d2 >> 24);
		io_write8(a6 - 0x4Du, d2 >> 16);
		io_write8(a6 - 0x4Bu, d2 >> 8);
		io_write8(a6 - 0x49u, d2);
		io_write8(a6 - 0x58u, d1 >> 24);
		io_write8(a6 - 0x56u, d1 >> 16);
		io_write8(a6 - 0x54u, d1 >> 8);
		io_write8(a6 - 0x52u, d1);
		io_write8(a6 - 0x57u, d2 >> 24);
		io_write8(a6 - 0x55u, d2 >> 16);
		io_write8(a6 - 0x53u, d2 >> 8);
		io_write8(a6 - 0x51u, d2);
		io_write8(a6 - 0x60u, d1 >> 24);
		io_write8(a6 - 0x5Eu, d1 >> 16);
		io_write8(a6 - 0x5Cu, d1 >> 8);
		io_write8(a6 - 0x5Au, d1);
		io_write8(a6 - 0x5Fu, d2 >> 24);
		io_write8(a6 - 0x5Du, d2 >> 16);
		io_write8(a6 - 0x5Bu, d2 >> 8);
		io_write8(a6 - 0x59u, d2);
		io_write8(a6 - 0x68u, d1 >> 24);
		io_write8(a6 - 0x66u, d1 >> 16);
		io_write8(a6 - 0x64u, d1 >> 8);
		io_write8(a6 - 0x62u, d1);
		io_write8(a6 - 0x67u, d2 >> 24);
		io_write8(a6 - 0x65u, d2 >> 16);
		io_write8(a6 - 0x63u, d2 >> 8);
		io_write8(a6 - 0x61u, d2);
		io_write8(a6 - 0x70u, d1 >> 24);
		io_write8(a6 - 0x6Eu, d1 >> 16);
		io_write8(a6 - 0x6Cu, d1 >> 8);
		io_write8(a6 - 0x6Au, d1);
		io_write8(a6 - 0x6Fu, d2 >> 24);
		io_write8(a6 - 0x6Du, d2 >> 16);
		io_write8(a6 - 0x6Bu, d2 >> 8);
		io_write8(a6 - 0x69u, d2);
		io_write8(a6 - 0x78u, d1 >> 24);
		io_write8(a6 - 0x76u, d1 >> 16);
		io_write8(a6 - 0x74u, d1 >> 8);
		io_write8(a6 - 0x72u, d1);
		io_write8(a6 - 0x77u, d2 >> 24);
		io_write8(a6 - 0x75u, d2 >> 16);
		io_write8(a6 - 0x73u, d2 >> 8);
		io_write8(a6 - 0x71u, d2);
		io_write8(a6 - 0x80u, d1 >> 24);
		io_write8(a6 - 0x7Eu, d1 >> 16);
		io_write8(a6 - 0x7Cu, d1 >> 8);
		io_write8(a6 - 0x7Au, d1);
		io_write8(a6 - 0x7Fu, d2 >> 24);
		io_write8(a6 - 0x7Du, d2 >> 16);
		io_write8(a6 - 0x7Bu, d2 >> 8);
		io_write8(a6 - 0x79u, d2);
		io_write8(a6 - 0x88u, d1 >> 24);
		io_write8(a6 - 0x86u, d1 >> 16);
		io_write8(a6 - 0x84u, d1 >> 8);
		io_write8(a6 - 0x82u, d1);
		io_write8(a6 - 0x87u, d2 >> 24);
		io_write8(a6 - 0x85u, d2 >> 16);
		io_write8(a6 - 0x83u, d2 >> 8);
		io_write8(a6 - 0x81u, d2);
		io_write8(a6 - 0x90u, d1 >> 24);
		io_write8(a6 - 0x8Eu, d1 >> 16);
		io_write8(a6 - 0x8Cu, d1 >> 8);
		io_write8(a6 - 0x8Au, d1);
		io_write8(a6 - 0x8Fu, d2 >> 24);
		io_write8(a6 - 0x8Du, d2 >> 16);
		io_write8(a6 - 0x8Bu, d2 >> 8);
		io_write8(a6 - 0x89u, d2);
		io_write8(a6 - 0x98u, d1 >> 24);
		io_write8(a6 - 0x96u, d1 >> 16);
		io_write8(a6 - 0x94u, d1 >> 8);
		io_write8(a6 - 0x92u, d1);
		io_write8(a6 - 0x97u, d2 >> 24);
		io_write8(a6 - 0x95u, d2 >> 16);
		io_write8(a6 - 0x93u, d2 >> 8);
		io_write8(a6 - 0x91u, d2);
		io_write8(a6 - 0xA0u, d1 >> 24);
		io_write8(a6 - 0x9Eu, d1 >> 16);
		io_write8(a6 - 0x9Cu, d1 >> 8);
		io_write8(a6 - 0x9Au, d1);
		io_write8(a6 - 0x9Fu, d2 >> 24);
		io_write8(a6 - 0x9Du, d2 >> 16);
		io_write8(a6 - 0x9Bu, d2 >> 8);
		io_write8(a6 - 0x99u, d2);
		io_write8(a6 - 0xA8u, d1 >> 24);
		io_write8(a6 - 0xA6u, d1 >> 16);
		io_write8(a6 - 0xA4u, d1 >> 8);
		io_write8(a6 - 0xA2u, d1);
		io_write8(a6 - 0xA7u, d2 >> 24);
		io_write8(a6 - 0xA5u, d2 >> 16);
		io_write8(a6 - 0xA3u, d2 >> 8);
		io_write8(a6 - 0xA1u, d2);
		io_write8(a6 - 0xB0u, d1 >> 24);
		io_write8(a6 - 0xAEu, d1 >> 16);
		io_write8(a6 - 0xACu, d1 >> 8);
		io_write8(a6 - 0xAAu, d1);
		io_write8(a6 - 0xAFu, d2 >> 24);
		io_write8(a6 - 0xADu, d2 >> 16);
		io_write8(a6 - 0xABu, d2 >> 8);
		io_write8(a6 - 0xA9u, d2);
		io_write8(a6 - 0xB8u, d1 >> 24);
		io_write8(a6 - 0xB6u, d1 >> 16);
		io_write8(a6 - 0xB4u, d1 >> 8);
		io_write8(a6 - 0xB2u, d1);
		io_write8(a6 - 0xB7u, d2 >> 24);
		io_write8(a6 - 0xB5u, d2 >> 16);
		io_write8(a6 - 0xB3u, d2 >> 8);
		io_write8(a6 - 0xB1u, d2);
		io_write8(a6 - 0xC0u, d1 >> 24);
		io_write8(a6 - 0xBEu, d1 >> 16);
		io_write8(a6 - 0xBCu, d1 >> 8);
		io_write8(a6 - 0xBAu, d1);
		io_write8(a6 - 0xBFu, d2 >> 24);
		io_write8(a6 - 0xBDu, d2 >> 16);
		io_write8(a6 - 0xBBu, d2 >> 8);
		io_write8(a6 - 0xB9u, d2);
		io_write8(a6 - 0xC8u, d1 >> 24);
		io_write8(a6 - 0xC6u, d1 >> 16);
		io_write8(a6 - 0xC4u, d1 >> 8);
		io_write8(a6 - 0xC2u, d1);
		io_write8(a6 - 0xC7u, d2 >> 24);
		io_write8(a6 - 0xC5u, d2 >> 16);
		io_write8(a6 - 0xC3u, d2 >> 8);
		io_write8(a6 - 0xC1u, d2);
		io_write8(a6 - 0xD0u, d1 >> 24);
		io_write8(a6 - 0xCEu, d1 >> 16);
		io_write8(a6 - 0xCCu, d1 >> 8);
		io_write8(a6 - 0xCAu, d1);
		io_write8(a6 - 0xCFu, d2 >> 24);
		io_write8(a6 - 0xCDu, d2 >> 16);
		io_write8(a6 - 0xCBu, d2 >> 8);
		io_write8(a6 - 0xC9u, d2);
		io_write8(a6 - 0xD8u, d1 >> 24);
		io_write8(a6 - 0xD6u, d1 >> 16);
		io_write8(a6 - 0xD4u, d1 >> 8);
		io_write8(a6 - 0xD2u, d1);
		io_write8(a6 - 0xD7u, d2 >> 24);
		io_write8(a6 - 0xD5u, d2 >> 16);
		io_write8(a6 - 0xD3u, d2 >> 8);
		io_write8(a6 - 0xD1u, d2);
		io_write8(a6 - 0xE0u, d1 >> 24);
		io_write8(a6 - 0xDEu, d1 >> 16);
		io_write8(a6 - 0xDCu, d1 >> 8);
		io_write8(a6 - 0xDAu, d1);
		io_write8(a6 - 0xDFu, d2 >> 24);
		io_write8(a6 - 0xDDu, d2 >> 16);
		io_write8(a6 - 0xDBu, d2 >> 8);
		io_write8(a6 - 0xD9u, d2);
		io_write8(a6 - 0xE8u, d1 >> 24);
		io_write8(a6 - 0xE6u, d1 >> 16);
		io_write8(a6 - 0xE4u, d1 >> 8);
		io_write8(a6 - 0xE2u, d1);
		io_write8(a6 - 0xE7u, d2 >> 24);
		io_write8(a6 - 0xE5u, d2 >> 16);
		io_write8(a6 - 0xE3u, d2 >> 8);
		io_write8(a6 - 0xE1u, d2);
		io_write8(a6 - 0xF0u, d1 >> 24);
		io_write8(a6 - 0xEEu, d1 >> 16);
		io_write8(a6 - 0xECu, d1 >> 8);
		io_write8(a6 - 0xEAu, d1);
		io_write8(a6 - 0xEFu, d2 >> 24);
		io_write8(a6 - 0xEDu, d2 >> 16);
		io_write8(a6 - 0xEBu, d2 >> 8);
		io_write8(a6 - 0xE9u, d2);
		io_write8(a6 - 0xF8u, d1 >> 24);
		io_write8(a6 - 0xF6u, d1 >> 16);
		io_write8(a6 - 0xF4u, d1 >> 8);
		io_write8(a6 - 0xF2u, d1);
		io_write8(a6 - 0xF7u, d2 >> 24);
		io_write8(a6 - 0xF5u, d2 >> 16);
		io_write8(a6 - 0xF3u, d2 >> 8);
		io_write8(a6 - 0xF1u, d2);
		io_write8(a6 - 0x100u, d1 >> 24);
		io_write8(a6 - 0xFEu, d1 >> 16);
		io_write8(a6 - 0xFCu, d1 >> 8);
		io_write8(a6 - 0xFAu, d1);
		io_write8(a6 - 0xFFu, d2 >> 24);
		io_write8(a6 - 0xFDu, d2 >> 16);
		io_write8(a6 - 0xFBu, d2 >> 8);
		io_write8(a6 - 0xF9u, d2);
		a6 -= 0x100u;
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
}

void func_0016A8(uint32_t d7, uint32_t carry, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_left_caller)
{
	uint32_t extend = 0;
	uint16_t count = 0;
	uint32_t a0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0;

	while (carry == 0u)
	{
		*p_a5 = func_0016B8_ADDRESS;
		a0 = *p_a5;
		func_01977A();
		*p_d5 = func_0199B0();
		func_019892();
		func_019924(p_d2, p_d6, p_a1, p_a2, p_a3);
		*p_a4 = 0x19562u;
		func_0198AA((uint8_t)*p_a1, (uint8_t)*p_a2, (uint16_t)*p_a3, p_d3, p_d6, &d7);
		func_019892();
		*p_a6 = 0x19576u;
		func_0197DE(p_d0, p_d4, p_a5, &carry);
		switch (a0)
		{
		case func_00110E_ADDRESS:
			func_00110E((uint8_t)d7, p_d0, p_d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a3, p_a4, p_a5, p_a6, p_left_caller);
			return;
		case func_0016A8_ADDRESS:
			continue;
		case func_0016B8_ADDRESS:
			func_0016B8(d7, p_d0, p_d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a3, p_a4, p_a5, p_a6, p_left_caller);
			return;
		case func_0019A4_ADDRESS:
			func_0019A4(d7, carry, p_d0, p_d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a3, p_a4, p_a5, p_a6, p_left_caller);
			return;
		case func_05AFFE_ADDRESS:
			func_05AFFE((uint8_t)d7, carry);
			return;
		}
	}
	func_0017EA(&ignored, &ignored_2);
	*p_a5 = eeprom_bad_text_ADDRESS;
	func_001870(*p_a5, &ignored, &ignored_3, &extend);
	for (;;)
	{
		count = 0x7FFFu;
		do
		{
			t1 = count - 1u;
			count = t1;
		} while (t1 != 0xFFFFu);
		t2 = io_read8(IO_1C0401);
	}
}

void func_0016B8(uint32_t d7, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_left_caller)
{
	uint32_t extend = 0;
	uint16_t count = 0, count_2 = 0;
	uint8_t t2 = 0, t5 = 0;
	uint16_t t1 = 0, t3 = 0, t4 = 0;

	func_0017EA(p_d5, p_d6);
	*p_a5 = eeprom_initialized_text_ADDRESS;
	func_001870(*p_a5, p_d5, p_a4, &extend);
	count = 0x9Fu;
	do
	{
		count_2 = 0x7FFFu;
		do
		{
			t1 = count_2 - 1u;
			count_2 = t1;
		} while (t1 != 0xFFFFu);
		t2 = io_read8(IO_1C0401);
		t3 = count - 1u;
		count = t3;
	} while (t3 != 0xFFFFu);
	if ((io_read8(IO_1C0103) & 0x80u) != 0u)
	{
		func_001102(d7, p_d0, p_d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a3, p_a4, p_a5, p_a6, p_left_caller);
		return;
	}
	*p_a5 = test_switch_on_text_ADDRESS;
	func_001870(*p_a5, p_d5, p_a4, &extend);
	for (;;)
	{
		count_2 = 0x7FFFu;
		if ((io_read8(IO_1C0103) & 0x80u) != 0u)
			break;
		do
		{
			t4 = count_2 - 1u;
			count_2 = t4;
		} while (t4 != 0xFFFFu);
		t5 = io_read8(IO_1C0401);
	}
	func_001102(d7, p_d0, p_d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a3, p_a4, p_a5, p_a6, p_left_caller);
}

void func_0017EA(uint32_t *p_d5, uint32_t *p_d6)
{
	uint16_t count = 0, count_2 = 0;
	uint32_t a4 = 0, a5 = 0, d5 = 0, d6 = 0;
	uint8_t t9 = 0;
	uint16_t t2 = 0, t4 = 0, t6 = 0, t7 = 0, t8 = 0, t10 = 0;
	uint32_t t1 = 0, t3 = 0, t5 = 0;

	a4 = PALETTE_RAM;
	a5 = palettes_00e1c0_ADDRESS;
	count = 7u;
	do
	{
		t1 = a4;
		a4 += 4u;
		io_write32(t1, DATA32(a5));
		t2 = count - 1u;
		count = t2;
		a5 += 4u;
	} while (t2 != 0xFFFFu);
	a5 = palettes_00e1e0_ADDRESS;
	count = 7u;
	do
	{
		t3 = a4;
		a4 += 4u;
		io_write32(t3, DATA32(a5));
		t4 = count - 1u;
		count = t4;
		a5 += 4u;
	} while (t4 != 0xFFFFu);
	count_2 = 5u;
	do
	{
		a5 = palettes_00e1c0_ADDRESS;
		count = 7u;
		do
		{
			t5 = a4;
			a4 += 4u;
			io_write32(t5, DATA32(a5));
			t6 = count - 1u;
			count = t6;
			a5 += 4u;
		} while (t6 != 0xFFFFu);
		t7 = count_2 - 1u;
		count_2 = t7;
	} while (t7 != 0xFFFFu);
	a4 = PALETTE_RAM + 0x100u;
	count_2 = 0x3BFu;
	d6 = 0u;
	do
	{
		io_write32(a4, d6);
		t8 = count_2 - 1u;
		count_2 = t8;
		a4 += 4u;
	} while (t8 != 0xFFFFu);
	t9 = io_read8(IO_1C0401);
	a4 = TILE_RAM;
	d6 = 0x10101010u;
	d5 = 0u;
	count_2 = 0x1FFu;
	do
	{
		io_write8(a4, d5 >> 24);
		io_write8(a4 + 2u, d5 >> 16);
		io_write8(a4 + 4u, d5 >> 8);
		io_write8(a4 + 6u, d5);
		io_write8(a4 + 1u, d6 >> 24);
		io_write8(a4 + 3u, d6 >> 16);
		io_write8(a4 + 5u, d6 >> 8);
		io_write8(a4 + 7u, d6);
		a4 += 8u;
		t10 = count_2 - 1u;
		count_2 = t10;
	} while (t10 != 0xFFFFu);
	*p_d5 = d5;
	*p_d6 = d6;
}

void func_001864(uint8_t count_2, uint32_t a5, uint32_t *p_a4, uint32_t *p_extend)
{
	uint32_t extend = *p_extend;
	uint32_t a5_2 = 0, ignored = 0;

	a5_2 = mem_read32(a5 + (uint16_t)((count_2 & 0x7Fu) << 2));
	func_001870(a5_2, &ignored, p_a4, &extend);
	*p_extend = extend;
}

void func_001870(uint32_t a5, uint32_t *p_d5, uint32_t *p_a4, uint32_t *p_extend)
{
	uint32_t extend = *p_extend;
	uint32_t carry = 0;
	uint8_t d4 = 0;
	uint16_t d5 = 0;
	uint32_t a4 = 0;

	for (;;)
	{
		a4 = 0x600000u + (int16_t)mem_read16(a5);
		a5 += 2u;
		d5 = mem_read16(a5);
		carry = ((uint8_t)d5 >> 3) & 1u;
		extend = carry;
		d5 = (uint16_t)((d5 & ~0xFFu) | (uint8_t)((uint32_t)d5 << 5));
		a5 += 2u;
		for (;;)
		{
			d4 = mem_read8(a5);
			a5++;
			if (d4 == 0x3Fu)
			{
				*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
				*p_a4 = a4;
				*p_extend = extend;
				return;
			}
			if (d4 == 0x2Fu)
				break;
			carry = d4 < 0x30u;
			extend = carry;
			io_write8(a4, (uint8_t)d5);
			a4++;
			io_write8(a4, (uint8_t)(d4 - 0x30u));
			a4++;
		}
	}
}

void func_0019A4(uint32_t d7, uint32_t carry, uint32_t *p_count, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_left_caller)
{
	uint16_t d2 = (uint16_t)*p_d2;
	uint16_t a2 = (uint16_t)*p_a2;
	uint16_t a4 = (uint16_t)*p_a4;
	uint32_t extend = 0;
	uint16_t a0 = 0, a1 = 0, count_2 = 0, count_3 = 0, d4 = 0;
	uint32_t a2_2 = 0, a4_2 = 0, a5 = 0, count = 0, d1 = 0, d2_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint8_t t3 = 0;
	uint16_t t1 = 0, t2 = 0, t4 = 0;

	if (carry)
		d7 = d7 | 1u;
	d7 = d7 << 1;
	a0 = (uint16_t)d2;
	a1 = (uint16_t)a4;
	func_0017EA(&ignored, &ignored_2);
	a5 = rom_ram_check_ok_text_ADDRESS;
	func_001870(a5, &ignored, &a4_2, &extend);
	count_2 = 0xEu;
	d7 = d7 >> 1;
	d1 = d7;
	do
	{
		carry = d1 & 1u;
		extend = carry;
		d1 = d1 >> 1;
		if (carry)
		{
			a5 = rom_ram_check_bad_texts_ADDRESS;
			func_001864((uint8_t)count_2, a5, &a4_2, &extend);
		}
		t1 = count_2 - 1u;
		count_2 = t1;
	} while (t1 != 0xFFFFu);
	if ((d7 & 0x1Eu) != 0u)
	{
		a5 = data_001e80_ADDRESS;
		d4 = (uint16_t)a0;
		func_001C68(d4, &ignored_3, &a5, &extend);
		d4 = (uint16_t)a1;
		func_001C68(d4, &ignored_3, &a5, &extend);
		d4 = (uint16_t)a2;
		func_001C68(d4, &ignored_3, &a5, &extend);
		d4 = (uint16_t)*p_a3;
		func_001C68(d4, &a4_2, &a5, &extend);
	}
	do
	{
		count = 0x1Fu;
		do
		{
			count_3 = 0x7FFFu;
			do
			{
				t2 = count_3 - 1u;
				count_3 = t2;
			} while (t2 != 0xFFFFu);
			t3 = io_read8(IO_1C0401);
			t4 = count - 1u;
			count = t4;
		} while (t4 != 0xFFFFu);
	} while (d7 != 0u);
	*p_count = count;
	*p_d2 = d2_2;
	*p_a2 = a2_2;
	*p_a4 = a4_2;
	*p_a5 = a5;
	func_001A56(p_count, p_d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a3, p_a4, p_a5, p_a6, p_left_caller);
}

void unreached_001a54(uint32_t d0, uint32_t a3, uint32_t a4)
{
	uint32_t ignored = 0, ignored_10 = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0, ignored_9 = 0;

	func_001A56(&d0, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &a3, &a4, &ignored_8, &ignored_9, &ignored_10);
}

void func_001A56(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_left_caller)
{
	func_001156(p_d0, p_d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a3, p_a4, p_a5, p_a6, p_left_caller);
}

void func_001A5C(uint16_t d0, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d7)
{
	uint32_t d7 = *p_d7;
	uint32_t carry = 0, extend = 0;
	uint16_t count = 0, count_2 = 0, count_3 = 0;
	uint32_t a1 = 0, d1 = 0, d4 = 0;
	uint8_t t2 = 0, t6 = 0, t9 = 0, t13 = 0;
	uint16_t t1 = 0, t3 = 0, t4 = 0, t5 = 0, t7 = 0, t8 = 0, t10 = 0, t11 = 0, t12 = 0, t14 = 0;

	carry = (d7 >> 30) & 1u;
	extend = carry;
	d7 = d7 << 2;
	d1 = 0u;
	for (;;)
	{
		a1 = a0;
		count = (uint16_t)d0;
		do
		{
			count_2 = 0x3FFu;
			do
			{
				mem_write32(a1, d1);
				t1 = count_2 - 1u;
				count_2 = t1;
				a1 += 4u;
			} while (t1 != 0xFFFFu);
			t2 = io_read8(IO_1C0401);
			t3 = count - 1u;
			count = t3;
		} while (t3 != 0xFFFFu);
		a1 = a0;
		count = (uint16_t)d0;
		do
		{
			count_2 = 0x3FFu;
			do
			{
				d4 = mem_read32(a1);
				a1 += 4u;
				if (d4 != d1)
				{
					count_3 = 3u;
					do
					{
						if ((uint8_t)d4 != (uint8_t)d1)
							d7 = d7 | mem_read8(a2 + (int16_t)count_3);
						d4 = m68k_shift(M68K_ROR, d4, 8u, extend, 32);
						t4 = count_3 - 1u;
						count_3 = t4;
					} while (t4 != 0xFFFFu);
				}
				t5 = count_2 - 1u;
				count_2 = t5;
			} while (t5 != 0xFFFFu);
			t6 = io_read8(IO_1C0401);
			t7 = count - 1u;
			count = t7;
		} while (t7 != 0xFFFFu);
		if (d1 == 0xFFFFFFFFu)
			break;
		carry = d1 + 0x55555555u < d1;
		extend = carry;
		d1 += 0x55555555u;
	}
	d1 = 0x10203u;
	a1 = a0;
	count = (uint16_t)d0;
	do
	{
		count_2 = 0x3FFu;
		do
		{
			mem_write32(a1, d1);
			carry = d1 + 0x4040404u < d1;
			extend = carry;
			d1 += 0x4040404u;
			a1 += 4u;
			if ((uint16_t)d1 == 0x303u)
				d1 = 0x10203u;
			t8 = count_2 - 1u;
			count_2 = t8;
		} while (t8 != 0xFFFFu);
		t9 = io_read8(IO_1C0401);
		t10 = count - 1u;
		count = t10;
	} while (t10 != 0xFFFFu);
	d1 = 0x10203u;
	a1 = a0;
	count = (uint16_t)d0;
	do
	{
		count_2 = 0x3FFu;
		do
		{
			d4 = mem_read32(a1);
			a1 += 4u;
			if (d4 != d1)
			{
				count_3 = 3u;
				do
				{
					if ((uint8_t)d4 != (uint8_t)d1)
						d7 = d7 | mem_read8(a2 + (int16_t)count_3);
					d4 = m68k_shift(M68K_ROR, d4, 8u, extend, 32);
					d1 = m68k_shift(M68K_ROR, d1, 8u, extend, 32);
					t11 = count_3 - 1u;
					count_3 = t11;
				} while (t11 != 0xFFFFu);
			}
			carry = d1 + 0x4040404u < d1;
			extend = carry;
			d1 += 0x4040404u;
			if ((uint16_t)d1 == 0x303u)
				d1 = 0x10203u;
			t12 = count_2 - 1u;
			count_2 = t12;
		} while (t12 != 0xFFFFu);
		t13 = io_read8(IO_1C0401);
		t14 = count - 1u;
		count = t14;
	} while (t14 != 0xFFFFu);
	*p_d4 = d4;
	*p_d7 = d7;
}

void func_001B30(uint16_t d0, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d7)
{
	*p_d7 = *p_d7 << 2;
	func_001B32(d0, a0, a2, p_d4, p_d7);
}

void func_001B32(uint16_t d0, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d7)
{
	uint32_t d4 = *p_d4;
	uint8_t d7 = (uint8_t)*p_d7;
	uint32_t carry = 0, extend = 0;
	uint16_t count = 0, count_2 = 0, count_3 = 0;
	uint32_t a1 = 0, d1 = 0;
	uint8_t t2 = 0, t6 = 0, t9 = 0, t13 = 0;
	uint16_t t1 = 0, t3 = 0, t4 = 0, t5 = 0, t7 = 0, t8 = 0, t10 = 0, t11 = 0, t12 = 0, t14 = 0;

	d1 = 0u;
	for (;;)
	{
		a1 = a0;
		count = (uint16_t)d0;
		do
		{
			count_2 = 0x3FFu;
			do
			{
				io_write8(a1, d1);
				a1++;
				io_write8(a1, d1);
				a1++;
				io_write8(a1, d1);
				a1++;
				io_write8(a1, d1);
				t1 = count_2 - 1u;
				count_2 = t1;
				a1++;
			} while (t1 != 0xFFFFu);
			t2 = io_read8(IO_1C0401);
			t3 = count - 1u;
			count = t3;
		} while (t3 != 0xFFFFu);
		a1 = a0;
		count = (uint16_t)d0;
		do
		{
			count_2 = 0x3FFu;
			do
			{
				d4 = ((d4 & ~0xFFu) | io_read8(a1)) << 8;
				a1++;
				d4 = (d4 | io_read8(a1)) << 8;
				a1++;
				d4 |= io_read8(a1);
				carry = (d4 >> 24) & 1u;
				extend = carry;
				a1++;
				d4 = (d4 << 8) | io_read8(a1);
				a1++;
				if (d4 != d1)
				{
					count_3 = 3u;
					do
					{
						if ((uint8_t)d4 != (uint8_t)d1)
							d7 |= mem_read8(a2 + (int16_t)count_3);
						d4 = m68k_shift(M68K_ROR, d4, 8u, extend, 32);
						t4 = count_3 - 1u;
						count_3 = t4;
					} while (t4 != 0xFFFFu);
				}
				t5 = count_2 - 1u;
				count_2 = t5;
			} while (t5 != 0xFFFFu);
			t6 = io_read8(IO_1C0401);
			t7 = count - 1u;
			count = t7;
		} while (t7 != 0xFFFFu);
		if (d1 == 0xFFFFFFFFu)
			break;
		d1 += 0x55555555u;
	}
	d1 = 0x10203u;
	a1 = a0;
	count = (uint16_t)d0;
	do
	{
		count_2 = 0x3FFu;
		do
		{
			d1 = m68k_shift(M68K_ROL, d1, 8u, extend, 32);
			io_write8(a1, d1);
			d1 = m68k_shift(M68K_ROL, d1, 8u, extend, 32);
			a1++;
			io_write8(a1, d1);
			d1 = m68k_shift(M68K_ROL, d1, 8u, extend, 32);
			a1++;
			io_write8(a1, d1);
			d1 = m68k_shift(M68K_ROL, d1, 8u, extend, 32);
			a1++;
			io_write8(a1, d1);
			carry = d1 + 0x4040404u < d1;
			extend = carry;
			d1 += 0x4040404u;
			a1++;
			if ((uint16_t)d1 == 0x303u)
				d1 = 0x10203u;
			t8 = count_2 - 1u;
			count_2 = t8;
		} while (t8 != 0xFFFFu);
		t9 = io_read8(IO_1C0401);
		t10 = count - 1u;
		count = t10;
	} while (t10 != 0xFFFFu);
	d1 = 0x10203u;
	a1 = a0;
	count = (uint16_t)d0;
	do
	{
		count_2 = 0x3FFu;
		do
		{
			d4 = ((d4 & ~0xFFu) | io_read8(a1)) << 8;
			a1++;
			d4 = (d4 | io_read8(a1)) << 8;
			a1++;
			d4 |= io_read8(a1);
			carry = (d4 >> 24) & 1u;
			extend = carry;
			a1++;
			d4 = (d4 << 8) | io_read8(a1);
			a1++;
			if (d4 != d1)
			{
				count_3 = 3u;
				do
				{
					if ((uint8_t)d4 != (uint8_t)d1)
						d7 |= mem_read8(a2 + (int16_t)count_3);
					d4 = m68k_shift(M68K_ROR, d4, 8u, extend, 32);
					d1 = m68k_shift(M68K_ROR, d1, 8u, extend, 32);
					t11 = count_3 - 1u;
					count_3 = t11;
				} while (t11 != 0xFFFFu);
			}
			d1 += 0x4040404u;
			if ((uint16_t)d1 == 0x303u)
				d1 = 0x10203u;
			t12 = count_2 - 1u;
			count_2 = t12;
		} while (t12 != 0xFFFFu);
		t13 = io_read8(IO_1C0401);
		t14 = count - 1u;
		count = t14;
	} while (t14 != 0xFFFFu);
	*p_d4 = d4;
	*p_d7 = (*p_d7 & 0xFFFFFF00u) | d7;
}

void func_001C30(uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a4)
{
	uint32_t d7 = *p_d7;
	uint32_t a4 = *p_a4;
	uint16_t count = 0, count_2 = 0, d5 = 0;
	uint32_t a5 = 0, d6 = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0, t3 = 0;

	a5 = mem_read32(a4);
	a4 += 4u;
	count = (uint16_t)(mem_read16(a4) - 1u);
	d6 = 0u;
	d5 = 0u;
	a4 += 2u;
	do
	{
		count_2 = 0xFFFu;
		do
		{
			d5 = mem_read8(a5);
			d6 = (uint16_t)(d6 + d5);
			a5 += 2u;
			t1 = count_2 - 1u;
			count_2 = t1;
		} while (t1 != 0xFFFFu);
		t2 = io_read8(IO_1C0401);
		t3 = count - 1u;
		count = t3;
	} while (t3 != 0xFFFFu);
	a5 = mem_read32(a4);
	a4 += 4u;
	if (d6 != mem_read16(a5))
		d7 = d7 | 1u;
	d7 = d7 << 1;
	*p_d6 = d6;
	*p_d7 = d7;
	*p_a4 = a4;
}

void func_001C68(uint16_t d4, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_extend)
{
	uint32_t extend = *p_extend;
	uint32_t carry = 0;
	uint8_t d6 = 0;
	uint16_t count = 0;
	uint32_t a4 = 0;
	uint16_t t1 = 0;

	a4 = mem_read32(*p_a5);
	count = 3u;
	*p_a5 += 4u;
	do
	{
		d4 = m68k_shift(M68K_ROL, (uint16_t)d4, 4u, extend, 16);
		d6 = d4 & 0xFu;
		if (d6 >= 0xAu)
		{
			carry = (uint8_t)(d6 + 7u) < d6;
			extend = carry;
			d6 += 7u;
		}
		mem_write8(a4, 0u);
		a4++;
		mem_write8(a4, d6);
		t1 = count - 1u;
		count = t1;
		a4++;
	} while (t1 != 0xFFFFu);
	*p_a4 = a4;
	*p_extend = extend;
}

void func_001E90(void)
{
	write_status(0x2600u);
	take_interrupts();
	return_from_exception();
}

void func_001E9A(void)
{
	write_status(0x2000u);
	take_interrupts();
	return_from_exception();
}

void func_001EA4(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_left_caller)
{
	uint32_t ignored = 0;

	write_status(0x2600u);
	take_interrupts();
	io_write8(TILES_603A00, 0u);
	func_001150(p_d0, p_d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a3, p_a4, p_a5, &ignored, p_left_caller);
}

void func_001EBC(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_left_caller)
{
	uint32_t ignored = 0;

	write_status(0x2600u);
	take_interrupts();
	io_write8(TILES_603A00, 0u);
	func_001156(p_d0, p_d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a3, p_a4, p_a5, &ignored, p_left_caller);
}

void func_001ED4(void)
{
	for (;;)
	{
	}
}

void unreached_001ed8(uint8_t d0)
{
	uint16_t count = 0;
	uint32_t a0 = 0;
	uint16_t t1 = 0;

	a0 = TILE_RAM + 0x11Au;
	count = 0x1Bu;
	do
	{
		io_write8(a0, 0u);
		io_write8(a0 + 1u, d0);
		a0 += 0x80u;
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
}

void func_001EF2(void)
{
	uint32_t a0 = 0, a1 = 0, a2 = 0, a3 = 0, a4 = 0, a5 = 0, a6 = 0, d0 = 0, d1 = 0, d2 = 0, d3 = 0, d4 = 0, d5 = 0, d6 = 0, d7 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, stack_10 = 0, stack_14 = 0, stack_18 = 0, stack_1C = 0, stack_20 = 0, stack_24 = 0, stack_28 = 0, stack_2C = 0, stack_30 = 0, stack_34 = 0, stack_38 = 0, stack_3C = 0;
	uint8_t t1 = 0;

	stack_3C = d0;
	stack_38 = d1;
	stack_34 = d2;
	stack_30 = d3;
	stack_2C = d4;
	stack_28 = d5;
	stack_24 = d6;
	stack_20 = d7;
	stack_1C = a0;
	stack_18 = a1;
	stack_14 = a2;
	stack_10 = a3;
	stack_C = a4;
	stack_8 = a5;
	stack = a6;
	unk_1040A1 &= ~4u;
	io_write8(TILES_603A00, unk_1040A1);
	t1 = io_read8(IO_1C0401);
	func_001FC4();
	func_0026A2();
	func_0025CA();
	d0 = stack_3C;
	d1 = stack_38;
	d2 = stack_34;
	d3 = stack_30;
	d4 = stack_2C;
	d5 = stack_28;
	d6 = stack_24;
	d7 = stack_20;
	a0 = stack_1C;
	a1 = stack_18;
	a2 = stack_14;
	a3 = stack_10;
	a4 = stack_C;
	a5 = stack_8;
	a6 = stack;
	unk_1040A1 |= 4u;
	io_write8(TILES_603A00, unk_1040A1);
	if (unk_10473E != 0u)
	{
		return_from_exception();
		return;
	}
	unk_10473E = 0xFFu;
	unk_104700 = d0;
	unk_104704 = d1;
	unk_104708 = d2;
	unk_10470C = d3;
	unk_104710 = d4;
	unk_104714 = d5;
	unk_104718 = d6;
	unk_10471C = d7;
	unk_104720 = a0;
	unk_104724 = a1;
	unk_104728 = a2;
	unk_10472C = a3;
	unk_104730 = a4;
	unk_104734 = a5;
	unk_104738 = a6;
	io_write8(SPRITE_CONTROL_5A000C, d0);
	write_status(0u);
	take_interrupts();
	unk_104176++;
	func_00B1D0((uint8_t)d6);
	func_001FF2(&d0, &d1, &d2, &d3, &d4, &d5);
	d6 = func_0020B2(d6);
	unk_104162 = 0u;
	do
	{
	} while ((io_read8(IO_1C0103) & 4u) != 0u);
	switch ((uint32_t)(int8_t)unk_104001)
	{
	case 0:
		func_002254();
		break;
	case 1:
		func_0023BA(d0, d1, d2, d3, d4, (uint8_t)d5, d6, a1, a2);
		break;
	case 2:
		func_0025DC(d0, d1, d2, d3, d4, d6, a1, a2);
		break;
	case 3:
		func_002660();
		break;
	}
	unk_10404C = 0u;
	unk_10473E = 0u;
}

void func_001FC4(void)
{
	unk_104043 = unk_104042;
	unk_104042 = unk_104041;
	unk_104041 = unk_104040;
	unk_104040 = ~io_read8(IO_1C0101);
}

void func_001FF2(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5)
{
	uint16_t d0 = (uint16_t)*p_d0;
	uint16_t d1 = (uint16_t)*p_d1;
	uint16_t d2 = (uint16_t)*p_d2;
	uint16_t d3 = (uint16_t)*p_d3;
	uint16_t d4 = (uint16_t)*p_d4;
	uint16_t d5 = (uint16_t)*p_d5;
	uint8_t d1_2 = 0, d2_2 = 0;
	uint32_t d0_2 = 0, d1_3 = 0, d2_3 = 0, d3_2 = 0, d4_2 = 0, d5_2 = 0;
	uint16_t stack = 0, stack_4 = 0, stack_6 = 0, stack_8 = 0, stack_A = 0, stack_C = 0;

	unk_104057 = unk_104056;
	unk_104056 = unk_104055;
	unk_104055 = unk_104054;
	unk_104073 = unk_104072;
	unk_104072 = unk_104071;
	unk_104071 = unk_104070;
	unk_104064 = unk_104060;
	unk_104060 = (((uint32_t)unk_10405C << 24u) | ((uint32_t)unk_10405D << 16u) | ((uint32_t)unk_10405E << 8u) | unk_10405F);
	unk_10405C = unk_104058;
	unk_10405D = unk_104059;
	unk_10405E = unk_10405A;
	unk_10405F = unk_10405B;
	stack_C = d0;
	stack_A = d1;
	stack_8 = d2;
	stack_6 = d3;
	stack_4 = d4;
	stack = d5;
	unk_104054 = ~io_read8(IO_1C0101);
	d1_2 = (uint8_t)~io_read8(IO_1C0001);
	unk_104058 = d1_2;
	d2_2 = (uint8_t)~io_read8(IO_1C0003);
	unk_104059 = d2_2;
	unk_104194 += d1_2 + d2_2;
	unk_10405A = ~io_read8(IO_1C0005);
	unk_10405B = ~io_read8(IO_1C0007);
	unk_104070 = ~io_read8(IO_1C0103);
	d0_2 = (int16_t)stack_C;
	d1_3 = (int16_t)stack_A;
	d2_3 = (int16_t)stack_8;
	d3_2 = (int16_t)stack_6;
	d4_2 = stack_4;
	d5_2 = (int16_t)stack;
	*p_d0 = d0_2;
	*p_d1 = d1_3;
	*p_d2 = d2_3;
	*p_d3 = d3_2;
	*p_d4 = d4_2;
	*p_d5 = d5_2;
}

uint32_t func_0020B2(uint32_t d6)
{
	uint32_t a3 = 0, a4 = 0, a5 = 0, a6 = 0;

	if ((unk_106118 & 4u) == 0u)
	{
		io_write8(TILES_603402, unk_1040C8);
		io_write8(TILES_603400, unk_1040C9);
	}
	else
	{
		a3 = TILES_603400;
		a4 = unk_1040C8_ADDRESS;
		a5 = unk_106132_ADDRESS;
		a6 = unk_10616C_ADDRESS;
		d6 = func_002208(a3, a4, a5, a6);
		unk_10613A = unk_106136;
		unk_106174 = unk_106170;
		unk_106136 = unk_106132;
		unk_106170 = unk_10616C;
	}
	unk_104080 = unk_1040E0;
	unk_1040E0 = AT32(unk_1040C8, -3);
	io_write8(TILES_603018, (uint8_t)(unk_1040CC >> 16u));
	unk_104084 = unk_1040E4;
	unk_1040E4 = unk_1040CC;
	if ((unk_106119 & 4u) == 0u)
	{
		io_write8(TILES_603403, (uint8_t)(unk_1040D0 >> 24u));
		io_write8(TILES_603401, (uint8_t)(unk_1040D0 >> 16u));
	}
	else
	{
		a3 = TILES_603401;
		a4 = unk_1040D0_ADDRESS;
		a5 = unk_10613E_ADDRESS;
		a6 = unk_106178_ADDRESS;
		d6 = func_002208(a3, a4, a5, a6);
		unk_106146 = unk_106142;
		unk_106180 = unk_10617C;
		unk_106142 = unk_10613E;
		unk_10617C = unk_106178;
	}
	unk_104088 = unk_1040E8;
	unk_1040E8 = unk_1040D0;
	io_write8(TILES_603019, (uint8_t)(unk_1040D4 >> 16u));
	unk_10408C = unk_1040EC;
	unk_1040EC = unk_1040D4;
	unk_104090 = unk_1040F0;
	unk_1040F0 = unk_1040D8;
	unk_104094 = unk_1040F4;
	unk_1040F4 = unk_1040DC;
	return d6;
}

uint32_t func_002208(uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)
{
	uint16_t count = 0;
	uint32_t count_2 = 0;
	uint8_t t1 = 0, t3 = 0;
	uint16_t t2 = 0, t4 = 0, t5 = 0;

	count = 0x1Fu;
	count_2 = unk_106121;
	do
	{
		io_write8(a3 + 2u, mem_read8(a5));
		io_write8(a3, mem_read8(a5 + 1u));
		t1 = count - 1u;
		count = t1;
		a3 += 0x20u;
		if ((int8_t)t1 < 0)
			return count_2;
		t2 = count_2 - 1u;
		count_2 = t2;
	} while (t2 != 0xFFFFu);
	count_2 = unk_106163;
	do
	{
		io_write8(a3 + 2u, mem_read8(a6));
		io_write8(a3, mem_read8(a6 + 1u));
		t3 = count - 1u;
		count = t3;
		a3 += 0x20u;
		if ((int8_t)t3 < 0)
			return count_2;
		t4 = count_2 - 1u;
		count_2 = t4;
	} while (t4 != 0xFFFFu);
	do
	{
		io_write8(a3 + 2u, mem_read8(a4));
		io_write8(a3, mem_read8(a4 + 1u));
		t5 = count - 1u;
		count = t5;
		a3 += 0x20u;
	} while (t5 != 0xFFFFu);
	return count_2;
}

void func_002254(void)
{
	switch ((uint32_t)(int8_t)(uint8_t)unk_104002)
	{
	case 0:
		func_00227A();
		break;
	case 1:
		func_0022D2();
		break;
	case 2:
		func_0022F6();
		break;
	}
	func_002618();
}

void func_00227A(void)
{
	uint8_t d7 = 0;
	uint16_t d7_2 = 0;

	unk_1040A4 = 0u;
	io_write8(TILES_603E00, 0u);
	io_write8(TILES_603B00, 0u);
	func_00233C();
	unk_10418C = 0u;
	d7 = 0xFAu;
	if (unk_104394 != 0u)
		d7 = 0xFBu;
	func_00B1B2(d7);
	unk_104164 = 1u;
	unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
	unk_104136++;
	d7_2 = 1u;
	func_002666(d7_2);
}

void func_0022D2(void)
{
	if (unk_104136 == 0u)
	{
		func_0022E6();
		unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
	}
}

void func_0022E6(void)
{
	unk_104004 = 1u;
}

void func_0022F6(void)
{
	uint8_t t1 = 0;

	t1 = unk_104004;
	unk_104004 = t1 - 1u;
	if (t1 == 1u || unk_10404C != 0u || (((unk_104058 | unk_104059 | unk_10405A | unk_10405B) & 0x30u) != 0u && unk_104380 != 0u))
	{
		unk_104001++;
		unk_104002 &= 0xFF00u;
		return;
	}
}

void func_00233C(void)
{
	uint8_t d6 = 0, d7 = 0;

	d7 = unk_1040A7 & ~1u;
	d6 = unk_1040AC & ~3u;
	io_write8(0x5A0000u, 3u);
	io_write8(SPRITE_CONTROL_5A0001, 0xA3u);
	io_write8(SPRITE_CONTROL_5A0004, 2u);
	io_write8(SPRITE_CONTROL_5A0005, 0xF9u);
	if (unk_10439E != 0u)
	{
		d7 ^= 1u;
		d6 ^= 3u;
		io_write8(0x5A0000u, 0u);
		io_write8(SPRITE_CONTROL_5A0001, 0x5Du);
		io_write8(SPRITE_CONTROL_5A0004, 3u);
		io_write8(SPRITE_CONTROL_5A0005, 0xF9u);
	}
	unk_1040A7 = d7;
	io_write8(TILES_603D00, d7);
	unk_1040AC = d6;
	io_write8(SPRITE_CONTROL_5A0009, d6);
}

void func_0023BA(uint32_t d0, uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint8_t d5, uint32_t d6, uint32_t a1, uint32_t a2)
{
	uint8_t d7 = 0;

	switch ((uint32_t)(int8_t)(uint8_t)unk_104002)
	{
	case 0:
		func_00296A();
		break;
	case 1:
		func_002984();
		break;
	case 2:
		func_002D1E();
		break;
	case 3:
		func_002D3A(d5, a1, a2);
		break;
	case 4:
		func_002DEC();
		break;
	case 5:
		func_0030DE(d0, d1, d2, d3, d4, d6, a1, a2);
		break;
	case 6:
		func_0032DE();
		break;
	case 7:
		func_00331C();
		break;
	case 8:
		func_0033DA(a1, a2);
		break;
	case 9:
		func_002430();
		break;
	}
	func_003FA6();
	if (unk_1041E0 != 0u)
	{
		d7 = 0u;
		func_00B18C(d7, 0u);
		unk_104002 &= 0xFF00u;
		unk_104005 = 0u;
		unk_104007 = 0u;
		unk_104009 = 0u;
		unk_104001++;
	}
	func_002618();
}

void func_002430(void)
{
	if (unk_10404C != 0u)
	{
		func_002CE6();
		return;
	}
	switch ((uint32_t)(int8_t)unk_104005)
	{
	case 0:
		func_00245C();
		return;
	case 1:
		func_00247A();
		return;
	case 2:
		func_002492();
		return;
	}
}

void func_00245C(void)
{
	uint16_t d7 = 0;

	func_0062E8();
	unk_104136++;
	d7 = 7u;
	func_002666(d7);
	unk_104005++;
}

void func_00247A(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	if (unk_104136 == 0u)
	{
		func_0024BA(&ignored, &ignored_2, &ignored_3);
		func_0022E6();
		unk_104005++;
	}
}

void func_002492(void)
{
	uint8_t t1 = 0;

	t1 = unk_104004;
	unk_104004 = t1 - 1u;
	if (t1 == 1u)
	{
		unk_104002 &= 0xFF00u;
		unk_104005 = 0u;
		unk_104007 = 0u;
		unk_104009 = 0u;
		unk_10400B = 0u;
	}
}

void func_0024BA(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3)
{
	io_write8(TILES_603900, 0u);
	AT32(unk_1040C8, -3) = 0x60000u;
	unk_1040D8 = 0x60000u;
	unk_1040CC = 0u;
	unk_1040DC = 0u;
	unk_1040D0 = 0x60000u;
	unk_1040D4 = 0u;
	unk_1040E0 = 0x60000u;
	unk_1040F0 = 0x60000u;
	unk_1040E4 = 0u;
	unk_1040F4 = 0u;
	unk_1040E8 = 0x60000u;
	unk_1040EC = 0u;
	unk_104080 = 0x60000u;
	unk_104090 = 0x60000u;
	unk_104084 = 0u;
	unk_104094 = 0u;
	unk_104088 = 0x60000u;
	unk_10408C = 0u;
	unk_1040F8 = 0u;
	unk_1040FC = 0u;
	unk_104100 = 0u;
	unk_104104 = 0u;
	unk_104108 = 0u;
	unk_10410C = 0u;
	unk_104110 = 0u;
	unk_104112 = 0u;
	unk_104114 = 0u;
	unk_104116 = 0u;
	unk_104118 = 0u;
	unk_10411A = 0u;
	io_write8(TILES_603400, 6u);
	*p_d0 = 0u;
	io_write8(TILES_603402, 0u);
	io_write8(TILES_603018, 0u);
	io_write8(TILES_603401, 6u);
	*p_d2 = 0u;
	io_write8(TILES_603403, 0u);
	*p_d3 = 0u;
	io_write8(TILES_603019, 0u);
}

void func_0025C0(void)
{
}

void func_0025C2(void)
{
}

void func_0025C4(void)
{
}

void func_0025CA(void)
{
}

void func_0025D2(void)
{
}

void func_0025D4(void)
{
}

void func_0025D6(void)
{
}

void func_0025D8(void)
{
}

void func_0025DA(void)
{
}

void func_0025DC(uint32_t d0, uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a1, uint32_t a2)
{
	switch ((uint32_t)(int8_t)unk_104005)
	{
	case 0:
		func_004AF2();
		break;
	case 1:
		func_004BA0();
		break;
	case 2:
		func_004BCC();
		break;
	case 3:
		func_004E42();
		break;
	case 4:
		func_0050F8(d2, d3, d4, d6, a2);
		break;
	case 5:
		func_005838(d0, d1, d2, d3, d4, d6, a1, a2);
		break;
	case 6:
		func_005C3A();
		break;
	case 7:
		func_005CAE();
		break;
	case 8:
		func_00608C();
		break;
	}
	func_002618();
}

void func_002618(void)
{
	if ((unk_104070 & 0x80u) != 0u && unk_104001 != 3u)
	{
		unk_104001 = 3u;
		unk_104002 = 0u;
		unk_104004 = 0u;
		unk_104005 = 0u;
		unk_104006 = 0u;
		unk_104007 = 0u;
		unk_104008 = 0u;
		unk_104009 = 0u;
		unk_10400A = 0u;
		unk_10400B = 0u;
		unk_10400C = 0u;
		unk_10400D = 0u;
		unk_10400E = 0u;
		unk_10400F = 0u;
	}
}

void func_002660(void)
{
	switch ((uint8_t)unk_104002)
	{
	case 0:
		func_0179D2();
		return;
	case 1:
		func_017AC6();
		return;
	}
}

void func_002666(uint16_t d7)
{
	uint32_t a6 = 0;

	a6 = unk_104010;
	mem_write16(a6, d7);
	a6 += 2u;
	if (a6 > 0x1046FFu)
		a6 = 0x104540u;
	unk_104010 = a6;
}

void func_002684(uint32_t a5)
{
	uint16_t d7 = 0;

	for (;;)
	{
		d7 = mem_read16(a5);
		a5 += 2u;
		if (d7 == 0xFFFFu)
			break;
		func_002666(d7);
	}
}

void unreached_002690(void)
{
	unk_104000 = 0u;
	unk_1041B0 = 0u;
	return_from_exception();
}

void func_0026A2(void)
{
	uint8_t d0 = 0, d1 = 0;
	uint32_t a0 = 0, a1 = 0, a2 = 0, a3 = 0;

	a1 = unk_104034_ADDRESS;
	func_0026FE(a1);
	d0 = unk_1040A0 & ~1u;
	if (unk_104034 != 0u)
		d0 |= 1u;
	unk_1040A0 = d0;
	io_write8(IO_1C0301, d0);
	a1 = unk_104037_ADDRESS;
	func_0026FE(a1);
	d0 = unk_1040A0 & ~2u;
	if (unk_104037 != 0u)
		d0 |= 2u;
	unk_1040A0 = d0;
	io_write8(IO_1C0301, d0);
	func_002730();
	if ((unk_10404E & 1u) != 0u)
	{
		a0 = 0x104020u;
		a1 = unk_104034_ADDRESS;
		a2 = unk_104044_ADDRESS;
		a3 = unk_104200_ADDRESS;
		d1 = 0u;
		func_0028B8(d1, a0, a1, a2, a3);
	}
	if ((unk_10404E & 2u) != 0u)
	{
		a0 = 0x104025u;
		a1 = unk_104034_ADDRESS;
		a2 = unk_104046_ADDRESS;
		a3 = unk_104240_ADDRESS;
		d1 = 1u;
		func_0028B8(d1, a0, a1, a2, a3);
	}
	if ((unk_10404E & 4u) != 0u)
	{
		a0 = 0x10402Au;
		a1 = unk_104034_ADDRESS;
		a2 = unk_104048_ADDRESS;
		a3 = unk_104280_ADDRESS;
		d1 = 2u;
		func_0028B8(d1, a0, a1, a2, a3);
	}
	if ((unk_10404E & 8u) != 0u)
	{
		a0 = 0x10402Fu;
		a1 = unk_104034_ADDRESS;
		a2 = unk_10404A_ADDRESS;
		a3 = unk_1042C0_ADDRESS;
		d1 = 3u;
		func_0028B8(d1, a0, a1, a2, a3);
	}
	if ((unk_10404E & 0x10u) != 0u)
	{
		a2 = unk_104044_ADDRESS;
		a3 = unk_104200_ADDRESS;
		d1 = 0u;
		func_002932(d1, a2, a3);
	}
	if ((unk_10404E & 0x20u) != 0u)
	{
		a2 = unk_104046_ADDRESS;
		a3 = unk_104240_ADDRESS;
		d1 = 1u;
		func_002932(d1, a2, a3);
	}
	if ((unk_10404E & 0x40u) != 0u)
	{
		a2 = unk_104048_ADDRESS;
		a3 = unk_104280_ADDRESS;
		d1 = 2u;
		func_002932(d1, a2, a3);
	}
	if ((unk_10404E & 0x80u) != 0u)
	{
		a2 = unk_10404A_ADDRESS;
		a3 = unk_1042C0_ADDRESS;
		d1 = 3u;
		func_002932(d1, a2, a3);
	}
}

void func_0026FE(uint32_t a1)
{
	uint8_t d0 = 0;
	uint8_t t1 = 0;

	t1 = mem_read8(a1 + 2u);
	d0 = t1;
	if (t1 == 0u)
	{
		if (mem_read8(a1 + 1u) != 0u)
		{
			mem_write8(a1 + 1u, mem_read8(a1 + 1u) - 1u);
			mem_write8(a1, 1u);
			mem_write8(a1 + 2u, 0x3Cu);
		}
	}
	else
	{
		d0--;
		mem_write8(a1 + 2u, d0);
		if (d0 == 0x1Eu)
			mem_write8(a1, 0u);
	}
}

void func_002730(void)
{
	uint8_t d0 = 0, d7 = 0;

	unk_10404E = 0u;
	if (unk_104001 != 3u)
	{
		d0 = ~(unk_104041 | unk_104042) & unk_104040;
		unk_10404E = d0;
		if (d0 != 0u && unk_104001 != 3u)
		{
			if (unk_10418C != 0u)
			{
				d7 = 1u;
				func_00B1B2(d7);
			}
			else
			{
				d7 = 1u;
				func_00B1B2(d7);
			}
		}
	}
}

void func_0028B8(uint8_t d1, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
	uint32_t carry = 0;
	uint8_t d7 = 0;
	uint16_t d2 = 0, d3 = 0;
	uint8_t t1 = 0, t2 = 0;

	d2 = 1u;
	d3 = 2u;
	if (unk_104381 != 0u && (unk_10404F & shl32(1u, (int)(d1))) != 0u)
	{
		d2 = 3u;
		d3 = 4u;
	}
	unk_104035++;
	mem_write8(a0, mem_read8(a0) + 1u);
	if (mem_read8(a0) != mem_read8(a0 + d2))
		return;
	if ((unk_10404D & shl32(1u, (int)(d1))) == 0u)
	{
		unk_10404C |= shl32(1u, (int)(d1));
		d7 = mem_read8(a0 + d3);
		t1 = mem_read8(a2);
		carry = (uint8_t)(d7 + t1) < d7;
		d7 += t1;
		if (carry)
			d7 = 0xFFu;
		mem_write8(a2, d7);
	}
	else
	{
		d7 = (uint8_t)((uint32_t)unk_104390 * mem_read8(a0 + d3));
		t2 = mem_read8(a3);
		carry = (uint8_t)(d7 + t2) < (uint8_t)d7;
		d7 += t2;
		if (carry)
			d7 = 0xFFu;
		mem_write8(a3, d7);
	}
	mem_write8(a0, 0u);
	unk_10404F |= shl32(1u, (int)(d1));
}

void func_002932(uint8_t d1, uint32_t a2, uint32_t a3)
{
	uint32_t carry = 0;
	uint8_t d7 = 0;
	uint8_t t1 = 0;

	if ((unk_10404D & shl32(1u, (int)(d1))) == 0u)
	{
		unk_10404C |= shl32(1u, (int)(d1));
		d7 = mem_read8(a2);
		carry = (uint8_t)(d7 + 1u) < d7;
		d7++;
		if (carry)
			d7 = 0xFFu;
		mem_write8(a2, d7);
	}
	else
	{
		d7 = unk_104390;
		t1 = mem_read8(a3);
		carry = (uint8_t)(d7 + t1) < d7;
		d7 += t1;
		if (carry)
			d7 = 0xFFu;
		mem_write8(a3, d7);
	}
	unk_10404F |= shl32(1u, (int)(d1));
}

void func_00296A(void)
{
	unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
	unk_104005 = 0u;
	unk_104007 = 0u;
	unk_104009 = 0u;
}

void func_002984(void)
{
	switch ((uint32_t)(int8_t)unk_104005)
	{
	case 0:
		func_0029A6();
		return;
	case 1:
		func_002A72();
		return;
	case 2:
		func_002AA8();
		return;
	}
}

void func_0029A6(void)
{
	switch ((uint32_t)(int8_t)unk_104007)
	{
	case 0:
		func_0029C4();
		return;
	case 1:
		func_0029F4();
		return;
	}
}

void func_0029C4(void)
{
	uint8_t d7_2 = 0;
	uint16_t d7 = 0;

	if (unk_104136 != 0u)
		return;
	func_0062E8();
	unk_104136++;
	d7 = 7u;
	func_002666(d7);
	unk_104007++;
	d7_2 = 0u;
	func_00B1AA(d7_2, 0u);
}

void func_0029F4(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	if (unk_104136 != 0u)
		return;
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
	io_write8(PRIORITY_5C070B, 0x26u);
	unk_1040A0 &= 0xFu;
	io_write8(IO_1C0301, unk_1040A0);
	func_0024BA(&ignored, &ignored_2, &ignored_3);
	func_00233C();
	if ((unk_104044 | unk_104046 | unk_104048 | unk_10404A | unk_104380) == 0u)
	{
		unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
		unk_104005 = 0u;
		unk_104007 = 0u;
		return;
	}
	unk_104005++;
	unk_104007 = 0u;
}

void func_002A72(void)
{
	uint32_t a5 = 0, a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	unk_104005++;
	unk_104007 = 0u;
	a6 = palette_record_00dbbc_ADDRESS;
	func_00D04E(a6, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	a6 = colour_cycles_010da4_ADDRESS;
	func_00CDE0(a6);
	func_00630A();
	a5 = queued_words_002c88_ADDRESS;
	func_002684(a5);
}

void func_002AA8(void)
{
	switch ((uint32_t)(int8_t)unk_104007)
	{
	case 0:
		func_002AC6();
		return;
	case 1:
		func_002C9C();
		return;
	}
}

void func_002AC6(void)
{
	uint32_t a4 = 0, a5 = 0, a6 = 0;

	if ((unk_104044 | unk_104380) != 0u)
	{
		a6 = sprite_list_002b66_ADDRESS;
		a4 = 0x180000u;
		func_0034A6(a4, a6);
	}
	if ((unk_104046 | unk_104380) != 0u)
	{
		a6 = sprite_list_002b84_ADDRESS;
		a4 = SPRITE_RAM + 0x100u;
		func_0034A6(a4, a6);
	}
	if ((unk_104048 | unk_104380) != 0u)
	{
		a6 = sprite_list_002ba2_ADDRESS;
		a4 = SPRITE_RAM + 0x200u;
		func_0034A6(a4, a6);
	}
	if ((unk_10404A | unk_104380) != 0u)
	{
		a6 = sprite_list_002bc0_ADDRESS;
		a4 = SPRITE_RAM + 0x300u;
		func_0034A6(a4, a6);
	}
	if (unk_104160 == 0u)
	{
		a5 = queued_words_002c94_ADDRESS;
		func_002684(a5);
	}
	unk_104004 = 0xEu;
	unk_104006 = 0u;
	unk_104007++;
}

void func_002C9C(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, left_caller = 0;
	uint8_t t1 = 0;

	if (unk_10404C != 0u)
	{
		unk_104007--;
		return;
	}
	func_00CEA4(&ignored, &ignored_2);
	func_00465C(&ignored_3, &ignored, &ignored_2, &ignored_4, &ignored_5, &ignored_6, &left_caller);
	if (left_caller != 0u)
		return;
	if ((unk_104176 & 0x3Fu) == 0u)
	{
		t1 = unk_104004;
		unk_104004 = t1 - 1u;
		if (t1 == 1u)
		{
			func_006390();
			unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
			unk_104005 = 0u;
			unk_104007 = 0u;
		}
	}
}

void func_002CE6(void)
{
	uint8_t d7 = 0;

	d7 = unk_1040A0 & 0x8Fu;
	unk_1040A0 = d7;
	io_write8(IO_1C0301, d7);
	unk_104005 = 0u;
	unk_104007 = 0u;
	unk_104009 = 0u;
	unk_10400B = 0u;
	unk_104002 = (unk_104002 & 0xFF00u) | 0x1u;
}

void func_002D1E(void)
{
	if (unk_10404C != 0u)
	{
		func_002CE6();
		return;
	}
	unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
	unk_104005 = 0u;
	unk_104007 = 0u;
}

void func_002D3A(uint8_t d5, uint32_t a1, uint32_t a2)
{
	if (unk_10404C != 0u)
	{
		func_002CE6();
		return;
	}
	if (unk_104161 == 0u)
	{
		switch ((uint32_t)(int8_t)unk_104005)
		{
		case 0:
			func_002D98(d5, a1, a2);
			break;
		}
		return;
	}
	unk_104002 = (unk_104002 & 0xFF00u) | 0x5u;
	unk_104005 = 0u;
	unk_104007 = 0u;
	unk_104009 = 0u;
	unk_10400B = 0u;
	unk_10400D = 0u;
	unk_10400F = 0u;
}

void func_002D98(uint8_t d5, uint32_t a1, uint32_t a2)
{
	switch ((uint32_t)(int8_t)unk_104007)
	{
	case 0:
		break;
	}
	func_002DB2(d5, a1, a2);
}

void func_002DB2(uint8_t d5, uint32_t a1, uint32_t a2)
{
	func_05B46C(d5, a1, a2);
	if (unk_106157 == 0u)
	{
		unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
		unk_104005 = 0u;
		unk_104007 = 0u;
		unk_104009 = 0u;
		unk_10400B = 0u;
		unk_10400D = 0u;
		unk_10400F = 0u;
	}
}

void func_002DEC(void)
{
	if (unk_10404C != 0u)
	{
		func_002CE6();
		return;
	}
	switch ((uint32_t)(int8_t)unk_104005)
	{
	case 0:
		func_002E26();
		break;
	case 1:
		func_002E42();
		break;
	case 2:
		func_002E82();
		break;
	case 3:
		func_002EA2();
		break;
	case 4:
		func_002ECE();
		break;
	}
}

void func_002E26(void)
{
	uint16_t d7 = 0;

	unk_104005++;
	unk_104136++;
	d7 = 7u;
	func_002666(d7);
	func_0062E8();
}

void func_002E42(void)
{
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0, ignored_9 = 0;

	if (unk_104136 == 0u)
	{
		unk_1040A0 &= 0xFu;
		io_write8(IO_1C0301, unk_1040A0);
		func_0024BA(&ignored, &ignored_2, &ignored_3);
		a6 = palette_record_00dde0_ADDRESS;
		func_00D04E(a6, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &ignored_8, &ignored_9);
		func_00630A();
		unk_104005++;
		unk_104006 = 0u;
		unk_104007 = 0u;
	}
}

void func_002E82(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	func_00CEA4(&ignored, &ignored_2);
	if (unk_104160 != 0u)
	{
		unk_104004 = 1u;
		unk_104005++;
		return;
	}
	switch ((uint32_t)(int8_t)unk_104007)
	{
	case 0:
		func_002F1C();
		return;
	case 1:
		func_002F4C();
		return;
	case 2:
		func_002F74();
		return;
	case 3:
		func_003072();
		return;
	}
}

void func_002EA2(void)
{
	uint16_t d7 = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	func_00CEA4(&ignored, &ignored_2);
	t1 = unk_104004;
	unk_104004 = t1 - 1u;
	if (t1 != 1u)
		return;
	unk_104005++;
	unk_104136++;
	d7 = 7u;
	func_002666(d7);
	func_0062E8();
}

void func_002ECE(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	if (unk_104136 != 0u)
		return;
	unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
	unk_104005 = 0u;
	unk_104007 = 0u;
	unk_104009 = 0u;
	func_0024BA(&ignored, &ignored_2, &ignored_3);
}

void func_002F1C(void)
{
	uint32_t a6 = 0;

	a6 = sprite_list_002f2e_ADDRESS;
	func_0034A0(a6);
	unk_104007++;
}

void func_002F4C(void)
{
	io_write16(SPRITES_18000C, io_read16(SPRITES_18000C) - 2u);
	io_write16(SPRITES_18008C, io_read16(SPRITES_18008C) + 2u);
	if (io_read16(SPRITES_18000C) == 0x80u)
	{
		unk_104007++;
		unk_104006 = 0u;
	}
}

void func_002F74(void)
{
	uint16_t d2 = 0, d3 = 0, d4 = 0, d5 = 0, d6 = 0, d7 = 0;

	d7 = (uint16_t)((uint32_t)unk_104006 << 1);
	d4 = scale_steps_003012[d7 / 2u];
	d2 = (uint16_t)(((int16_t)d4 * 0x40u) >> 5);
	d5 = scale_steps_003042[d7 / 2u];
	d3 = (uint16_t)(((int16_t)d5 * 0x35u) >> 5);
	io_write16(SPRITES_18000C, 0x100u - d2);
	io_write16(SPRITES_180008, 0xC5u - d3);
	io_write16(SPRITES_18008C, 0x100u + d2);
	io_write16(SPRITES_180088, 0xC5u - d3);
	d6 = (uint16_t)((uint32_t)d4 << 1);
	io_write16(SPRITES_180014, TABLE16(scale_table, (uint32_t)(int16_t)d6));
	io_write16(SPRITES_180094, TABLE16(scale_table, (uint32_t)(int16_t)d6));
	d7 = (uint16_t)((uint32_t)d5 << 1);
	io_write16(SPRITES_180010, TABLE16(scale_table, (uint32_t)(int16_t)d7));
	io_write16(SPRITES_180090, TABLE16(scale_table, (uint32_t)(int16_t)d7));
	unk_104006++;
	if (unk_104006 >= 0x18u)
		unk_104007++;
}

void func_003072(void)
{
	uint32_t a5 = 0, a6 = 0;

	a6 = colour_cycles_01116a_ADDRESS;
	func_00CDE0(a6);
	a6 = sprite_list_0030a8_ADDRESS;
	func_0034A0(a6);
	a5 = queued_words_0030d4_ADDRESS;
	func_002684(a5);
	unk_104004 = 0xFFu;
	unk_104005++;
	unk_104006 = 0u;
	unk_104007 = 0u;
}

void func_0030DE(uint32_t d0, uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a1, uint32_t a2)
{
	if (unk_10404C != 0u)
	{
		func_002CE6();
		return;
	}
	switch ((uint32_t)(int8_t)unk_104005)
	{
	case 0:
		func_003122();
		return;
	case 8:
		func_003286();
		return;
	case 1:
		func_004BA0();
		return;
	case 2:
		func_004BCC();
		return;
	case 3:
		func_004E42();
		return;
	case 4:
		func_0050F8(d2, d3, d4, d6, a2);
		return;
	case 5:
		func_005838(d0, d1, d2, d3, d4, d6, a1, a2);
		return;
	case 6:
		func_005C3A();
		return;
	case 7:
		func_005CAE();
		return;
	}
}

void func_003122(void)
{
	uint16_t d7 = 0;
	uint32_t a6 = 0, ignored = 0, ignored_3 = 0;

	func_0062E8();
	func_0063BA();
	func_0063C6(&ignored, &ignored_3);
	func_0063DC(&ignored, &ignored_3);
	func_0063F2(&ignored, &ignored_3);
	func_006408(&ignored, &ignored_3);
	unk_107000 = 0x107004u;
	unk_107400 = 0x107404u;
	unk_107800 = 0x107804u;
	unk_107C00 = 0x107C04u;
	d7 = (uint16_t)((uint32_t)unk_104195 << 2);
	a6 = demos[d7 / 4u];
	unk_104300 = mem_read8(a6);
	unk_104171 = 1u;
	unk_104170 = mem_read8(a6 + 1u);
	unk_104172 = mem_read8(a6 + 1u);
	unk_104200 = mem_read8(a6 + 2u);
	unk_104240 = mem_read8(a6 + 3u);
	unk_104280 = mem_read8(a6 + 4u);
	unk_1042C0 = mem_read8(a6 + 5u);
	unk_1041A4 = mem_read8(a6 + 6u);
	unk_1041A5 = mem_read8(a6 + 7u);
	unk_1041A6 = mem_read8(a6 + 8u);
	unk_1041A7 = mem_read8(a6 + 9u);
	unk_104173 = 0u;
	d7 = (uint16_t)((uint32_t)d7 << 2);
	unk_10417C = demo_inputs[d7 / 4u];
	unk_104180 = rom_00326A[d7 / 4u];
	unk_104184 = rom_00326E[d7 / 4u];
	unk_104188 = rom_003272[d7 / 4u];
	unk_104178 = 1u;
	unk_104179 = 1u;
	unk_10417A = 1u;
	unk_10417B = 1u;
	unk_104176 = 0u;
	unk_104192 = 0u;
	unk_104005++;
	unk_104007 = 0u;
}

void func_003286(void)
{
	uint8_t d7 = 0;

	unk_104195++;
	if (unk_104195 >= 2u)
		unk_104195 = 0u;
	d7 = 0u;
	func_00B18C(d7, 0u);
	unk_104171 = 0u;
	unk_104170 = 0u;
	unk_104172 = 0u;
	unk_104173 = 0u;
	unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
	unk_104005 = 0u;
	unk_104007 = 0u;
	unk_104009 = 0u;
	unk_10400B = 0u;
}

void func_0032DE(void)
{
	if (unk_10404C != 0u)
	{
		func_002CE6();
		return;
	}
	switch ((uint32_t)(int8_t)unk_104005)
	{
	case 0:
		break;
	}
	func_003302();
}

void func_003302(void)
{
	unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
	unk_104005 = 0u;
	unk_104007 = 0u;
	unk_104009 = 0u;
}

void func_00331C(void)
{
	if (unk_10404C != 0u)
	{
		func_002CE6();
		return;
	}
	switch ((uint32_t)(int8_t)unk_104005)
	{
	case 0:
		func_00335E();
		break;
	case 1:
		func_00337C();
		break;
	case 2:
		func_003394();
		break;
	case 3:
		func_00339C();
		break;
	case 4:
		func_0033A4();
		break;
	case 5:
		func_0033B4();
		break;
	case 6:
		func_0033BA();
		break;
	}
}

void func_00335E(void)
{
	uint16_t d7 = 0;

	func_0062E8();
	unk_104136++;
	d7 = 7u;
	func_002666(d7);
	unk_104005++;
}

void func_00337C(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	if (unk_104136 == 0u)
	{
		unk_104005++;
		func_00233C();
		func_0024BA(&ignored, &ignored_2, &ignored_3);
	}
}

void func_003394(void)
{
	unk_104005++;
}

void func_00339C(void)
{
	unk_104005++;
}

void func_0033A4(void)
{
	if (unk_104136 == 0u)
		unk_104005++;
}

void func_0033B4(void)
{
	func_0025C0();
	switch ((uint32_t)(int8_t)unk_104009)
	{
	case 0:
		func_00ACF0();
		return;
	case 1:
		func_00ADC0();
		return;
	}
}

void func_0033BA(void)
{
	unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
	unk_104005 = 0u;
	unk_104007 = 0u;
	unk_104009 = 0u;
	unk_10400B = 0u;
}

void func_0033DA(uint32_t a1, uint32_t a2)
{
	if (unk_10404C != 0u)
	{
		func_002CE6();
		return;
	}
	switch ((uint32_t)(int8_t)unk_104005)
	{
	case 0:
		func_00340C();
		break;
	case 1:
		func_003456();
		break;
	case 2:
		func_003466(a1, a2);
		break;
	}
}

void func_00340C(void)
{
	uint16_t d7 = 0;

	if (unk_104160 != 0u)
	{
		func_003474();
		return;
	}
	unk_104136++;
	d7 = 7u;
	func_002666(d7);
	func_0062E8();
	func_00630A();
	unk_104005++;
	unk_104006 = 0u;
	unk_104007 = 0u;
	unk_104008 = 0u;
	unk_104009 = 0u;
	unk_10400A = 0u;
	unk_10400B = 0u;
	unk_10400C = 0u;
	unk_10400D = 0u;
	unk_10400E = 0u;
	unk_10400F = 0u;
}

void func_003456(void)
{
	if (unk_104136 == 0u)
		unk_104005++;
}

void func_003466(uint32_t a1, uint32_t a2)
{
	func_05D322(a1, a2);
	if (unk_106157 != 0u)
		return;
	func_003474();
}

void func_003474(void)
{
	unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
	unk_104004 = 0u;
	unk_104005 = 0u;
	unk_104006 = 0u;
	unk_104007 = 0u;
	unk_104008 = 0u;
	unk_104009 = 0u;
	unk_10400A = 0u;
	unk_10400B = 0u;
	unk_10400C = 0u;
	unk_10400D = 0u;
	unk_10400E = 0u;
	unk_10400F = 0u;
}

void func_0034A0(uint32_t a6)
{
	uint32_t a4 = 0;

	a4 = 0x180000u;
	func_0034A6(a4, a6);
}

void func_0034A6(uint32_t a4, uint32_t a6)
{
	uint16_t count = 0;
	uint16_t t1 = 0;

	count = (uint16_t)(mem_read16(a6) - 1u);
	a6 += 2u;
	do
	{
		io_write8(a4, mem_read8(a6));
		a6 += 2u;
		io_write16(a4 + 4u, mem_read16(a6));
		a6 += 2u;
		io_write16(a4 + 0x18u, mem_read16(a6));
		a6 += 2u;
		io_write16(a4 + 8u, mem_read16(a6));
		a6 += 2u;
		io_write16(a4 + 0xCu, mem_read16(a6));
		a6 += 2u;
		io_write16(a4 + 0x10u, mem_read16(a6));
		a6 += 2u;
		io_write16(a4 + 0x14u, mem_read16(a6));
		a4 += 0x80u;
		t1 = count - 1u;
		count = t1;
		a6 += 2u;
	} while (t1 != 0xFFFFu);
}

void func_003EC2(uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4)
{
	uint32_t zero = 0;
	uint32_t d1 = 0, d2 = 0, d3 = 0, d4 = 0;

	func_003ED0(&d1, &zero);
	func_003EEA(&d2, &zero);
	func_003F04(&d3, &zero);
	func_003F1E(&d4, &zero);
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
	*p_d2 = (*p_d2 & 0xFFFFFF00u) | (d2 & 0xFFu);
	*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
	*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
}

void func_003ED0(uint32_t *p_d1, uint32_t *p_zero)
{
	uint32_t zero = *p_zero;
	uint8_t d1 = 0;
	uint8_t t1 = 0;

	t1 = (unk_104058 ^ unk_10405C) & unk_104058 & 0x30u;
	zero = t1 == 0u;
	d1 = t1;
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | d1;
	*p_zero = zero;
}

void func_003EEA(uint32_t *p_d2, uint32_t *p_zero)
{
	uint32_t zero = *p_zero;
	uint8_t d2 = 0;
	uint8_t t1 = 0;

	t1 = (unk_104059 ^ unk_10405D) & unk_104059 & 0x30u;
	zero = t1 == 0u;
	d2 = t1;
	*p_d2 = (*p_d2 & 0xFFFFFF00u) | d2;
	*p_zero = zero;
}

void func_003F04(uint32_t *p_d3, uint32_t *p_zero)
{
	uint32_t zero = *p_zero;
	uint8_t d3 = 0;
	uint8_t t1 = 0;

	t1 = (unk_10405A ^ unk_10405E) & unk_10405A & 0x30u;
	zero = t1 == 0u;
	d3 = t1;
	*p_d3 = (*p_d3 & 0xFFFFFF00u) | d3;
	*p_zero = zero;
}

void func_003F1E(uint32_t *p_d4, uint32_t *p_zero)
{
	uint32_t zero = *p_zero;
	uint8_t d4 = 0;
	uint8_t t1 = 0;

	t1 = (unk_10405B ^ unk_10405F) & unk_10405B & 0x30u;
	zero = t1 == 0u;
	d4 = t1;
	*p_d4 = (*p_d4 & 0xFFFFFF00u) | d4;
	*p_zero = zero;
}

void unreached_003f38(void)
{
	func_003F3E();
}

void func_003F3E(void)
{
}

void unreached_003f72(void)
{
}
