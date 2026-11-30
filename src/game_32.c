/**
 *    Name:        game_32.c
 *    Description: the game's functions, part 32 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    30-11-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

void func_05AE0A(uint16_t d7)
{
	d7 |= 0x1500u;
	func_002666(d7);
	unk_1060AC = 1u;
}

void unreached_05ae1e(void)
{
	uint16_t d7 = 0;

	d7 = 0x1513u;
	func_002666(d7);
	unk_1060AC = 1u;
	unk_1061AB = 1u;
}

void func_05AE3A(uint16_t d7)
{
	d7 |= 0x1600u;
	func_002666(d7);
	unk_1060AC = 1u;
}

uint32_t func_05AE4E(uint16_t count)
{
	uint8_t d0 = 0, d2 = 0;
	uint32_t a3 = 0, a4 = 0;
	uint16_t t1 = 0;

	io_write8(TILES_603900, 0u);
	unk_106118 &= ~4u;
	unk_106119 &= ~4u;
	d0 = 0u;
	d2 = 0u;
	unk_106132 = 0u;
	unk_10613E = 0u;
	unk_106136 = 0u;
	unk_106142 = 0u;
	unk_10613A = 0u;
	unk_106146 = 0u;
	unk_10612A = 0u;
	unk_10612C = 0u;
	unk_10612A = 0u;
	unk_10612C = 0u;
	count = (uint16_t)((count & ~0xFFu) | 0x1Fu);
	a3 = TILES_603400;
	a4 = TILES_603401;
	do
	{
		io_write8(a3, d0);
		io_write8(a3 + 2u, d0);
		io_write8(a4, d2);
		io_write8(a4 + 2u, d2);
		a4 += 0x20u;
		t1 = count - 1u;
		count = t1;
		a3 += 0x20u;
	} while (t1 != 0xFFFFu);
	return a3;
}

void func_05AEC2(uint32_t *p_d2, uint32_t *p_count, uint32_t *p_a6)
{
	uint16_t count = 0;
	uint32_t a6 = 0, d1 = 0, d2 = 0;
	uint16_t t1 = 0;

	a6 = TILE_RAM;
	d1 = 0u;
	d2 = 0x90909090u;
	count = 0x1Fu;
	do
	{
		io_write8(a6, d1 >> 24);
		io_write8(a6 + 2u, d1 >> 16);
		io_write8(a6 + 4u, d1 >> 8);
		io_write8(a6 + 6u, d1);
		io_write8(a6 + 1u, d2 >> 24);
		io_write8(a6 + 3u, d2 >> 16);
		io_write8(a6 + 5u, d2 >> 8);
		io_write8(a6 + 7u, d2);
		io_write8(a6 + 8u, d1 >> 24);
		io_write8(a6 + 0xAu, d1 >> 16);
		io_write8(a6 + 0xCu, d1 >> 8);
		io_write8(a6 + 0xEu, d1);
		io_write8(a6 + 9u, d2 >> 24);
		io_write8(a6 + 0xBu, d2 >> 16);
		io_write8(a6 + 0xDu, d2 >> 8);
		io_write8(a6 + 0xFu, d2);
		io_write8(a6 + 0x10u, d1 >> 24);
		io_write8(a6 + 0x12u, d1 >> 16);
		io_write8(a6 + 0x14u, d1 >> 8);
		io_write8(a6 + 0x16u, d1);
		io_write8(a6 + 0x11u, d2 >> 24);
		io_write8(a6 + 0x13u, d2 >> 16);
		io_write8(a6 + 0x15u, d2 >> 8);
		io_write8(a6 + 0x17u, d2);
		io_write8(a6 + 0x18u, d1 >> 8);
		io_write8(a6 + 0x1Au, d1);
		io_write8(a6 + 0x19u, d2 >> 8);
		io_write8(a6 + 0x1Bu, d2);
		io_write8(a6 + 0x64u, d1 >> 24);
		io_write8(a6 + 0x66u, d1 >> 16);
		io_write8(a6 + 0x68u, d1 >> 8);
		io_write8(a6 + 0x6Au, d1);
		io_write8(a6 + 0x65u, d2 >> 24);
		io_write8(a6 + 0x67u, d2 >> 16);
		io_write8(a6 + 0x69u, d2 >> 8);
		io_write8(a6 + 0x6Bu, d2);
		io_write8(a6 + 0x6Cu, d1 >> 24);
		io_write8(a6 + 0x6Eu, d1 >> 16);
		io_write8(a6 + 0x70u, d1 >> 8);
		io_write8(a6 + 0x72u, d1);
		io_write8(a6 + 0x6Du, d2 >> 24);
		io_write8(a6 + 0x6Fu, d2 >> 16);
		io_write8(a6 + 0x71u, d2 >> 8);
		io_write8(a6 + 0x73u, d2);
		io_write8(a6 + 0x74u, d1 >> 24);
		io_write8(a6 + 0x76u, d1 >> 16);
		io_write8(a6 + 0x78u, d1 >> 8);
		io_write8(a6 + 0x7Au, d1);
		io_write8(a6 + 0x75u, d2 >> 24);
		io_write8(a6 + 0x77u, d2 >> 16);
		io_write8(a6 + 0x79u, d2 >> 8);
		io_write8(a6 + 0x7Bu, d2);
		io_write8(a6 + 0x7Cu, d1 >> 8);
		io_write8(a6 + 0x7Eu, d1);
		io_write8(a6 + 0x7Du, d2 >> 8);
		io_write8(a6 + 0x7Fu, d2);
		a6 += 0x80u;
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	*p_d2 = d2;
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_a6 = a6;
}

void func_05AF22(uint32_t *p_count, uint32_t *p_a4, uint32_t *p_a6)
{
	uint16_t count_2 = 0;
	uint32_t a4 = 0, a6 = 0, count = 0;
	uint16_t t1 = 0, t2 = 0;

	a4 = data_05d4fe;
	count_2 = 0x1Bu;
	a6 = 0x5D502u;
	do
	{
		count = 0x23u;
		do
		{
			mem_write8(a4, DATA8(a6));
			a6++;
			a4++;
			mem_write8(a4, DATA8(a6));
			t1 = count - 1u;
			count = t1;
			a6++;
			a4++;
		} while (t1 != 0xFFFFu);
		t2 = count_2 - 1u;
		count_2 = t2;
		a4 += 0x38u;
	} while (t2 != 0xFFFFu);
	unk_104136 = 0u;
	*p_count = count;
	*p_a4 = a4;
	*p_a6 = a6;
}

void func_05AF46(uint32_t *p_d0, uint32_t *p_count, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_2, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t carry = 0;
	uint32_t a1 = 0, d3 = 0, d6 = 0, ignored = 0, ignored_2 = 0;

	if (1u)
		func_001E90();
	unk_1040A1 &= ~4u;
	io_write8(TILES_603A00, unk_1040A1);
	func_01977A();
	a1 = unk_106400_ADDRESS;
	func_019902(p_count, &d6, &a1, p_a2, p_a3);
	func_0198AA((uint8_t)a1, (uint8_t)*p_a2, (uint16_t)*p_a3, &ignored, &d6, &ignored_2);
	func_01989E();
	*p_a4 = 0x5AF9Cu;
	a1 = unk_106400_ADDRESS;
	func_01996A(&d3, p_count_2, &d6, &a1);
	func_01989E();
	*p_a6 = 0x5AFAEu;
	func_0197DE(p_d0, p_d4, p_a5, &carry);
	if (1u)
		func_001E9A();
	unk_1040A1 |= 4u;
	io_write8(TILES_603A00, unk_1040A1);
	unk_104136 = 0u;
	*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_a1 = a1;
}

void func_05AFCA(uint16_t d7, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_left_caller)
{
	uint16_t d7_2 = 0;
	uint32_t a0 = 0;

	if (1u)
		func_001E90();
	unk_1040A1 &= ~4u;
	io_write8(TILES_603A00, unk_1040A1);
	unk_105A0A = d7;
	unk_1058FC = 0u;
	d7_2 = io_read16(PROTECTION_1C0800);
	a0 = func_05AFFE_ADDRESS;
	func_019578(d7_2, a0, p_d0, p_d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a3, p_a4, p_a5, p_a6, p_left_caller);
}

void func_05AFFE(uint8_t d7, uint32_t carry)
{
	if (carry)
		d7++;
	unk_106200 = d7;
	if (1u)
		func_001E9A();
	unk_1040A1 |= 4u;
	io_write8(TILES_603A00, unk_1040A1);
	unk_104136 = 0u;
}

void func_05B024(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_left_caller)
{
	if (1u)
		func_001EA4(p_d0, p_d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a3, p_a4, p_a5, p_left_caller);
	func_05B026(p_d0, p_d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a3, p_a4, p_a5, p_a6, p_left_caller);
}

void func_05B026(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_left_caller)
{
	if (1u)
		func_001EBC(p_d0, p_d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a3, p_a4, p_a5, p_left_caller);
	func_05B028(p_d0, p_d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a3, p_a4, p_a5, p_a6);
}

void func_05B028(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t a1 = *p_a1;

	*p_a6 = TABLE32(code_table_05b03e, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_10400B << 2));
	switch (*p_a6)
	{
	case func_05B05E_ADDRESS:
		func_05B05E(&a1, p_a6);
		break;
	case func_05B0AA_ADDRESS:
		func_05B0AA(p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a3, p_a4, p_a5, p_a6);
		break;
	case func_05B0D2_ADDRESS:
		func_05B0D2();
		break;
	case func_05B0DA_ADDRESS:
		a1 = func_05B0DA();
		break;
	case func_05B0F0_ADDRESS:
		a1 = func_05B0F0();
		break;
	case func_05B146_ADDRESS:
		a1 = func_05B146();
		break;
	case func_05B15C_ADDRESS:
		a1 = func_05B15C();
		break;
	case func_05B192_ADDRESS:
		a1 = func_05B192();
		break;
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_a1 = a1;
}

void func_05B05E(uint32_t *p_a1, uint32_t *p_a6)
{
	uint8_t d7 = 0;
	uint32_t a1 = 0;

	unk_106157 = 1u;
	a1 = SPRITE_RAM + 0x1C80u;
	func_05B096(a1);
	a1 = SPRITE_RAM + 0x1F80u;
	func_05B096(a1);
	a1 = SPRITE_RAM + 0x2280u;
	func_05B096(a1);
	a1 = SPRITE_RAM + 0x2580u;
	func_05B096(a1);
	unk_10400B++;
	d7 = 0x8Du;
	*p_a6 = func_00B18C(d7, *p_a6);
	*p_a1 = a1;
}

void func_05B096(uint32_t a1)
{
	if (io_read8(a1 + 2u) != 0u)
	{
		io_write8(a1 + 0x31u, 5u);
		io_write8(a1 + 0x35u, 0x1Au);
	}
}

void func_05B0AA(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint32_t ignored = 0;

	*p_a4 = unk_10615C;
	*p_d0 = *p_a4;
	if (*p_a4 == 0u)
	{
		unk_106157 = 0u;
		return;
	}
	*p_a6 = child_script_05b0ca_ADDRESS;
	func_013D4E(*p_a4, p_d0, &d2, &d3, p_d4, p_d5, p_d6, &ignored, p_a2, p_a3, p_a5, p_a6, &extend);
	unk_10400B++;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_05B0D2(void)
{
	unk_10400B++;
}

uint32_t func_05B0DA(void)
{
	uint32_t a1 = 0;

	a1 = unk_106158;
	if (mem_read8(a1 + 0x31u) == 3u)
		unk_10400B++;
	return a1;
}

uint32_t func_05B0F0(void)
{
	uint32_t zero = 0;
	uint32_t a1 = 0;

	func_05B110(&a1, &zero);
	if (zero)
	{
		unk_106157 = 0u;
		return a1;
	}
	if ((io_read8(a1 + 0x36u) & 8u) != 0u)
		io_write8(a1 + 0x35u, 0x28u);
	io_write8(a1 + 0x35u, io_read8(a1 + 0x35u) + 1u);
	unk_10400B++;
	return a1;
}

void func_05B110(uint32_t *p_a1, uint32_t *p_zero)
{
	uint32_t zero = *p_zero;
	uint32_t a1 = 0;

	a1 = SPRITE_RAM + 0x1F80u;
	zero = func_05B13A(a1);
	if (zero)
	{
		a1 = SPRITE_RAM + 0x1C80u;
		zero = func_05B13A(a1);
		if (zero)
		{
			a1 = SPRITE_RAM + 0x2280u;
			zero = func_05B13A(a1);
			if (zero)
			{
				a1 = SPRITE_RAM + 0x2580u;
				zero = func_05B13A(a1);
			}
		}
	}
	*p_a1 = a1;
	*p_zero = zero;
}

uint32_t func_05B13A(uint32_t a1)
{
	uint32_t zero = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a1 + 2u);
	zero = t1 == 0u;
	if (t1 != 0u)
		zero = io_read8(a1 + 0xC1u) == 0u;
	return zero;
}

uint32_t func_05B146(void)
{
	uint32_t a1 = 0;

	a1 = unk_106158;
	if (mem_read8(a1 + 0x31u) == 7u)
		unk_10400B++;
	return a1;
}

uint32_t func_05B15C(void)
{
	uint32_t a1 = 0;

	a1 = SPRITE_RAM + 0x1C80u;
	func_05B184(a1);
	a1 = SPRITE_RAM + 0x1F80u;
	func_05B184(a1);
	a1 = SPRITE_RAM + 0x2280u;
	func_05B184(a1);
	a1 = SPRITE_RAM + 0x2580u;
	func_05B184(a1);
	unk_10400B++;
	return a1;
}

void func_05B184(uint32_t a1)
{
	if (io_read8(a1 + 2u) != 0u)
		io_write8(a1 + 0x35u, 0x23u);
}

uint32_t func_05B192(void)
{
	uint32_t carry = 0;
	uint32_t a1 = 0;

	a1 = SPRITE_RAM + 0x1C80u;
	carry = func_05B1C2(a1);
	if (carry == 0u)
	{
		a1 = SPRITE_RAM + 0x1F80u;
		carry = func_05B1C2(a1);
		if (carry == 0u)
		{
			a1 = SPRITE_RAM + 0x2280u;
			carry = func_05B1C2(a1);
			if (carry == 0u)
			{
				a1 = SPRITE_RAM + 0x2580u;
				carry = func_05B1C2(a1);
				if (carry == 0u)
					unk_106157 = 0u;
			}
		}
	}
	return a1;
}

uint32_t func_05B1C2(uint32_t a1)
{
	uint32_t carry = 0;

	carry = 0u;
	if (io_read8(a1 + 2u) != 0u)
		carry = io_read8(a1 + 0x35u) < 0x28u;
	return carry;
}

void func_05B1D0(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint8_t d7 = 0;

	if (unk_106157 != 2u)
	{
		switch ((uint32_t)(int8_t)unk_10400B)
		{
		case 0:
			func_05B22A(p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a5);
			break;
		case 1:
			func_05B2B6(p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
			break;
		case 2:
			func_05B366();
			break;
		case 3:
			func_05B380();
			break;
		case 4:
			func_05B3A4();
			break;
		}
	}
	else
	{
		func_003EC2(&d1, &d2, &d3, p_d4);
		if ((uint8_t)d1 != 0u || (uint8_t)d2 != 0u || (uint8_t)d3 != 0u || (uint8_t)*p_d4 != 0u)
		{
			if (unk_10400B < 4u)
			{
				d7 = 0xFEu;
				func_00B18C(d7, 0u);
				unk_10400A = 0x70u;
				unk_10400B = 4u;
			}
		}
		else
		{
			switch ((uint32_t)(int8_t)unk_10400B)
			{
			case 0:
				func_05B22A(p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a5);
				break;
			case 1:
				func_05B2B6(p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
				break;
			case 2:
				func_05B366();
				break;
			case 3:
				func_05B380();
				break;
			case 4:
				func_05B3A4();
				break;
			}
		}
	}
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_05B22A(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint8_t d7 = 0;
	uint32_t a1 = 0, a4 = 0, a6 = 0, ignored = 0, ignored_2 = 0;

	unk_106157 = 1u;
	a1 = SPRITE_RAM + 0x1C80u;
	func_05B2A2(a1);
	a1 = SPRITE_RAM + 0x1F80u;
	func_05B2A2(a1);
	a1 = SPRITE_RAM + 0x2280u;
	func_05B2A2(a1);
	a1 = SPRITE_RAM + 0x2580u;
	func_05B2A2(a1);
	unk_10400A = 1u;
	unk_106185 = 0u;
	unk_10400B++;
	a4 = unk_10615C;
	*p_d0 = a4;
	if (a4 == 0u)
		unk_106157 = 0u;
	else
	{
		a6 = 0x5B356u;
		func_013D4E(a4, p_d0, &d2, &d3, p_d4, p_d5, p_d6, &ignored, p_a2, &ignored_2, p_a5, &a6, &extend);
		unk_10400C = 0x14u;
		d7 = 0x8Bu;
		func_00B18C(d7, a6);
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_a1 = a1;
}

void func_05B2A2(uint32_t a1)
{
	if (io_read8(a1 + 2u) != 0u)
	{
		io_write8(a1 + 0x31u, 5u);
		io_write8(a1 + 0x35u, 0x5Bu);
	}
}

void func_05B2B6(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint32_t a4 = 0, a6 = 0, ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	func_05B30E(p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		a4 = unk_10615C;
		*p_d0 = a4;
		if (a4 == 0u)
			unk_106157 = 0u;
		else
		{
			a6 = child_script_05b34e_ADDRESS;
			func_013D4E(a4, p_d0, &d2, &d3, p_d4, p_d5, p_d6, &ignored, p_a2, &ignored_2, p_a5, &a6, &extend);
			unk_10400A = 0x20u;
			unk_106185++;
			if (unk_106185 == 3u)
			{
				unk_106185 = 0u;
				unk_10400A = 0x14u;
				unk_10400C = 0x14u;
				unk_10400B++;
			}
		}
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_05B30E(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint32_t a4 = 0, a6 = 0, ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	if (unk_10400C == 0u)
		return;
	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 != 1u)
		return;
	a4 = unk_10615C;
	a6 = 0x5B35Eu;
	func_013D4E(a4, p_d0, &d2, &d3, p_d4, p_d5, p_d6, &ignored, p_a2, &ignored_2, p_a5, &a6, &extend);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void unreached_05b332(void)
{
	uint8_t d7 = 0;
	uint8_t t1 = 0;

	if (unk_10400C != 0u)
	{
		t1 = unk_10400C;
		unk_10400C = t1 - 1u;
		if (t1 == 1u)
		{
			d7 = 0x8Bu;
			func_00B18C(d7, 0u);
		}
	}
}

void func_05B366(void)
{
	uint8_t d7 = 0;
	uint8_t t1 = 0;

	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		d7 = 0x68u;
		func_00B18C(d7, 0u);
		unk_10400B++;
	}
}

void func_05B380(void)
{
	uint8_t d7 = 0;

	if (unk_106185 != 0u)
	{
		d7 = 0xFEu;
		func_00B18C(d7, 0u);
		unk_10400A = 0x70u;
		unk_10400B = 4u;
	}
}

void func_05B3A4(void)
{
	uint8_t t1 = 0;

	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
		unk_106157 = 0u;
}

uint32_t func_05B3B4(void)
{
	switch ((uint32_t)(int8_t)unk_10400B)
	{
	case 0:
		return func_05B3D2();
	case 1:
		return func_05B422();
	}
	unreachable();
}

uint32_t func_05B3D2(void)
{
	uint8_t d7 = 0;
	uint32_t a1 = 0;

	a1 = SPRITE_RAM + 0x1C80u;
	func_05B402(a1);
	a1 = SPRITE_RAM + 0x1F80u;
	func_05B402(a1);
	a1 = SPRITE_RAM + 0x2280u;
	func_05B402(a1);
	a1 = SPRITE_RAM + 0x2580u;
	func_05B402(a1);
	unk_10400B++;
	d7 = 0x95u;
	func_00B18C(d7, 0u);
	return a1;
}

void func_05B402(uint32_t a1)
{
	uint8_t d0 = 0;

	if (io_read8(a1 + 2u) == 0u)
		return;
	d0 = 0x3Cu;
	if (io_read8(a1 + 0xC1u) == 0u)
		d0 = 0x3Fu;
	io_write8(a1 + 0x31u, 5u);
	io_write8(a1 + 0x35u, d0);
}

uint32_t func_05B422(void)
{
	uint32_t carry = 0;
	uint32_t a1 = 0;

	a1 = SPRITE_RAM + 0x1C80u;
	carry = func_05B452(a1);
	if (carry == 0u)
	{
		a1 = SPRITE_RAM + 0x1F80u;
		carry = func_05B452(a1);
		if (carry == 0u)
		{
			a1 = SPRITE_RAM + 0x2280u;
			carry = func_05B452(a1);
			if (carry == 0u)
			{
				a1 = SPRITE_RAM + 0x2580u;
				carry = func_05B452(a1);
				if (carry == 0u)
					unk_106157 = 0u;
			}
		}
	}
	return a1;
}

uint32_t func_05B452(uint32_t a1)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint8_t t1 = 0;

	carry = 0u;
	if (io_read8(a1 + 2u) == 0u)
		return carry;
	t1 = io_read8(a1 + 0x35u);
	carry = t1 < 0x28u;
	if (t1 != 0x28u)
	{
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		return carry;
	}
	carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	return carry;
}

void func_05B46C(uint8_t d5, uint32_t a1, uint32_t a2)
{
	switch ((uint32_t)(int8_t)unk_10400B)
	{
	case 0:
		func_05B656();
		break;
	case 1:
	case 12:
	case 19:
	case 25:
	case 31:
	case 37:
	case 43:
	case 49:
	case 55:
	case 64:
	case 70:
	case 78:
	case 88:
	case 96:
	case 104:
		func_05B81E();
		break;
	case 2:
	case 13:
	case 20:
	case 26:
	case 32:
	case 38:
	case 44:
	case 50:
	case 56:
	case 65:
	case 71:
	case 79:
	case 89:
	case 97:
	case 105:
		func_05B68E();
		break;
	case 3:
	case 14:
	case 21:
	case 27:
	case 33:
	case 39:
	case 45:
	case 51:
	case 57:
	case 66:
	case 72:
	case 80:
	case 90:
	case 98:
	case 106:
		func_05B832();
		break;
	case 4:
	case 15:
	case 22:
	case 28:
	case 34:
	case 40:
	case 46:
	case 52:
	case 58:
	case 67:
	case 73:
	case 81:
	case 91:
	case 99:
	case 107:
		func_05B868();
		break;
	case 5:
		func_05B6DA();
		break;
	case 6:
		func_05B6F6();
		break;
	case 7:
		func_05B70E();
		break;
	case 8:
		func_05B758();
		break;
	case 9:
		func_05B7BC(a1, a2);
		break;
	case 10:
		func_05B7D8(a1, a2);
		break;
	case 11:
	case 18:
	case 24:
	case 30:
	case 63:
	case 77:
	case 87:
	case 95:
		func_05B800();
		break;
	case 16:
		func_05B880();
		break;
	case 17:
		func_05B8AC();
		break;
	case 23:
		func_05B8D0();
		break;
	case 29:
		func_05B8E8();
		break;
	case 35:
	case 74:
	case 82:
	case 92:
		func_05B90A();
		break;
	case 36:
		func_05B91A(a1, a2);
		break;
	case 41:
	case 68:
		func_05B944();
		break;
	case 42:
	case 69:
		func_05B922(a1, a2);
		break;
	case 47:
		func_05B962();
		break;
	case 48:
		func_05B98E();
		break;
	case 53:
		func_05B9A6();
		break;
	case 54:
		func_05B7FA();
		break;
	case 59:
		func_05BA02();
		break;
	case 60:
		func_05BA1A(a1, a2);
		break;
	case 61:
		func_05BA36(a1, a2);
		break;
	case 62:
		func_05BAC0(d5);
		break;
	case 75:
		func_05BA5C(a1, a2);
		break;
	case 76:
		func_05BAEA(d5);
		break;
	case 83:
		func_05BA8E(a1, a2);
		break;
	case 84:
		func_05BB14(d5);
		break;
	case 85:
		func_05BB3E(d5);
		break;
	case 86:
		func_05BB74();
		break;
	case 93:
		func_05BB8C(a1, a2);
		break;
	case 94:
		func_05BBB2(d5);
		break;
	case 100:
		func_05BBDC();
		break;
	case 101:
		func_05BC10();
		break;
	case 102:
		func_05BCB4();
		break;
	case 103:
		func_05BD24();
		break;
	case 108:
		func_05BD42();
		break;
	case 109:
		func_05BD8A();
		break;
	case 110:
		func_05BDCC();
		break;
	case 111:
		func_05BE0E();
		break;
	case 112:
		func_05BE50();
		break;
	case 113:
		func_05BE90();
		break;
	}
	func_05C078();
	func_05BF3C();
}

void func_05B656(void)
{
	uint8_t d7 = 0;
	uint16_t d7_2 = 0;

	d7 = 0x5Cu;
	func_00B18C(d7, 0u);
	unk_10615C = object_frames_07086e_ADDRESS;
	unk_106157 = 1u;
	d7_2 = 0u;
	func_05AE3A(d7_2);
	unk_10400B++;
}

void func_05B68E(void)
{
	if (unk_104136 == 0u)
	{
		unk_105800 = 0u;
		unk_10400B++;
	}
}

void unreached_05b6a4(void)
{
	uint32_t carry = 0;
	uint16_t d7_2 = 0;
	uint32_t d7 = 0;

	d7 = unk_106157;
	func_05BED0(&d7, &carry);
	if (carry == 0u)
	{
		d7 = (d7 & ~0xFFu) | unk_106157;
		unk_105A0A = d7;
		unk_1058FC = 0x6007u;
		d7_2 = io_read16(PROTECTION_1C0800);
		func_05AE0A(d7_2);
		unk_10400B++;
	}
}

void func_05B6DA(void)
{
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;

	if (unk_1060AC == 0u)
	{
		a6 = fade_06d83a_ADDRESS;
		func_00CCA0(a6, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7);
		unk_10400B++;
	}
}

void func_05B6F6(void)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	func_00CD40(&ignored, &ignored_2, &ignored_3, &carry);
	if (carry)
	{
		unk_10400A = 0x38u;
		unk_10400B++;
	}
}

void func_05B70E(void)
{
	uint8_t d7 = 0;
	uint8_t t1 = 0;

	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		d7 = 0x93u;
		func_00B1AA(d7, 0u);
		unk_1040F8 = 0xFFFCCC00u;
		unk_104100 = 0xFFFCCC00u;
		AT32(unk_106032, -2) = scroll_list_07039e_ADDRESS;
		unk_106036 = scroll_list_0703ea_ADDRESS;
		unk_10400A = 0x5Au;
		unk_10400B++;
	}
}

void func_05B758(void)
{
	uint8_t t1 = 0;

	func_05C0F4();
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		unk_1040F8 = 0u;
		unk_104100 = 0u;
		unk_106012 &= 0xFFFF0000u;
		unk_10601A &= 0xFFFF0000u;
		unk_10400A = 0x1Eu;
		unk_10400B++;
	}
}

void unreached_05b78e(void)
{
	uint32_t a1 = 0;

	a1 = SPRITE_RAM + 0x80u;
	if (io_read16(SPRITES_180084) != 0u)
		io_write16(a1 + 0x78u, 0xFF00u);
}

void unreached_05b7a2(void)
{
	uint32_t a1 = 0;

	a1 = 0x180000u;
	func_05B7B0(a1);
	a1 = SPRITE_RAM + 0x80u;
	func_05B7B0(a1);
}

void func_05B7B0(uint32_t a1)
{
	if (io_read8(a1 + 0x17u) == 0u)
		io_write16(a1 + 0x78u, 0u);
}

void func_05B7BC(uint32_t a1, uint32_t a2)
{
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint8_t t1 = 0;

	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		a6 = picture_script_06fc9c_ADDRESS;
		func_00C75C(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &a1, &a2, &ignored_6, &ignored_7, &a6);
		unk_10400B++;
	}
}

void func_05B7D8(uint32_t a1, uint32_t a2)
{
	func_00C7BC(a1, a2);
	if ((uint8_t)unk_105900 == 0u)
	{
		unk_10400A = 0x1Cu;
		unk_10400B++;
	}
}

void func_05B7FA(void)
{
	func_05C370();
	func_05B800();
}

void func_05B800(void)
{
	uint16_t d7 = 0;
	uint8_t t1 = 0;

	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		unk_106157++;
		d7 = 0u;
		func_05AE3A(d7);
		unk_10400B++;
	}
}

void func_05B81E(void)
{
	uint16_t d7 = 0;

	if (unk_1060AC != 0u || unk_104136 != 0u)
		return;
	unk_104136++;
	d7 = 6u;
	func_002666(d7);
	unk_10400B++;
}

void func_05B832(void)
{
	uint32_t carry = 0;
	uint16_t d7_2 = 0;
	uint32_t d7 = 0;

	d7 = unk_106157;
	func_05BED0(&d7, &carry);
	if (carry == 0u)
	{
		d7 = (d7 & ~0xFFu) | unk_106157;
		unk_105A0A = d7;
		unk_1058FC = 0x6007u;
		d7_2 = io_read16(PROTECTION_1C0800);
		func_05AE0A(d7_2);
		unk_10400B++;
	}
}

void func_05B868(void)
{
	uint16_t d7 = 0;

	if (unk_1060AC == 0u)
	{
		d7 = 1u;
		func_05AE3A(d7);
		unk_10400B++;
	}
}

void func_05B880(void)
{
	if (unk_1060AC == 0u)
	{
		unk_1040FC = 0x5C00u;
		unk_104104 = 0x5C00u;
		unk_10400A = 0x5Au;
		unk_10400B++;
	}
}

void func_05B8AC(void)
{
	uint8_t t1 = 0;

	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		unk_1040FC = 0u;
		unk_104104 = 0u;
		unk_10400A = 0x3Cu;
		unk_10400B++;
	}
}

void func_05B8D0(void)
{
	if (unk_1060AC == 0u)
	{
		unk_10400A = 0x78u;
		unk_10400B++;
	}
}

void func_05B8E8(void)
{
	uint8_t d7 = 0;

	if (unk_1060AC == 0u)
	{
		d7 = 0x5Au;
		func_00B18C(d7, 0u);
		unk_10400A = 0xB4u;
		unk_10400B++;
	}
}

void func_05B90A(void)
{
	if (unk_1060AC == 0u)
		unk_10400B++;
}

void func_05B91A(uint32_t a1, uint32_t a2)
{
	func_00C7BC(a1, a2);
	func_05B934();
}

void func_05B922(uint32_t a1, uint32_t a2)
{
	uint32_t a6 = 0;

	func_00C7BC(a1, a2);
	a6 = sequence_steps_05b928_ADDRESS;
	func_05C152(a6);
	func_05B934();
}

void func_05B934(void)
{
	uint16_t d7 = 0;

	if ((uint8_t)unk_105900 != 0u)
		return;
	unk_106157++;
	d7 = 0u;
	func_05AE3A(d7);
	unk_10400B++;
}

void func_05B944(void)
{
	if (unk_1060AC == 0u)
	{
		unk_10400B++;
		unk_10400D = 0u;
		unk_10400C = 6u;
	}
}

void func_05B962(void)
{
	if (unk_1060AC == 0u)
	{
		unk_1040F8 = 0xFFFFA400u;
		unk_104100 = 0x200000u;
		unk_10400A = 0x5Au;
		unk_10400B++;
	}
}

void func_05B98E(void)
{
	uint16_t d7 = 0;
	uint8_t t1 = 0;

	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 != 1u)
		return;
	unk_1040F8 = 0u;
	unk_104100 = 0u;
	unk_106157++;
	d7 = 0u;
	func_05AE3A(d7);
	unk_10400B++;
}

void func_05B9A6(void)
{
	if (unk_1060AC == 0u)
	{
		unk_10400A = 0xB4u;
		unk_10400D = 0u;
		unk_10400C = 0x78u;
		io_write16(SPRITES_1801F8, 0x180u);
		io_write16(SPRITES_180278, 0x180u);
		io_write16(SPRITES_1801FE, 0xFFC0u);
		io_write16(SPRITES_18027E, 0xFFC0u);
		unk_10400B++;
		io_write8(SPRITES_1801AA, 1u);
		io_write8(SPRITES_18022A, 1u);
		io_write8(SPRITES_1801B2, 0xAu);
		io_write8(SPRITES_180232, 0xAu);
	}
}

void func_05BA02(void)
{
	if (unk_1060AC == 0u)
	{
		unk_10400A = 0x42u;
		unk_10400B++;
	}
}

void func_05BA1A(uint32_t a1, uint32_t a2)
{
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint8_t t1 = 0;

	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		a6 = picture_script_06fcee_ADDRESS;
		func_00C75C(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &a1, &a2, &ignored_6, &ignored_7, &a6);
		unk_10400B++;
	}
}

void func_05BA36(uint32_t a1, uint32_t a2)
{
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	func_00C7BC(a1, a2);
	if ((uint8_t)unk_105900 == 0u)
	{
		a6 = fade_06ee64_ADDRESS;
		func_05C292(a6, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
		unk_10400B++;
	}
}

void func_05BA5C(uint32_t a1, uint32_t a2)
{
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	func_00C7BC(a1, a2);
	a6 = sequence_steps_05ba62_ADDRESS;
	func_05C152(a6);
	if ((uint8_t)unk_105900 == 0u)
	{
		a6 = fade_06ee7a_ADDRESS;
		func_05C292(a6, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
		unk_10400B++;
	}
}

void func_05BA8E(uint32_t a1, uint32_t a2)
{
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	func_00C7BC(a1, a2);
	a6 = sequence_steps_05ba94_ADDRESS;
	func_05C152(a6);
	if ((uint8_t)unk_105900 == 0u)
	{
		a6 = fade_06eea2_ADDRESS;
		func_05C292(a6, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
		unk_10400B++;
	}
}

void func_05BAC0(uint8_t d5)
{
	uint32_t carry = 0;
	uint32_t a5 = 0, a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	func_00CD40(&ignored, &ignored_2, &ignored_3, &carry);
	if (carry)
	{
		a6 = steve_name_text_ADDRESS;
		a5 = font_0091b0_ADDRESS;
		func_00901E(d5, a5, &ignored_4, &ignored_2, &ignored_5, &a6);
		unk_10400A = 0xB4u;
		unk_10400B++;
	}
}

void func_05BAEA(uint8_t d5)
{
	uint32_t carry = 0;
	uint32_t a5 = 0, a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	func_00CD40(&ignored, &ignored_2, &ignored_3, &carry);
	if (carry)
	{
		a6 = billy_name_text_ADDRESS;
		a5 = font_0091b0_ADDRESS;
		func_00901E(d5, a5, &ignored_4, &ignored_2, &ignored_5, &a6);
		unk_10400A = 0xB4u;
		unk_10400B++;
	}
}

void func_05BB14(uint8_t d5)
{
	uint32_t carry = 0;
	uint32_t a5 = 0, a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	func_00CD40(&ignored, &ignored_2, &ignored_3, &carry);
	if (carry)
	{
		a6 = bob_name_text_ADDRESS;
		a5 = font_0091b0_ADDRESS;
		func_00901E(d5, a5, &ignored_4, &ignored_2, &ignored_5, &a6);
		unk_10400A = 0xB4u;
		unk_10400B++;
	}
}

void func_05BB3E(uint8_t d5)
{
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint8_t t1 = 0;

	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		a6 = bob_name_text_ADDRESS;
		func_00934A(d5, &ignored, &ignored_2, &a6);
		a6 = fade_06ebbc_ADDRESS;
		func_05C292(a6, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored, &ignored_7);
		unk_10400B++;
		unk_10400A = 0x1Eu;
	}
}

void func_05BB74(void)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	func_00CD40(&ignored, &ignored_2, &ignored_3, &carry);
	if (carry)
	{
		unk_10400A = 0x1Eu;
		unk_10400B++;
	}
}

void func_05BB8C(uint32_t a1, uint32_t a2)
{
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	func_00C7BC(a1, a2);
	if ((uint8_t)unk_105900 == 0u)
	{
		a6 = fade_06eeca_ADDRESS;
		func_05C292(a6, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
		unk_10400B++;
	}
}

void func_05BBB2(uint8_t d5)
{
	uint32_t carry = 0;
	uint32_t a5 = 0, a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	func_00CD40(&ignored, &ignored_2, &ignored_3, &carry);
	if (carry)
	{
		a6 = cormano_name_text_ADDRESS;
		a5 = font_0091b0_ADDRESS;
		func_00901E(d5, a5, &ignored_4, &ignored_2, &ignored_5, &a6);
		unk_10400A = 0xB4u;
		unk_10400B++;
	}
}

void func_05BBDC(void)
{
	uint32_t a6 = 0;

	if (unk_1060AC != 0u)
		return;
	a6 = colour_cycles_010f70_ADDRESS;
	func_00CDE0(a6);
	unk_10400A = 0x78u;
	if (unk_104160 != 0u)
		unk_10400A = 0xF0u;
	unk_10400B++;
}

void func_05BC10(void)
{
	uint32_t a3 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0;
	uint8_t t1 = 0;

	func_00CEA4(&ignored, &ignored_2);
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		unk_104100 = 0x6D40u;
		unk_10400A = 0x96u;
		a3 = object_list_070ce2_ADDRESS;
		func_05BF00(&ignored_3, &ignored_4, &ignored, &ignored_2, &ignored_5, &a3, &ignored_6, &ignored_7, &ignored_8);
		io_write16(SPRITES_180078, 0xFEB8u);
		io_write8(SPRITES_18000F, 0x10u);
		io_write16(SPRITES_1800F8, 0xFEB8u);
		io_write8(SPRITES_18008F, 0x10u);
		io_write16(SPRITES_180178, 0xFEB8u);
		io_write8(SPRITES_18010F, 0x10u);
		io_write16(SPRITES_1801F8, 0xFEB8u);
		io_write8(SPRITES_18018F, 0x10u);
		io_write16(SPRITES_180278, 0xFEB8u);
		io_write8(SPRITES_18020F, 0x10u);
		io_write16(SPRITES_1802F8, 0xFEB8u);
		io_write8(SPRITES_18028F, 0x10u);
		io_write16(SPRITES_180378, 0xFEB8u);
		io_write8(SPRITES_18030F, 0x10u);
		io_write16(SPRITES_1803F8, 0xFEB8u);
		io_write8(SPRITES_18038F, 0x10u);
		io_write16(SPRITES_180478, 0xFEB8u);
		io_write8(SPRITES_18040F, 0x10u);
		io_write16(SPRITES_1804F8, 0xFEB8u);
		io_write8(SPRITES_18048F, 0x10u);
		io_write16(SPRITES_180578, 0xFEB8u);
		io_write8(SPRITES_18050F, 0x10u);
		io_write16(SPRITES_1805F8, 0xFEB8u);
		io_write8(SPRITES_18058F, 0x10u);
		unk_10400B++;
	}
}

void func_05BCB4(void)
{
	uint32_t ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	func_00CEA4(&ignored, &ignored_2);
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 != 1u)
		return;
	unk_104100 = 0u;
	unk_10601A &= 0xFFFF0000u;
	unk_10400C = 0u;
	unk_10400D = 0x5Au;
	if (unk_104160 != 0u)
	{
		unk_10400C = 1u;
		unk_10400D = 0xEu;
	}
	io_write16(SPRITES_180078, 0u);
	io_write16(SPRITES_1800F8, 0u);
	io_write16(SPRITES_180178, 0u);
	io_write16(SPRITES_1801F8, 0u);
	io_write16(SPRITES_180278, 0u);
	io_write16(SPRITES_1802F8, 0u);
	io_write16(SPRITES_180378, 0u);
	io_write16(SPRITES_1803F8, 0u);
	io_write16(SPRITES_180478, 0u);
	io_write16(SPRITES_1804F8, 0u);
	io_write16(SPRITES_180578, 0u);
	io_write16(SPRITES_1805F8, 0u);
	unk_10400B++;
}

void func_05BD24(void)
{
	uint16_t d7 = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;
	uint32_t unk_10400C_halfword = 0;

	func_00CEA4(&ignored, &ignored_2);
	t1 = (((uint32_t)unk_10400C << 8u) | unk_10400D);
	unk_10400C_halfword = t1 - 1u;
	unk_10400C = (uint8_t)(unk_10400C_halfword >> 8u);
	unk_10400D = (uint8_t)unk_10400C_halfword;
	if (t1 != 1u)
		return;
	a6 = colour_cycles_010f70_ADDRESS;
	func_00CE6A(a6);
	unk_106157++;
	d7 = 0u;
	func_05AE3A(d7);
	unk_10400B++;
}

void func_05BD42(void)
{
	if (unk_1060AC == 0u)
	{
		unk_1040F8 = 0xFFFB6DB0u;
		unk_1040FC = 0x4925u;
		AT32(unk_106032, -2) = scroll_list_070436_ADDRESS;
		unk_106036 = scroll_list_0707da_ADDRESS;
		unk_10400A = 0x38u;
		unk_10400B++;
		unk_10400C = 1u;
	}
}

void func_05BD8A(void)
{
	uint8_t t1 = 0;

	func_05BEB4();
	func_05C0F4();
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		unk_106012 &= 0xFFFF0000u;
		unk_106016 &= 0xFFFF0000u;
		unk_1040F8 = 0xFFFB13B0u;
		unk_1040FC = 0x4EC5u;
		unk_10400A = 0x34u;
		unk_10400B++;
	}
}

void func_05BDCC(void)
{
	uint8_t t1 = 0;

	func_05BEB4();
	func_05C0F4();
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		unk_106012 &= 0xFFFF0000u;
		unk_106016 &= 0xFFFF0000u;
		unk_1040F8 = 0xFFFAAAA8u;
		unk_1040FC = tally_name_texts_0_ADDRESS + 0xCu;
		unk_10400A = 0x30u;
		unk_10400B++;
	}
}

void func_05BE0E(void)
{
	uint8_t t1 = 0;

	func_05BEB4();
	func_05C0F4();
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		unk_106012 &= 0xFFFF0000u;
		unk_106016 &= 0xFFFF0000u;
		unk_1040F8 = 0xFFFA2E88u;
		unk_1040FC = 0x5D18u;
		unk_10400A = 0x2Cu;
		unk_10400B++;
	}
}

void func_05BE50(void)
{
	uint8_t t1 = 0;

	func_05BEB4();
	func_05C0F4();
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		unk_106012 &= 0xFFFF0000u;
		unk_106016 &= 0xFFFF0000u;
		unk_1040F8 = 0xFFF99998u;
		unk_1040FC = 0x6668u;
		unk_10400A = 0x28u;
		unk_10400B++;
	}
}

void func_05BE90(void)
{
	uint32_t a6 = 0;
	uint8_t t1 = 0;

	func_05BEB4();
	func_05C0F4();
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 != 1u)
		return;
	a6 = colour_cycles_010f70_ADDRESS;
	func_00CE6A(a6);
	unk_106157 = 0u;
}

void func_05BEB4(void)
{
	uint8_t d7 = 0;
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		d7 = 0x69u;
		func_00B18C(d7, 0u);
		unk_10400C = 0x24u;
	}
}

void func_05BED0(uint32_t *p_d7, uint32_t *p_carry)
{
	uint16_t d7 = (uint16_t)*p_d7;
	uint32_t carry = *p_carry;
	uint32_t a6 = 0, d7_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	a6 = palette_table_06d6c0[d7 & 0x3FFFu];
	d7_2 = (uint16_t)(int8_t)unk_105800 * 6u;
	unk_105800++;
	a6 += (int16_t)d7_2;
	func_00D04E(a6, &ignored, &ignored_2, &d7_2, &ignored_3, &ignored_4, &ignored_5);
	carry = unk_105800 < 4u;
	*p_d7 = d7_2;
	*p_carry = carry;
}

void func_05BF00(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = 0;

	*p_a4 = 0x180000u;
	*p_d6 = 1u;
	func_05BF08(&d0, p_d2, p_d3, p_d4, p_d6, p_a3, p_a4, p_a5, p_a6);
	*p_d0 = (*p_d0 & 0xFFFFFF00u) | (d0 & 0xFFu);
}

void func_05BF08(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint8_t d6 = (uint8_t)*p_d6;
	uint32_t a3 = *p_a3;
	uint32_t a4 = *p_a4;
	uint32_t a0 = 0, count = 0, d0 = 0;
	uint16_t t1 = 0;

	count = mem_read16(a3);
	a3 += 2u;
	do
	{
		io_write16(a4 + 0x50u, mem_read16(a3));
		a3 += 2u;
		io_write16(a4 + 0x54u, mem_read16(a3));
		io_write8(a4 + 2u, 1u);
		a3 += 2u;
		*p_a6 = mem_read32(a3);
		a3 += 4u;
		func_05BFBC(a4, &d0, &count, p_a6);
		io_write8(a4 + 1u, d6);
		d6++;
		a0 = a4;
		func_05C02A(a0, p_d2, p_d3, p_d4, p_a5);
		a4 += 0x80u;
		if (a4 >= SPRITE_RAM + 0x1C80u)
			break;
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	*p_d0 = (*p_d0 & 0xFFFFFF00u) | (d0 & 0xFFu);
	*p_d6 = (*p_d6 & 0xFFFFFF00u) | d6;
	*p_a3 = a3;
	*p_a4 = a4;
}

void func_05BF3C(void)
{
	uint32_t a0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	a0 = SPRITE_RAM;
	do
	{
		if (io_read8(a0 + 2u) != 0u)
		{
			func_014346(ignored, a0);
			func_05BF64(a0);
			func_05BFB0(a0);
			func_05C02A(a0, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
		}
		a0 += 0x80u;
	} while (a0 < SPRITE_RAM + 0x1C80u);
}

void func_05BF64(uint32_t a0)
{
	uint16_t d6 = 0;
	uint32_t d7 = 0;
	uint8_t t1 = 0;
	uint32_t t2 = 0, t3 = 0;

	d6 = 1u;
	if (io_read8(a0 + 0x2Au) == 0u)
	{
		io_write16(a0 + 0x78u, io_read16(a0 + 0x78u) + io_read16(a0 + 0x7Au));
		io_write16(a0 + 0x7Cu, io_read16(a0 + 0x7Cu) + io_read16(a0 + 0x7Eu));
	}
	else
	{
		d6 = 0xAu;
		t1 = io_read8(a0 + 0x32u);
		io_write8(a0 + 0x32u, t1 - 1u);
		if (t1 == 1u)
		{
			io_write8(a0 + 0x32u, 0xAu);
			io_write16(a0 + 0x78u, io_read16(a0 + 0x78u) + io_read16(a0 + 0x7Au));
			io_write16(a0 + 0x7Cu, io_read16(a0 + 0x7Cu) + io_read16(a0 + 0x7Eu));
			d7 = (int16_t)io_read16(a0 + 0x78u);
			d7 = d6 == 0u ? d7 : m68k_divs(d7, d6);
			if (d6 == 0u)
				func_001ED4();
			t2 = io_read32(a0 + 0x50u) + ((uint32_t)(int16_t)d7 << 8);
			io_write16(a0 + 0x52u, t2);
			io_write16(a0 + 0x50u, t2 >> 16);
			d7 = (int16_t)io_read16(a0 + 0x7Cu);
			d7 = d6 == 0u ? d7 : m68k_divs(d7, d6);
			if (d6 == 0u)
				func_001ED4();
			t3 = io_read32(a0 + 0x54u) + ((uint32_t)(int16_t)d7 << 8);
			io_write16(a0 + 0x56u, t3);
			io_write16(a0 + 0x54u, t3 >> 16);
			return;
		}
	}
	d7 = (int16_t)io_read16(a0 + 0x78u);
	d7 = d6 == 0u ? d7 : m68k_divs(d7, d6);
	if (d6 == 0u)
		func_001ED4();
	t2 = io_read32(a0 + 0x50u) + ((uint32_t)(int16_t)d7 << 8);
	io_write16(a0 + 0x52u, t2);
	io_write16(a0 + 0x50u, t2 >> 16);
	d7 = (int16_t)io_read16(a0 + 0x7Cu);
	d7 = d6 == 0u ? d7 : m68k_divs(d7, d6);
	if (d6 == 0u)
		func_001ED4();
	t3 = io_read32(a0 + 0x54u) + ((uint32_t)(int16_t)d7 << 8);
	io_write16(a0 + 0x56u, t3);
	io_write16(a0 + 0x54u, t3 >> 16);
}

void func_05BFB0(uint32_t a0)
{
	uint32_t a4 = 0, a6 = 0, ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x17u);
	io_write8(a0 + 0x17u, t1 - 1u);
	if (t1 != 1u)
		return;
	a6 = io_read32(a0 + 0x1Cu);
	a4 = a0;
	func_05BFBC(a4, &ignored, &ignored_2, &a6);
}

void func_05BFBC(uint32_t a4, uint32_t *p_d0, uint32_t *p_d7, uint32_t *p_a6)
{
	uint16_t d7 = (uint16_t)*p_d7;
	uint32_t a6 = *p_a6;
	uint8_t d0 = 0, d1 = 0, d2 = 0;
	uint32_t a5 = 0;
	uint32_t stack = 0;
	uint32_t t1 = 0, t2 = 0;

	for (;;)
	{
		d0 = mem_read8(a6);
		a6++;
		d1 = mem_read8(a6);
		a6++;
		if ((d0 & 0x40u) == 0u)
			break;
		a6 = mem_read32(a6);
	}
	if ((d0 & 0x20u) != 0u)
	{
		d7 = mem_read16(a6);
		stack = a6 + 2u;
		func_00B18C((uint8_t)d7, a6);
		a6 = stack;
	}
	io_write8(a4 + 0x16u, d0);
	io_write8(a4 + 0x17u, d1);
	if ((d0 & 0x80u) == 0u)
	{
		a5 = unk_10615C + (int16_t)((uint32_t)mem_read16(a6) << 3);
		t1 = a5;
		a5++;
		io_write8(a4, mem_read8(t1));
		t2 = a5;
		a5++;
		d2 = mem_read8(t2);
		a6 += 2u;
		if (d2 == 0x20u)
			io_write8(a4 + 0xFu, d2);
		io_write16(a4 + 4u, mem_read16(a5));
		a5 += 2u;
		io_write16(a4 + 0x18u, mem_read16(a5));
		a5 += 2u;
		io_write16(a4 + 0x58u, (int8_t)mem_read8(a5));
		io_write16(a4 + 0x5Au, (int8_t)mem_read8(a5 + 1u));
		io_write32(a4 + 0x1Cu, a6);
	}
	*p_d0 = (*p_d0 & 0xFFFFFF00u) | d0;
	*p_d7 = (*p_d7 & 0xFFFF0000u) | d7;
	*p_a6 = a6;
}

void func_05C02A(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t d2 = 0, ignored = 0;

	*p_a5 = scale_table_ADDRESS;
	d2 = io_read8(a0 + 0xFu);
	d2 = (uint16_t)(d2 << 1);
	d2 = scale_table[d2 / 2u];
	io_write16(a0 + 0x10u, d2);
	io_write16(a0 + 0x14u, d2);
	d2 = io_read16(a0 + 0x50u);
	d3 = (d3 & ~0xFFFFu) | io_read16(a0 + 0x58u);
	func_05C066(a0, &d3, &ignored);
	d2 = (uint16_t)(d2 + d3);
	io_write16(a0 + 0xCu, d2);
	d2 = io_read16(a0 + 0x54u);
	d3 = (d3 & ~0xFFFFu) | io_read16(a0 + 0x5Au);
	func_05C066(a0, &d3, p_d4);
	d2 = (uint16_t)(d2 + d3);
	io_write16(a0 + 8u, d2);
	*p_d2 = d2;
	*p_d3 = d3;
}

void func_05C066(uint32_t a0, uint32_t *p_d3, uint32_t *p_d4)
{
	*p_d4 = io_read8(a0 + 0xFu);
	if (*p_d4 == 0x20u)
	{
		return;
	}
	*p_d3 = ((int16_t)*p_d3 * *p_d4) >> 5;
}

uint32_t func_05C078(void)
{
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	unk_106012 += unk_1040F8;
	unk_106186 += unk_1040FC;
	unk_10601A += unk_104100;
	unk_10618A += unk_104104;
	unk_106122 += (uint32_t)(int16_t)unk_10612A << 8;
	unk_106164 += (uint32_t)(int16_t)unk_10612C << 8;
	unk_106126 += (uint32_t)(int16_t)unk_10612E << 8;
	unk_106168 += (uint32_t)(int16_t)unk_106130 << 8;
	func_04E530(&ignored, &ignored_2, &ignored_3);
	func_04E7B0(&d0, &ignored_2);
	return d0;
}

void func_05C0F4(void)
{
	uint32_t a2 = 0, a5 = 0, d0 = 0;

	func_05C10A();
	a2 = unk_106036_ADDRESS;
	d0 = unk_10601A;
	a5 = unk_104100_ADDRESS;
	func_05C11C(d0, a2, a5);
}

void func_05C10A(void)
{
	uint32_t a2 = 0, a5 = 0, d0 = 0;

	a2 = unk_106032_ADDRESS;
	d0 = unk_106012;
	a5 = unk_1040F8_ADDRESS;
	func_05C11C(d0, a2, a5);
}

void func_05C11C(uint32_t d0, uint32_t a2, uint32_t a5)
{
	uint16_t count = 0;
	uint32_t a1 = 0, a4 = 0, a5_2 = 0, a6 = 0, d0_2 = 0, d1 = 0, d2 = 0, d3 = 0, ignored = 0, ignored_2 = 0;

	a1 = mem_read32(a2);
	d1 = mem_read32(a1);
	a1 += 4u;
	if (d1 == 0xFFFFFFFFu)
		return;
	if ((int16_t)mem_read16(a5) < 0)
	{
		if (d0 <= d1)
		{
			a4 = mem_read32(a1);
			a1 += 4u;
			d0_2 = mem_read32(a1);
			a1 += 4u;
			a5_2 = mem_read32(a1);
			a1 += 4u;
			d2 = mem_read8(a1);
			a1++;
			count = mem_read8(a1);
			a1++;
			d3 = mem_read16(a1);
			a1 += 2u;
			a6 = mem_read32(a1);
			mem_write32(a2, a1 + 4u);
			func_05A666(d0_2, count, a5_2, a6, &d2, &d3, &ignored, &ignored_2, &a4);
		}
	}
	else if (d1 <= d0)
	{
		a4 = mem_read32(a1);
		a1 += 4u;
		d0_2 = mem_read32(a1);
		a1 += 4u;
		a5_2 = mem_read32(a1);
		a1 += 4u;
		d2 = mem_read8(a1);
		a1++;
		count = mem_read8(a1);
		a1++;
		d3 = mem_read16(a1);
		a1 += 2u;
		a6 = mem_read32(a1);
		mem_write32(a2, a1 + 4u);
		func_05A666(d0_2, count, a5_2, a6, &d2, &d3, &ignored, &ignored_2, &a4);
		return;
	}
}

void func_05C152(uint32_t a6)
{
	uint16_t d0 = 0;
	uint8_t t1 = 0;
	uint32_t jump_target = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		a6 += unk_10400D * 6u;
		d0 = mem_read16(a6);
		a6 += 2u;
		if (d0 != 0xFFFFu)
		{
			unk_10400C = (uint8_t)d0;
			jump_target = mem_read32(a6);
			switch (jump_target)
			{
			case func_05C20A_ADDRESS:
				func_05C20A();
				break;
			case func_05C21C_ADDRESS:
				func_05C21C();
				break;
			case func_05C236_ADDRESS:
				func_05C236();
				break;
			case func_05C248_ADDRESS:
				func_05C248();
				break;
			case func_05C262_ADDRESS:
				func_05C262();
				break;
			}
			unk_10400D++;
		}
	}
}

void func_05C20A(void)
{
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
}

uint32_t func_05C21C(void)
{
	uint32_t a4 = 0, d6 = 0;

	d6 = 0u;
	a4 = func_05C274(d6);
	io_write8(PRIORITY_5C0713, 0xCu);
	io_write8(PRIORITY_5C0715, 0x36u);
	return a4;
}

void func_05C236(void)
{
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x36u);
}

uint32_t func_05C248(void)
{
	uint32_t a4 = 0, d6 = 0;

	d6 = 0x7FFF7FFFu;
	a4 = func_05C274(d6);
	io_write8(PRIORITY_5C0713, 0xCu);
	io_write8(PRIORITY_5C0715, 0x36u);
	return a4;
}

void func_05C262(void)
{
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x3Fu);
}

uint32_t func_05C274(uint32_t d6)
{
	uint16_t count = 0;
	uint32_t a4 = 0;
	uint16_t t1 = 0;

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
	return a4;
}

void func_05C292(uint32_t a6, uint32_t *p_d1, uint32_t *p_count, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = (uint16_t)*p_d1;
	uint16_t count = (uint16_t)*p_count;
	uint16_t d4 = (uint16_t)*p_d4;
	uint16_t d5 = (uint16_t)*p_d5;
	uint32_t a5 = *p_a5;
	uint32_t carry = 0, extend = 0;
	uint16_t count_2 = 0, d4_2 = 0, d7 = 0;
	uint32_t a3 = 0, a4 = 0, a6_2 = 0, d6 = 0;
	uint16_t t1 = 0, t8 = 0, t9 = 0;
	uint32_t t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	d6 = func_05C340(d6);
	t1 = mem_read16(a6);
	count_2 = t1;
	a6 += 2u;
	if (t1 != 0u)
	{
		carry = count_2 == 0u;
		extend = carry;
		count_2--;
		d1 = mem_read16(a6);
		unk_105802 = m68k_shift(M68K_LSL, 1u, d1 & 0x3Fu, extend, 16);
		a3 = a6 + 2u;
		a4 = 0x105300u;
		do
		{
			func_05C312(&a3, &a5);
			a6_2 = mem_read32(a3);
			mem_write32(a4, a5);
			count = 0xFu;
			a3 += 4u;
			a4 += 4u;
			do
			{
				d6 = mem_read16(a6_2);
				d5 = mem_read16(a5);
				d7 = (d6 << 8) & 0x1F00u;
				d4_2 = ((uint32_t)d5 << 8) & 0x1F00u;
				t2 = a4;
				a4 += 2u;
				mem_write16(t2, d4_2);
				carry = d7 < d4_2;
				extend = carry;
				t3 = a4;
				a4 += 2u;
				mem_write16(t3, m68k_shift(M68K_ASR, (uint16_t)(d7 - d4_2), d1 & 0x3Fu, extend, 16));
				d7 = (d6 << 3) & 0x1F00u;
				d4_2 = ((uint32_t)d5 << 3) & 0x1F00u;
				t4 = a4;
				a4 += 2u;
				mem_write16(t4, d4_2);
				carry = d7 < d4_2;
				extend = carry;
				t5 = a4;
				a4 += 2u;
				mem_write16(t5, m68k_shift(M68K_ASR, (uint16_t)(d7 - d4_2), d1 & 0x3Fu, extend, 16));
				d7 = (d6 >> 2) & 0x1F00u;
				d4 = (d5 >> 2) & 0x1F00u;
				t6 = a4;
				a4 += 2u;
				mem_write16(t6, d4);
				carry = d7 < d4;
				extend = carry;
				t7 = a4;
				a4 += 2u;
				mem_write16(t7, m68k_shift(M68K_ASR, (uint16_t)(d7 - d4), d1 & 0x3Fu, extend, 16));
				t8 = count - 1u;
				count = t8;
				a6_2 += 2u;
				a5 += 2u;
			} while (t8 != 0xFFFFu);
			t9 = count_2 - 1u;
			count_2 = t9;
		} while (t9 != 0xFFFFu);
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_d4 = (*p_d4 & 0xFFFF0000u) | d4;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_a5 = a5;
}

void func_05C312(uint32_t *p_a3, uint32_t *p_a5)
{
	uint32_t a3 = *p_a3;

	*p_a5 = TABLE32(palette_banks_05c358, (mem_read16(a3) & 0x700u) >> 6);
	unk_105A0A = mem_read16(a3);
	unk_1058FC = 0x6007u;
	*p_a5 += (int16_t)((uint32_t)io_read16(PROTECTION_1C0800) << 5);
	a3 += 2u;
	*p_a3 = a3;
}

uint32_t func_05C340(uint32_t count)
{
	uint32_t a4 = 0, d7 = 0;
	uint16_t t1 = 0;

	a4 = 0x105300u;
	count = (count & ~0xFFFFu) | 5u;
	d7 = 0u;
	do
	{
		mem_write32(a4, d7);
		a4 += 0xC4u;
		t1 = count - 1u;
		count = (count & ~0xFFFFu) | t1;
	} while (t1 != 0xFFFFu);
	return count;
}

void func_05C370(void)
{
	switch ((uint32_t)(int8_t)unk_10400D)
	{
	case 0:
		func_05C396();
		return;
	case 1:
		func_05C3B4();
		return;
	case 2:
		func_05C424();
		return;
	case 3:
		func_05C454();
		return;
	}
}

void func_05C396(void)
{
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		io_write8(SPRITES_1801AA, 0u);
		io_write8(SPRITES_18022A, 0u);
		unk_10400D++;
	}
}

void func_05C3B4(void)
{
	uint32_t a3 = 0, a4 = 0, a6 = 0, d6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	a6 = SPRITE_RAM + 0x180u;
	if ((int16_t)io_read16(SPRITES_1801D4) <= 0x70)
	{
		io_write16(a6 + 0x78u, 0u);
		io_write16(a6 + 0x7Eu, 0u);
		io_write16(a6 + 0x7Cu, 0u);
		io_write16(a6 + 0xF8u, 0u);
		io_write16(a6 + 0xFEu, 0u);
		io_write16(a6 + 0xFCu, 0u);
		a3 = object_list_070c3c_ADDRESS;
		d6 = 4u;
		io_write16(a6 + 0x40u, io_read16(a6 + 0x50u));
		a4 = a6;
		func_05BF08(&ignored, &ignored_2, &ignored_3, &ignored_4, &d6, &a3, &a4, &ignored_5, &ignored_6);
		io_write16(SPRITES_1801D4, 0x70u);
		io_write16(SPRITES_180254, 0x70u);
		io_write16(SPRITES_1801D0, io_read16(SPRITES_1801C0));
		io_write16(SPRITES_180250, io_read16(SPRITES_1801C0));
		io_write16(SPRITES_1801FC, 0x240u);
		io_write16(SPRITES_18027C, 0x240u);
		io_write16(SPRITES_1801FE, 0xFFC0u);
		io_write16(SPRITES_18027E, 0xFFC0u);
		unk_10400D++;
	}
}

void func_05C424(void)
{
	uint32_t a6 = 0;

	a6 = SPRITE_RAM + 0x180u;
	if ((int16_t)io_read16(SPRITES_1801D4) > 0x70)
	{
		func_05C454();
		return;
	}
	io_write16(a6 + 0x54u, 0x70u);
	io_write16(a6 + 0xD4u, 0x70u);
	io_write16(a6 + 0x78u, 0u);
	io_write16(a6 + 0x7Eu, 0u);
	io_write16(a6 + 0x7Cu, 0u);
	io_write16(a6 + 0xF8u, 0u);
	io_write16(a6 + 0xFEu, 0u);
	io_write16(a6 + 0xFCu, 0u);
	unk_10400D++;
	func_05C454();
}

void func_05C454(void)
{
}
