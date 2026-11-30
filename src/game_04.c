/**
 *    Name:        game_04.c
 *    Description: the game's functions, part 04 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    30-11-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

void func_00B4D8(void)
{
	uint16_t d7 = 0;
	uint16_t t1 = 0;

	t1 = unk_105D0E;
	d7 = (uint16_t)(t1 - 1u);
	if (t1 == 0u)
		d7 = 0x1Fu;
	unk_105D0E = d7;
	unreached_00b6b0();
	unreached_00b720();
}

void func_00B4F2(void)
{
	unk_105D02++;
	unreached_00b720();
}

void func_00B4FC(void)
{
	unk_105D02--;
	unreached_00b720();
}

void func_00B506(void)
{
	unreached_00b6d0();
	unreached_00b720();
}

void func_00B50E(void)
{
	unreached_00b6b0();
	unreached_00b720();
}

void func_00B516(void)
{
	uint32_t a6 = 0;

	a6 = colour_editor_keys_00b522_ADDRESS;
	a6 = func_00B59A(a6);
	switch (a6)
	{
	case func_00B258_ADDRESS:
		func_00B258();
		return;
	case func_00B53E_ADDRESS:
		func_00B53E();
		return;
	case func_00B55C_ADDRESS:
		func_00B55C();
		return;
	case func_00B576_ADDRESS:
		func_00B576();
		return;
	case func_00B580_ADDRESS:
		func_00B580();
		return;
	case func_00B58A_ADDRESS:
		func_00B58A();
		return;
	case func_00B592_ADDRESS:
		func_00B592();
		return;
	}
}

void func_00B53E(void)
{
	uint16_t d7 = 0;

	d7 = (uint16_t)(unk_105D10 + 1u);
	if (d7 > 0x1Fu)
		d7 = 0u;
	unk_105D10 = d7;
	unreached_00b6b0();
	unreached_00b720();
}

void func_00B55C(void)
{
	uint16_t d7 = 0;
	uint16_t t1 = 0;

	t1 = unk_105D10;
	d7 = (uint16_t)(t1 - 1u);
	if (t1 == 0u)
		d7 = 0x1Fu;
	unk_105D10 = d7;
	unreached_00b6b0();
	unreached_00b720();
}

void func_00B576(void)
{
	unk_105D02 = 0u;
	unreached_00b720();
}

void func_00B580(void)
{
	unk_105D02--;
	unreached_00b720();
}

void func_00B58A(void)
{
	unreached_00b6d0();
	unreached_00b720();
}

void func_00B592(void)
{
	unreached_00b6b0();
	unreached_00b720();
}

uint32_t func_00B59A(uint32_t a6)
{
	uint32_t a6_2 = 0, d4 = 0;

	d4 = 0u;
	d4 = func_00B5AA(d4);
	a6_2 = mem_read32(a6 + (uint16_t)(d4 << 2));
	return a6_2;
}

uint32_t func_00B5AA(uint32_t d4)
{
	uint32_t d4_2 = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	if ((unk_104058 & 0x10u) != 0u)
	{
		d4_2 = 5u;
		return d4_2;
	}
	if ((unk_10405C & 0x10u) != 0u)
	{
		d4_2 = 6u;
		return d4_2;
	}
	if ((unk_104058 & 4u) != 0u)
	{
		if ((unk_10405C & 4u) != 0u)
		{
			t1 = unk_105D04;
			unk_105D04 = t1 - 1u;
			if (t1 != 1u)
				return d4;
		}
		d4_2 = 1u;
		unk_105D04 = 0xAu;
		return d4_2;
	}
	if ((unk_104058 & 8u) != 0u)
	{
		if ((unk_10405C & 8u) != 0u)
		{
			t2 = unk_105D04;
			unk_105D04 = t2 - 1u;
			if (t2 != 1u)
				return d4;
		}
		d4_2 = 2u;
		unk_105D04 = 0xAu;
		return d4_2;
	}
	if ((unk_104058 & 2u) != 0u)
	{
		if ((unk_10405C & 2u) != 0u)
		{
			t3 = unk_105D04;
			unk_105D04 = t3 - 1u;
			if (t3 != 1u)
				return d4;
		}
		d4_2 = 3u;
		unk_105D04 = 0xCu;
		return d4_2;
	}
	if ((unk_104058 & 1u) == 0u)
		return d4;
	if ((unk_10405C & 1u) != 0u)
	{
		t4 = unk_105D04;
		unk_105D04 = t4 - 1u;
		if (t4 != 1u)
			return d4;
	}
	d4_2 = 4u;
	unk_105D04 = 0xCu;
	return d4_2;
}

void unreached_00b680(void)
{
	uint32_t extend = 0;
	uint16_t d0 = 0;
	uint32_t a4 = 0;

	func_00B6E8(&a4, &extend);
	d0 = mem_read16(a4);
	unk_105D10 = m68k_shift(M68K_ROL, d0, 6u, extend, 16) & 0x1Fu;
	unk_105D0E = (d0 >> 5) & 0x1Fu;
	unk_105D0C = d0 & 0x1Fu;
}

void unreached_00b6b0(void)
{
	uint32_t extend = 0;
	uint32_t a4 = 0;

	func_00B6E8(&a4, &extend);
	mem_write16(a4, m68k_shift(M68K_ROR, unk_105D10, 6u, extend, 16) + ((uint32_t)unk_105D0E << 5) + unk_105D0C);
}

void unreached_00b6d0(void)
{
	uint32_t extend = 0;
	uint16_t d6 = 0;
	uint32_t a4 = 0;

	func_00B6E8(&a4, &extend);
	d6 = 0u;
	if ((unk_104176 & 8u) != 0u)
		d6 = 0x7FFFu;
	mem_write16(a4, d6);
}

void func_00B6E8(uint32_t *p_a4, uint32_t *p_extend)
{
	uint32_t extend = *p_extend;
	uint32_t carry = 0;
	uint16_t d7 = 0;

	d7 = unk_105D0A;
	carry = d7 >> 15;
	extend = carry;
	*p_a4 = TABLE32(data_00b710, (uint32_t)(int16_t)((uint32_t)unk_105D06 << 2)) + (int16_t)((uint32_t)unk_105D08 << 5) + (int16_t)((uint32_t)d7 << 1);
	*p_extend = extend;
}

void unreached_00b720(void)
{
	uint32_t extend = 0;
	uint8_t d0_2 = 0;
	uint16_t d0 = 0;
	uint32_t a4 = 0, a6 = 0, d6 = 0, ignored = 0, ignored_2 = 0;

	a6 = text_00b842_ADDRESS;
	func_008D06(&ignored, &ignored_2, &a6, &extend);
	if (unk_105D02 != 0u || (unk_104176 & 7u) != 0u)
	{
		a6 = TABLE32(text_table_00b876, (uint32_t)(int16_t)((uint32_t)unk_105D06 << 2));
		func_008D06(&ignored, &ignored_2, &a6, &extend);
	}
	if (unk_105D02 != 1u || (unk_104176 & 7u) != 0u)
	{
		d0 = unk_105D08;
		a4 = data_00b8b2;
		extend = func_009970(d0, a4);
	}
	if (unk_105D02 != 2u || (unk_104176 & 7u) != 0u)
	{
		d0_2 = (uint8_t)unk_105D0A;
		a4 = data_00b8b6;
		extend = func_009978(d0_2, a4, extend);
	}
	if (unk_105D02 != 3u || (unk_104176 & 7u) != 0u)
	{
		d0 = unk_105D0C;
		a4 = data_00b8ba;
		extend = func_009970(d0, a4);
	}
	if (unk_105D02 != 4u || (unk_104176 & 7u) != 0u)
	{
		d0 = unk_105D0E;
		a4 = data_00b8be;
		extend = func_009970(d0, a4);
	}
	if (unk_105D02 != 5u || (unk_104176 & 7u) != 0u)
	{
		d0 = unk_105D10;
		a4 = data_00b8c2;
		extend = func_009970(d0, a4);
	}
	if (unk_105D06 == 1u)
	{
		a4 = data_00b8c6;
		d6 = (uint8_t)((uint32_t)unk_105D08 << 5);
		a6 = 0xB8CAu;
		func_008D0A(&d6, &a4, &a6, &extend);
	}
}

void unreached_00b8d0(void)
{
	uint16_t count = 0;
	uint16_t t1 = 0;

	count = 0xFFu;
	do
	{
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	if (unk_105D3C == 0u)
		unk_105D3C = 1u;
	switch ((uint32_t)(int16_t)((uint32_t)unk_105D22 << 2))
	{
	case 0:
		func_00B92C();
		return;
	case 4:
		func_00B9D8();
		return;
	case 8:
		func_00BA48();
		return;
	case 12:
		func_00BAB0();
		return;
	case 16:
		func_00BB3E();
		return;
	case 20:
		func_00BBA6();
		return;
	case 24:
		func_00BC0E();
		return;
	case 28:
		func_00BC76();
		return;
	case 32:
		func_00BCDE();
		return;
	case 36:
		func_00BD46();
		return;
	case 40:
		func_00BDAE();
		return;
	}
}

void func_00B92C(void)
{
	uint32_t extend = 0;
	uint32_t a6 = 0, d3 = 0;

	if (unk_105D26 == 0u)
	{
		extend = func_00BFA6();
		unk_105D26++;
	}
	a6 = colour_editor_keys_00b94a_ADDRESS;
	func_00BE20(&d3, &a6, &extend);
	switch (a6)
	{
	case func_00B95E_ADDRESS:
		func_00B95E();
		return;
	case func_00B96A_ADDRESS:
		func_00B96A((uint8_t)d3);
		return;
	case func_00B98C_ADDRESS:
		func_00B98C((uint8_t)d3);
		return;
	case func_00B9AE_ADDRESS:
		func_00B9AE();
		return;
	case func_00B9C2_ADDRESS:
		func_00B9C2();
		return;
	}
}

void func_00B95E(void)
{
	uint32_t extend = 0;

	extend = func_00BF0A();
	extend = func_00BFB4(extend);
	func_00C004(extend);
}

void func_00B96A(uint8_t d3)
{
	uint32_t extend = 0;

	extend = func_00BFE2();
	unk_105D28 = (unk_105D28 + d3) & 0x7Fu;
	extend = func_00BF0A();
	extend = func_00BFA6();
	func_00C004(extend);
}

void func_00B98C(uint8_t d3)
{
	uint32_t extend = 0;

	extend = func_00BFE2();
	unk_105D28 = (unk_105D28 - d3) & 0x7Fu;
	extend = func_00BF0A();
	extend = func_00BFA6();
	func_00C004(extend);
}

void func_00B9AE(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	extend = func_00BFE2();
	t1 = unk_105D22;
	carry = (uint16_t)(t1 + 1u) < t1;
	extend = carry;
	unk_105D22 = t1 + 1u;
	unk_105D26 = 0u;
	func_00C004(extend);
}

void func_00B9C2(void)
{
	uint32_t extend = 0;

	extend = func_00BFE2();
	unk_105D22 = 0xAu;
	unk_105D26 = 0u;
	func_00C004(extend);
}

void func_00B9D8(void)
{
	uint32_t extend = 0;
	uint32_t a6 = 0, d3 = 0;

	a6 = colour_editor_keys_00b9e4_ADDRESS;
	func_00BE20(&d3, &a6, &extend);
	switch (a6)
	{
	case func_00B9F8_ADDRESS:
		func_00B9F8();
		return;
	case func_00BA00_ADDRESS:
		func_00BA00((uint8_t)d3);
		return;
	case func_00BA1A_ADDRESS:
		func_00BA1A((uint8_t)d3);
		return;
	case func_00BA34_ADDRESS:
		func_00BA34();
		return;
	case func_00BA3E_ADDRESS:
		func_00BA3E();
		return;
	}
}

void func_00B9F8(void)
{
	uint32_t extend = 0;

	extend = func_00BF0A();
	func_00C004(extend);
}

void func_00BA00(uint8_t d3)
{
	uint32_t extend = 0;

	unk_105D2A = (unk_105D2A + d3) & 0x7Fu;
	extend = func_00BF58();
	func_00C004(extend);
}

void func_00BA1A(uint8_t d3)
{
	uint32_t extend = 0;

	unk_105D2A = (unk_105D2A - d3) & 0x7Fu;
	extend = func_00BF58();
	func_00C004(extend);
}

void func_00BA34(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = (uint16_t)(t1 + 1u) < t1;
	extend = carry;
	unk_105D22 = t1 + 1u;
	func_00C004(extend);
}

void func_00BA3E(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = t1 == 0u;
	extend = carry;
	unk_105D22 = t1 - 1u;
	func_00C004(extend);
}

void func_00BA48(void)
{
	uint32_t extend = 0;
	uint32_t a6 = 0, d3 = 0;

	a6 = colour_editor_keys_00ba54_ADDRESS;
	func_00BE20(&d3, &a6, &extend);
	switch (a6)
	{
	case func_00B9F8_ADDRESS:
		func_00B9F8();
		return;
	case func_00BA68_ADDRESS:
		func_00BA68((uint8_t)d3);
		return;
	case func_00BA82_ADDRESS:
		func_00BA82((uint8_t)d3);
		return;
	case func_00BA9C_ADDRESS:
		func_00BA9C();
		return;
	case func_00BAA6_ADDRESS:
		func_00BAA6();
		return;
	}
}

void func_00BA68(uint8_t d3)
{
	uint32_t extend = 0;

	unk_105D2C = (unk_105D2C + d3) & 0xFFu;
	extend = func_00BF58();
	func_00C004(extend);
}

void func_00BA82(uint8_t d3)
{
	uint32_t extend = 0;

	unk_105D2C = (unk_105D2C - d3) & 0xFFu;
	extend = func_00BF58();
	func_00C004(extend);
}

void func_00BA9C(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = (uint16_t)(t1 + 1u) < t1;
	extend = carry;
	unk_105D22 = t1 + 1u;
	func_00C004(extend);
}

void func_00BAA6(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = t1 == 0u;
	extend = carry;
	unk_105D22 = t1 - 1u;
	func_00C004(extend);
}

void func_00BAB0(void)
{
	uint32_t extend = 0;
	uint16_t d3_2 = 0;
	uint32_t a6 = 0, d3 = 0;

	a6 = colour_editor_keys_00bace_ADDRESS;
	func_00BE20(&d3, &a6, &extend);
	if ((uint16_t)d3 == 1u)
		d3_2 = unk_105D3C;
	else
		d3_2 = 0x100u;
	switch (a6)
	{
	case func_00BAE2_ADDRESS:
		func_00BAE2();
		return;
	case func_00BAEA_ADDRESS:
		func_00BAEA(d3_2);
		return;
	case func_00BB0A_ADDRESS:
		func_00BB0A(d3_2);
		return;
	case func_00BB2A_ADDRESS:
		func_00BB2A();
		return;
	case func_00BB34_ADDRESS:
		func_00BB34();
		return;
	}
}

void func_00BAE2(void)
{
	uint32_t extend = 0;

	extend = func_00BF0A();
	func_00C004(extend);
}

void func_00BAEA(uint16_t d3)
{
	uint32_t extend = 0;

	unk_105D2E = (unk_105D2E & (0u - unk_105D3C)) + d3;
	extend = func_00BF58();
	func_00C004(extend);
}

void func_00BB0A(uint16_t d3)
{
	uint32_t extend = 0;

	unk_105D2E = (unk_105D2E & (0u - unk_105D3C)) - d3;
	extend = func_00BF58();
	func_00C004(extend);
}

void func_00BB2A(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = (uint16_t)(t1 + 1u) < t1;
	extend = carry;
	unk_105D22 = t1 + 1u;
	func_00C004(extend);
}

void func_00BB34(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = t1 == 0u;
	extend = carry;
	unk_105D22 = t1 - 1u;
	func_00C004(extend);
}

void func_00BB3E(void)
{
	uint32_t extend = 0;
	uint32_t a6 = 0, d3 = 0;

	a6 = colour_editor_keys_00bb4a_ADDRESS;
	func_00BE20(&d3, &a6, &extend);
	switch (a6)
	{
	case func_00B9F8_ADDRESS:
		func_00B9F8();
		return;
	case func_00BB5E_ADDRESS:
		func_00BB5E((uint8_t)d3);
		return;
	case func_00BB78_ADDRESS:
		func_00BB78((uint8_t)d3);
		return;
	case func_00BB92_ADDRESS:
		func_00BB92();
		return;
	case func_00BB9C_ADDRESS:
		func_00BB9C();
		return;
	}
}

void func_00BB5E(uint8_t d3)
{
	uint32_t extend = 0;

	unk_105D30 = (unk_105D30 + d3) & 0xFFu;
	extend = func_00BF58();
	func_00C004(extend);
}

void func_00BB78(uint8_t d3)
{
	uint32_t extend = 0;

	unk_105D30 = (unk_105D30 - d3) & 0xFFu;
	extend = func_00BF58();
	func_00C004(extend);
}

void func_00BB92(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = (uint16_t)(t1 + 1u) < t1;
	extend = carry;
	unk_105D22 = t1 + 1u;
	func_00C004(extend);
}

void func_00BB9C(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = t1 == 0u;
	extend = carry;
	unk_105D22 = t1 - 1u;
	func_00C004(extend);
}

void func_00BBA6(void)
{
	uint32_t extend = 0;
	uint32_t a6 = 0, d3 = 0;

	a6 = colour_editor_keys_00bbb2_ADDRESS;
	func_00BE20(&d3, &a6, &extend);
	switch (a6)
	{
	case func_00B9F8_ADDRESS:
		func_00B9F8();
		return;
	case func_00BBC6_ADDRESS:
		func_00BBC6((uint16_t)d3);
		return;
	case func_00BBE0_ADDRESS:
		func_00BBE0((uint16_t)d3);
		return;
	case func_00BBFA_ADDRESS:
		func_00BBFA();
		return;
	case func_00BC04_ADDRESS:
		func_00BC04();
		return;
	}
}

void func_00BBC6(uint16_t d3)
{
	uint32_t extend = 0;

	unk_105D32 = (unk_105D32 + d3) & 0x3FFu;
	extend = func_00BF58();
	func_00C004(extend);
}

void func_00BBE0(uint16_t d3)
{
	uint32_t extend = 0;

	unk_105D32 = (unk_105D32 - d3) & 0x3FFu;
	extend = func_00BF58();
	func_00C004(extend);
}

void func_00BBFA(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = (uint16_t)(t1 + 1u) < t1;
	extend = carry;
	unk_105D22 = t1 + 1u;
	func_00C004(extend);
}

void func_00BC04(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = t1 == 0u;
	extend = carry;
	unk_105D22 = t1 - 1u;
	func_00C004(extend);
}

void func_00BC0E(void)
{
	uint32_t extend = 0;
	uint32_t a6 = 0, d3 = 0;

	a6 = colour_editor_keys_00bc1a_ADDRESS;
	func_00BE20(&d3, &a6, &extend);
	switch (a6)
	{
	case func_00B9F8_ADDRESS:
		func_00B9F8();
		return;
	case func_00BC2E_ADDRESS:
		func_00BC2E((uint16_t)d3);
		return;
	case func_00BC48_ADDRESS:
		func_00BC48((uint16_t)d3);
		return;
	case func_00BC62_ADDRESS:
		func_00BC62();
		return;
	case func_00BC6C_ADDRESS:
		func_00BC6C();
		return;
	}
}

void func_00BC2E(uint16_t d3)
{
	uint32_t extend = 0;

	unk_105D34 = (unk_105D34 + d3) & 0x3FFu;
	extend = func_00BF58();
	func_00C004(extend);
}

void func_00BC48(uint16_t d3)
{
	uint32_t extend = 0;

	unk_105D34 = (unk_105D34 - d3) & 0x3FFu;
	extend = func_00BF58();
	func_00C004(extend);
}

void func_00BC62(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = (uint16_t)(t1 + 1u) < t1;
	extend = carry;
	unk_105D22 = t1 + 1u;
	func_00C004(extend);
}

void func_00BC6C(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = t1 == 0u;
	extend = carry;
	unk_105D22 = t1 - 1u;
	func_00C004(extend);
}

void func_00BC76(void)
{
	uint32_t extend = 0;
	uint32_t a6 = 0, d3 = 0;

	a6 = colour_editor_keys_00bc82_ADDRESS;
	func_00BE20(&d3, &a6, &extend);
	switch (a6)
	{
	case func_00B9F8_ADDRESS:
		func_00B9F8();
		return;
	case func_00BC96_ADDRESS:
		func_00BC96((uint16_t)d3);
		return;
	case func_00BCB0_ADDRESS:
		func_00BCB0((uint16_t)d3);
		return;
	case func_00BCCA_ADDRESS:
		func_00BCCA();
		return;
	case func_00BCD4_ADDRESS:
		func_00BCD4();
		return;
	}
}

void func_00BC96(uint16_t d3)
{
	uint32_t extend = 0;

	unk_105D36 = (unk_105D36 + d3) & 0x1FFu;
	extend = func_00BF58();
	func_00C004(extend);
}

void func_00BCB0(uint16_t d3)
{
	uint32_t extend = 0;

	unk_105D36 = (unk_105D36 - d3) & 0x1FFu;
	extend = func_00BF58();
	func_00C004(extend);
}

void func_00BCCA(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = (uint16_t)(t1 + 1u) < t1;
	extend = carry;
	unk_105D22 = t1 + 1u;
	func_00C004(extend);
}

void func_00BCD4(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = t1 == 0u;
	extend = carry;
	unk_105D22 = t1 - 1u;
	func_00C004(extend);
}

void func_00BCDE(void)
{
	uint32_t extend = 0;
	uint32_t a6 = 0, d3 = 0;

	a6 = colour_editor_keys_00bcea_ADDRESS;
	func_00BE20(&d3, &a6, &extend);
	switch (a6)
	{
	case func_00B9F8_ADDRESS:
		func_00B9F8();
		return;
	case func_00BCFE_ADDRESS:
		func_00BCFE((uint16_t)d3);
		return;
	case func_00BD18_ADDRESS:
		func_00BD18((uint16_t)d3);
		return;
	case func_00BD32_ADDRESS:
		func_00BD32();
		return;
	case func_00BD3C_ADDRESS:
		func_00BD3C();
		return;
	}
}

void func_00BCFE(uint16_t d3)
{
	uint32_t extend = 0;

	unk_105D38 = (unk_105D38 + d3) & 0x1FFu;
	extend = func_00BF58();
	func_00C004(extend);
}

void func_00BD18(uint16_t d3)
{
	uint32_t extend = 0;

	unk_105D38 = (unk_105D38 - d3) & 0x1FFu;
	extend = func_00BF58();
	func_00C004(extend);
}

void func_00BD32(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = (uint16_t)(t1 + 1u) < t1;
	extend = carry;
	unk_105D22 = t1 + 1u;
	func_00C004(extend);
}

void func_00BD3C(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = t1 == 0u;
	extend = carry;
	unk_105D22 = t1 - 1u;
	func_00C004(extend);
}

void func_00BD46(void)
{
	uint32_t extend = 0;
	uint32_t a6 = 0, d3 = 0;

	a6 = colour_editor_keys_00bd52_ADDRESS;
	func_00BE20(&d3, &a6, &extend);
	switch (a6)
	{
	case func_00B9F8_ADDRESS:
		func_00B9F8();
		return;
	case func_00BD66_ADDRESS:
		func_00BD66((uint8_t)d3);
		return;
	case func_00BD80_ADDRESS:
		func_00BD80((uint8_t)d3);
		return;
	case func_00BD9A_ADDRESS:
		func_00BD9A();
		return;
	case func_00BDA4_ADDRESS:
		func_00BDA4();
		return;
	}
}

void func_00BD66(uint8_t d3)
{
	uint32_t extend = 0;

	unk_105D3A = (unk_105D3A + d3) & 3u;
	extend = func_00BF58();
	func_00C004(extend);
}

void func_00BD80(uint8_t d3)
{
	uint32_t extend = 0;

	unk_105D3A = (unk_105D3A - d3) & 3u;
	extend = func_00BF58();
	func_00C004(extend);
}

void func_00BD9A(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = (uint16_t)(t1 + 1u) < t1;
	extend = carry;
	unk_105D22 = t1 + 1u;
	func_00C004(extend);
}

void func_00BDA4(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = t1 == 0u;
	extend = carry;
	unk_105D22 = t1 - 1u;
	func_00C004(extend);
}

void func_00BDAE(void)
{
	uint32_t extend = 0;
	uint32_t a6 = 0, d3 = 0;

	a6 = colour_editor_keys_00bdba_ADDRESS;
	func_00BE20(&d3, &a6, &extend);
	switch (a6)
	{
	case func_00B9F8_ADDRESS:
		func_00B9F8();
		return;
	case func_00BDCE_ADDRESS:
		func_00BDCE((uint8_t)d3);
		return;
	case func_00BDEC_ADDRESS:
		func_00BDEC((uint8_t)d3);
		return;
	case func_00BE0C_ADDRESS:
		func_00BE0C(extend);
		return;
	case func_00BE16_ADDRESS:
		func_00BE16();
		return;
	}
}

void func_00BDCE(uint8_t d3)
{
	uint32_t extend = 0;
	uint16_t d7 = 0;
	uint16_t t1 = 0;

	t1 = (unk_105D3C + d3) & 0xFFu;
	d7 = t1;
	if (t1 == 0u)
		d7 = 1u;
	unk_105D3C = d7;
	extend = func_00BF58();
	func_00C004(extend);
}

void func_00BDEC(uint8_t d3)
{
	uint32_t extend = 0;
	uint16_t d7 = 0;
	uint16_t t1 = 0;

	t1 = (unk_105D3C - d3) & 0xFFu;
	d7 = t1;
	if (t1 == 0u)
		d7 = 0xFFu;
	unk_105D3C = d7;
	extend = func_00BF58();
	func_00C004(extend);
}

void func_00BE0C(uint32_t extend)
{
	unk_105D22 = 0u;
	func_00C004(extend);
}

void func_00BE16(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = t1 == 0u;
	extend = carry;
	unk_105D22 = t1 - 1u;
	func_00C004(extend);
}

void func_00BE20(uint32_t *p_d3, uint32_t *p_a6, uint32_t *p_extend)
{
	uint32_t extend = *p_extend;
	uint32_t carry = 0;
	uint16_t d7 = 0;
	uint32_t d4 = 0;

	unk_105D40 = 0u;
	*p_d3 = 1u;
	d4 = 0u;
	func_00BE38(p_d3, &d4);
	d7 = (uint16_t)d4;
	carry = d7 >> 14;
	extend = carry;
	*p_a6 = mem_read32(*p_a6 + (uint16_t)((uint32_t)d7 << 2));
	*p_extend = extend;
}

void func_00BE38(uint32_t *p_d3, uint32_t *p_d4)
{
	uint16_t d3 = (uint16_t)*p_d3;
	uint16_t d4 = (uint16_t)*p_d4;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	if ((unk_104058 & 0x10u) != 0u)
		d3 = 0x10u;
	if ((unk_104058 & 0x20u) != 0u)
		unk_105D40 = 1u;
	if ((unk_104058 & 4u) != 0u)
	{
		if ((unk_10405C & 4u) == 0u)
		{
			d4 = 1u;
			unk_105D24 = 0xAu;
		}
		else
		{
			t1 = unk_105D24;
			unk_105D24 = t1 - 1u;
			if (t1 == 1u)
			{
				d4 = 1u;
				unk_105D24 = 0xAu;
			}
		}
	}
	else if ((unk_104058 & 8u) != 0u)
	{
		if ((unk_10405C & 8u) == 0u)
		{
			d4 = 2u;
			unk_105D24 = 0xAu;
		}
		else
		{
			t2 = unk_105D24;
			unk_105D24 = t2 - 1u;
			if (t2 == 1u)
			{
				d4 = 2u;
				unk_105D24 = 0xAu;
			}
		}
	}
	else if ((unk_104058 & 2u) != 0u)
	{
		if ((unk_10405C & 2u) == 0u)
		{
			d4 = 3u;
			unk_105D24 = 0xCu;
		}
		else
		{
			t3 = unk_105D24;
			unk_105D24 = t3 - 1u;
			if (t3 == 1u)
			{
				d4 = 3u;
				unk_105D24 = 0xCu;
			}
		}
	}
	else if ((unk_104058 & 1u) != 0u)
	{
		if ((unk_10405C & 1u) == 0u)
		{
			d4 = 4u;
			unk_105D24 = 0xCu;
		}
		else
		{
			t4 = unk_105D24;
			unk_105D24 = t4 - 1u;
			if (t4 == 1u)
			{
				d4 = 4u;
				unk_105D24 = 0xCu;
			}
		}
	}
	*p_d3 = (*p_d3 & 0xFFFF0000u) | d3;
	*p_d4 = (*p_d4 & 0xFFFF0000u) | d4;
}

uint32_t func_00BF0A(void)
{
	uint32_t extend = 0;
	uint32_t a4 = 0;

	func_00BFF0(&a4, &extend);
	unk_105D2A = (unk_105D2A & 0xFF00u) | (io_read8(a4 + 1u) & 0xFFu);
	unk_105D2C = (unk_105D2C & 0xFF00u) | (io_read8(a4) & 0xFFu);
	unk_105D2E = io_read16(a4 + 4u);
	unk_105D30 = (unk_105D30 & 0xFF00u) | (io_read8(a4 + 0x19u) & 0xFFu);
	unk_105D32 = io_read16(a4 + 0xCu);
	unk_105D34 = io_read16(a4 + 8u);
	unk_105D36 = io_read16(a4 + 0x10u);
	unk_105D38 = io_read16(a4 + 0x14u);
	unk_105D3A = (unk_105D3A & 0xFF00u) | (io_read8(a4 + 0x18u) & 0xFFu);
	return extend;
}

uint32_t func_00BF58(void)
{
	uint32_t extend = 0;
	uint32_t a4 = 0;

	func_00BFF0(&a4, &extend);
	io_write8(a4 + 1u, (uint8_t)unk_105D2A);
	io_write8(a4, (uint8_t)unk_105D2C);
	io_write16(a4 + 4u, unk_105D2E);
	io_write8(a4 + 0x19u, (uint8_t)unk_105D30);
	io_write16(a4 + 0xCu, unk_105D32);
	io_write16(a4 + 8u, unk_105D34);
	io_write16(a4 + 0x10u, unk_105D36);
	io_write16(a4 + 0x14u, unk_105D38);
	io_write8(a4 + 0x18u, (uint8_t)unk_105D3A);
	return extend;
}

uint32_t func_00BFA6(void)
{
	uint32_t extend = 0;
	uint32_t a4 = 0;

	func_00BFF0(&a4, &extend);
	unk_105D3E = io_read8(a4);
	return extend;
}

uint32_t func_00BFB4(uint32_t extend)
{
	uint32_t a4 = 0;

	if ((unk_105D3E & 0x80u) == 0u)
		return extend;
	if (unk_105D40 == 0u)
		return func_00BFE2();
	func_00BFF0(&a4, &extend);
	io_write8(a4, io_read8(a4) & 0x7Fu);
	if ((unk_104176 & 1u) != 0u)
		io_write8(a4, io_read8(a4) | 0x80u);
	return extend;
}

uint32_t func_00BFE2(void)
{
	uint32_t extend = 0;
	uint32_t a4 = 0;

	func_00BFF0(&a4, &extend);
	io_write8(a4, unk_105D3E);
	return extend;
}

void func_00BFF0(uint32_t *p_a4, uint32_t *p_extend)
{
	uint32_t extend = *p_extend;
	uint32_t carry = 0;
	uint32_t d7 = 0;

	d7 = unk_105D28;
	carry = (d7 >> 9) & 1u;
	extend = carry;
	d7 = (uint16_t)(d7 << 7);
	*p_a4 = 0x180000u + d7;
	*p_extend = extend;
}

void func_00C004(uint32_t extend)
{
	uint8_t d0_2 = 0;
	uint16_t d0 = 0;
	uint32_t a4 = 0, a6 = 0, ignored = 0, ignored_2 = 0;

	a6 = text_00c1c8_ADDRESS;
	func_008D06(&ignored, &ignored_2, &a6, &extend);
	if (unk_105D22 != 0u || (unk_104176 & 7u) != 0u)
	{
		d0 = unk_105D28;
		a4 = data_00c2b8;
		extend = func_009970(d0, a4);
	}
	if (unk_105D22 != 1u || (unk_104176 & 7u) != 0u)
	{
		d0 = unk_105D2A;
		a4 = data_00c2bc;
		extend = func_009970(d0, a4);
	}
	if (unk_105D22 != 2u || (unk_104176 & 7u) != 0u)
	{
		d0 = unk_105D2C;
		a4 = data_00c2c0;
		extend = func_009970(d0, a4);
	}
	if (unk_105D22 != 3u || (unk_104176 & 7u) != 0u)
	{
		d0 = unk_105D2E;
		a4 = data_00c2c4;
		func_009960(d0, a4, extend);
	}
	if (unk_105D22 != 4u || (unk_104176 & 7u) != 0u)
	{
		d0 = unk_105D30;
		a4 = data_00c2c8;
		extend = func_009970(d0, a4);
	}
	if (unk_105D22 != 5u || (unk_104176 & 7u) != 0u)
	{
		d0 = unk_105D32;
		a4 = data_00c2cc;
		func_009968(d0, a4);
	}
	if (unk_105D22 != 6u || (unk_104176 & 7u) != 0u)
	{
		d0 = unk_105D34;
		a4 = data_00c2d0;
		func_009968(d0, a4);
	}
	if (unk_105D22 != 7u || (unk_104176 & 7u) != 0u)
	{
		d0 = unk_105D36;
		a4 = data_00c2d4;
		func_009968(d0, a4);
	}
	if (unk_105D22 != 8u || (unk_104176 & 7u) != 0u)
	{
		d0 = unk_105D38;
		a4 = data_00c2d8;
		func_009968(d0, a4);
	}
	if (unk_105D22 != 9u || (unk_104176 & 7u) != 0u)
	{
		d0_2 = (uint8_t)unk_105D3A;
		a4 = data_00c2dc;
		extend = func_009978(d0_2, a4, extend);
	}
	if (unk_105D22 != 0xAu || (unk_104176 & 7u) != 0u)
	{
		d0 = unk_105D3C;
		a4 = data_00c2e0;
		extend = func_009970(d0, a4);
	}
}

void func_00C2E4(uint32_t d0, uint32_t a5, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a6)
{
	uint32_t count = 0, d5 = 0, ignored = 0;

	*p_a4 = TILE_RAM + 0x118u;
	*p_d3 = 0u;
	count = 7u;
	*p_d2 = 9u;
	func_00C3F4(d0, (uint16_t)*p_d2, (uint8_t)*p_d3, a5, &count, &d5, p_d6, &ignored, p_a1, p_a2, p_a4, p_a6);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_00C2F0(uint32_t d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint8_t d3 = 0;
	uint32_t count = 0, d5 = 0, ignored = 0;

	*p_a4 = TILE_RAM + 0x1118u;
	*p_a1 = 0x10688Cu;
	d3 = unk_106008 & 2u;
	*p_a5 = unk_10603A;
	count = 7u;
	*p_d2 = 9u;
	func_00C3F4(d0, (uint16_t)*p_d2, d3, *p_a5, &count, &d5, p_d6, &ignored, p_a1, p_a2, p_a4, p_a6);
	*p_d3 = (*p_d3 & 0xFFFFFF00u) | d3;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_00C310(uint32_t d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint8_t d3 = 0;
	uint32_t count = 0, d5 = 0, ignored = 0;

	*p_a4 = TILE_RAM + 0x2118u;
	*p_a1 = 0x10688Cu;
	d3 = unk_106008 & 0x20u;
	*p_a5 = unk_10603E;
	count = 7u;
	*p_d2 = 9u;
	func_00C3F4(d0, (uint16_t)*p_d2, d3, *p_a5, &count, &d5, p_d6, &ignored, p_a1, p_a2, p_a4, p_a6);
	*p_d3 = (*p_d3 & 0xFFFFFF00u) | d3;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_00C330(uint32_t d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint8_t d3 = 0;
	uint32_t count = 0, d5 = 0, ignored = 0;

	*p_a4 = TILE_RAM + 0x1000u;
	*p_a1 = 0x106800u;
	d3 = unk_106008 & 2u;
	*p_a5 = unk_10603A;
	count = 7u;
	*p_d2 = 0xFu;
	func_00C3F4(d0, (uint16_t)*p_d2, d3, *p_a5, &count, &d5, p_d6, &ignored, p_a1, p_a2, p_a4, p_a6);
	*p_d3 = (*p_d3 & 0xFFFFFF00u) | d3;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_00C350(uint32_t d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint8_t d3 = 0;
	uint32_t count = 0, d5 = 0, ignored = 0;

	*p_a4 = TILE_RAM + 0x2000u;
	*p_a1 = 0x106800u;
	d3 = unk_106008 & 0x20u;
	*p_a5 = unk_10603E;
	count = 7u;
	*p_d2 = 0xFu;
	func_00C3F4(d0, (uint16_t)*p_d2, d3, *p_a5, &count, &d5, p_d6, &ignored, p_a1, p_a2, p_a4, p_a6);
	*p_d3 = (*p_d3 & 0xFFFFFF00u) | d3;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_00C370(uint32_t a6, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2)
{
	uint32_t a4 = 0, a5 = 0, d1 = 0, d2 = 0, d5 = 0, ignored = 0;

	a4 = mem_read32(a6);
	a6 += 4u;
	*p_d0 = mem_read32(a6);
	a6 += 4u;
	a5 = mem_read32(a6);
	*p_d3 = 0u;
	a6 += 4u;
	d2 = mem_read8(a6);
	a6++;
	d1 = mem_read8(a6);
	d1 = (uint8_t)(d1 - 1u);
	d2 = (uint8_t)(d2 - 1u);
	a6++;
	func_00C3F4(*p_d0, (uint16_t)d2, (uint8_t)*p_d3, a5, &d1, &d5, p_d6, &ignored, p_a1, p_a2, &a4, &a6);
	*p_d2 = d2;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_00C37A(uint32_t d7, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t ignored = 0;

	*p_d3 = 2u;
	*p_d5 = *p_d5 & 1u;
	func_00C38C((uint8_t)*p_d3, p_d0, p_d1, p_d2, p_d5, p_d6, &d7, p_a1, &ignored, p_a5, p_a6);
}

void func_00C382(uint32_t a6, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d7 = *p_d7;

	*p_d3 = 0xFFFFFF81u;
	*p_d5 = 0u;
	func_00C38C((uint8_t)*p_d3, p_d0, p_d1, p_d2, p_d5, p_d6, &d7, p_a1, p_a2, p_a5, &a6);
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
}

void func_00C388(uint32_t d6, uint32_t d7, uint32_t a6)
{
	uint8_t d3 = 0;
	uint32_t d5 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	d3 = 1u;
	d5 = 0u;
	func_00C38C(d3, &ignored, &ignored_2, &ignored_3, &d5, &d6, &d7, &ignored_4, &ignored_5, &ignored_6, &a6);
}

void func_00C38C(uint8_t d3, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d5 = *p_d5;
	uint16_t d6 = (uint16_t)*p_d6;
	uint8_t d7 = (uint8_t)*p_d7;
	uint32_t a6 = *p_a6;
	uint32_t a4 = 0, a5 = 0, d1 = 0, d2 = 0, d6_2 = 0, d7_2 = 0, ignored = 0;

	d5 = d5 * 0x14u;
	a5 = data_00c3aa_ADDRESS + d5;
	*p_a1 = DATA32(a5);
	a5 += 4u;
	*p_a2 = DATA32(a5);
	a5 += 4u;
	a4 = DATA32(a5);
	a5 += 4u;
	func_00C4CC(d6, d7, *p_a2, &ignored, p_a1, &a4);
	*p_d0 = DATA32(a5);
	a5 = mem_read32(DATA32(a5 + 4u));
	d2 = mem_read8(a6);
	a6++;
	d1 = mem_read8(a6);
	d1 = (uint8_t)(d1 - 1u);
	d2 = (uint8_t)(d2 - 1u);
	a6++;
	func_00C3F4(*p_d0, (uint16_t)d2, d3, a5, &d1, &d5, &d6_2, &d7_2, p_a1, p_a2, &a4, &a6);
	*p_d1 = d1;
	*p_d2 = d2;
	*p_d5 = d5;
	*p_d6 = d6_2;
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7_2 & 0xFFFFu);
	*p_a5 = a5;
	*p_a6 = a6;
}

void func_00C3D2(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t a6 = *p_a6;
	uint16_t d3 = 0;
	uint32_t d1 = 0, d2 = 0, d5 = 0, ignored = 0;

	*p_a4 = mem_read32(a6);
	a6 += 4u;
	*p_d0 = mem_read32(a6);
	a6 += 4u;
	*p_a1 = mem_read32(a6);
	a6 += 4u;
	*p_a5 = mem_read32(a6);
	a6 += 4u;
	d3 = mem_read16(a6);
	a6 += 2u;
	d2 = mem_read8(a6);
	a6++;
	d1 = mem_read8(a6);
	d1 = (uint8_t)(d1 - 1u);
	d2 = (uint8_t)(d2 - 1u);
	a6++;
	func_00C3F4(*p_d0, (uint16_t)d2, (uint8_t)d3, *p_a5, &d1, &d5, p_d6, &ignored, p_a1, p_a2, p_a4, &a6);
	*p_d2 = d2;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | d3;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_a6 = a6;
}

void func_00C3F4(uint32_t d0, uint16_t d2, uint8_t d3, uint32_t a5, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a6)
{
	uint16_t count = (uint16_t)*p_count;
	uint32_t a1 = *p_a1;
	uint32_t a2 = *p_a2;
	uint32_t a4 = *p_a4;
	uint8_t d7 = 0;
	uint16_t count_2 = 0, count_3 = 0, d7_2 = 0;
	uint32_t d6 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0;
	uint16_t t13 = 0, t14 = 0, t15 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0;

	do
	{
		count_2 = (uint16_t)d2;
		stack_8 = a1;
		stack = a4;
		do
		{
			func_00C49A(d3, &d6, &a2, p_a6);
			stack_C = a5;
			a5 += (int16_t)(d6 << 5);
			count_3 = 3u;
			do
			{
				if ((d3 & 0x80u) == 0u)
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
					a5++;
				}
				if ((d3 & 1u) != 0u)
				{
					t9 = a1;
					a1++;
					mem_write8(t9, mem_read8(a2));
					a2++;
					t10 = a1;
					a1++;
					mem_write8(t10, mem_read8(a2));
					a2++;
					t11 = a1;
					a1++;
					mem_write8(t11, mem_read8(a2));
					a2++;
					t12 = a1;
					mem_write8(t12, mem_read8(a2));
					a1 += 0x3Du;
					a2++;
				}
				t13 = count_3 - 1u;
				count_3 = t13;
			} while (t13 != 0xFFFFu);
			a5 = stack_C;
			d6 = a4 - 0x200u;
			d7 = (uint8_t)(uint16_t)d6;
			d6 &= ~0x7Fu;
			d6 = (d6 & ~0xFFFFu) | (uint16_t)(d6 + ((d7 + 8u) & 0x7Fu));
			a4 = d6;
			d6 = a1 - 0x100u;
			d7_2 = (uint16_t)d6;
			d6 &= ~0x3Fu;
			d7_2 = (d7_2 + 4u) & 0x3Fu;
			d6 = (d6 & ~0xFFFFu) | (uint16_t)(d6 + d7_2);
			a1 = d6;
			t14 = count_2 - 1u;
			count_2 = t14;
		} while (t14 != 0xFFFFu);
		a1 = stack_8;
		a4 = stack + 0x200u;
		if (d0 <= a4)
			a4 -= 0x1000u;
		a1 += 0x100u;
		if (a1 >= unk_107000_ADDRESS)
			a1 -= 0x800u;
		t15 = count - 1u;
		count = t15;
	} while (t15 != 0xFFFFu);
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_count_2 = (*p_count_2 & 0xFFFF0000u) | count_2;
	*p_d6 = d6;
	*p_d7 = (*p_d7 & 0xFFFF0000u) | d7_2;
	*p_a1 = a1;
	*p_a2 = a2;
	*p_a4 = a4;
}

void func_00C49A(uint8_t d3, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a6)
{
	uint32_t a6 = *p_a6;
	uint32_t d6 = 0;

	d6 = (uint8_t)d3;
	d6 = d6 & 3u;
	if (d6 == 0u)
	{
		d6 = mem_read8(a6);
		a6++;
	}
	else if (d6 == 1u)
	{
		d6 = mem_read16(a6);
		*p_a2 = metatile_attributes_05e1da_ADDRESS + (uint16_t)(((d6 >> 8) & 0xFEu) << 3);
		d6 = d6 & 0x1FFu;
		a6 += 2u;
	}
	else
	{
		d6 = mem_read16(a6);
		a6 += 2u;
	}
	*p_d6 = d6;
	*p_a6 = a6;
}

void func_00C4CC(uint16_t d6, uint16_t d7, uint32_t a2, uint32_t *p_d0, uint32_t *p_a1, uint32_t *p_a4)
{
	uint16_t d0 = 0;

	d0 = (uint16_t)(mem_read16(a2) - 0xF8u);
	d7 = (uint16_t)((((((uint8_t)~d7 - d0) & 0xFFu) << 3) & 0xFF00u) + 0x80u + ((((d6 + (mem_read16(*p_a1) - 0x160u)) & 0x1FFu) >> 3) & ~3u));
	*p_a1 = 0x106800u + d7;
	*p_a4 += (uint16_t)((uint32_t)d7 << 1);
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
}

void func_00C506(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a4, uint32_t *p_a6)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t a6 = *p_a6;
	uint16_t d0 = 0, d1 = 0;
	uint32_t d2 = 0;

	*p_a4 = mem_read32(a6);
	*p_d3 = 0xFFFFFFFFu;
	a6 += 4u;
	d2 = mem_read8(a6);
	a6++;
	d1 = mem_read8(a6);
	d0 = (uint16_t)(0u - ((d2 << 1) - 0x80u));
	d1 = (uint8_t)(d1 - 1u);
	d2 = (uint8_t)(d2 - 1u);
	a6++;
	*p_a1 = TABLE32(code_table_00c532, (uint32_t)(int16_t)((uint32_t)(int8_t)mem_read8(a6) << 2));
	a6++;
	switch (*p_a1)
	{
	case func_00C54A_ADDRESS:
		func_00C54A(d0, d1, (uint16_t)d2, p_d3, &d4, &d5, &d6, p_a1, p_a4, &a6);
		break;
	case func_00C56A_ADDRESS:
		func_00C56A();
		break;
	case func_00C57C_ADDRESS:
		func_00C57C(d0, d1, (uint16_t)d2, p_d3, &d4, &d5, &d6, p_a1, p_a4, &a6);
		break;
	case func_00C5AC_ADDRESS:
		func_00C5AC(d0, d1, (uint16_t)d2, p_d3, &d4, &d5, &d6, p_a1, p_a4, &a6);
		break;
	case func_00C5DC_ADDRESS:
		func_00C5DC(d0, d1, (uint16_t)d2, p_d3, &d4, &d5, &d6, p_a1, p_a4, &a6);
		break;
	case func_00C5E2_ADDRESS:
		func_00C5E2(d0, d1, (uint16_t)d2, p_d3, &d4, &d5, &d6, p_a1, p_a4, &a6);
		break;
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_d2 = d2;
	*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
	*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5 & 0xFFu);
	*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
	*p_a6 = a6;
}

void func_00C54A(uint16_t d0, uint16_t count, uint16_t d2, uint32_t *p_count_2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a4, uint32_t *p_a6)
{
	uint32_t count_2 = *p_count_2;
	uint32_t d4 = 0, d5 = 0, d6 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	for (;;)
	{
		d6 = mem_read8(*p_a6);
		(*p_a6)++;
		d4 = mem_read8(*p_a6);
		(*p_a6)++;
		d5 = mem_read8(*p_a6);
		(*p_a6)++;
		if ((int16_t)count_2 < 0)
			count_2 = d2;
		for (;;)
		{
			mem_write8(*p_a4, d4);
			(*p_a4)++;
			mem_write8(*p_a4, d5);
			t1 = d6;
			d6 = (uint8_t)(t1 - 1u);
			(*p_a4)++;
			if (t1 == 1u)
				break;
			t2 = count_2 - 1u;
			count_2 = t2;
			if (t2 != 0xFFFFu)
				continue;
			*p_a4 += (int16_t)d0;
			t3 = count - 1u;
			count = t3;
			if (t3 == 0xFFFFu)
			{
				func_00C56A();
				*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count_2 & 0xFFFFu);
				*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
				*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5 & 0xFFu);
				*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
				return;
			}
			count_2 = d2;
		}
		t4 = count_2;
		count_2 = (uint16_t)(t4 - 1u);
		if (t4 == 0u)
		{
			*p_a4 += (int16_t)d0;
			t5 = count - 1u;
			count = t5;
			if (t5 == 0xFFFFu)
				break;
		}
		*p_a1 = TABLE32(code_table_00c532, (uint32_t)(int16_t)((uint32_t)(int8_t)mem_read8(*p_a6) << 2));
		(*p_a6)++;
		switch (*p_a1)
		{
		case func_00C54A_ADDRESS:
			continue;
		case func_00C56A_ADDRESS:
			func_00C56A();
			*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count_2 & 0xFFFFu);
			*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
			*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5 & 0xFFu);
			*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
			return;
		case func_00C57C_ADDRESS:
			func_00C57C(d0, count, d2, &count_2, &d4, &d5, &d6, p_a1, p_a4, p_a6);
			*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count_2 & 0xFFFFu);
			*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
			*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5 & 0xFFu);
			*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
			return;
		case func_00C5AC_ADDRESS:
			func_00C5AC(d0, count, d2, &count_2, &d4, &d5, &d6, p_a1, p_a4, p_a6);
			*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count_2 & 0xFFFFu);
			*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
			*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5 & 0xFFu);
			*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
			return;
		case func_00C5DC_ADDRESS:
			func_00C5DC(d0, count, d2, &count_2, &d4, &d5, &d6, p_a1, p_a4, p_a6);
			*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count_2 & 0xFFFFu);
			*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
			*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5 & 0xFFu);
			*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
			return;
		case func_00C5E2_ADDRESS:
			func_00C5E2(d0, count, d2, &count_2, &d4, &d5, &d6, p_a1, p_a4, p_a6);
			*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count_2 & 0xFFFFu);
			*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
			*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5 & 0xFFu);
			*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
			return;
		}
	}
	*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count_2 & 0xFFFFu);
	*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
	*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5 & 0xFFu);
	*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
}

void func_00C56A(void)
{
}

void func_00C57C(uint16_t d0, uint16_t count, uint16_t d2, uint32_t *p_count_2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a4, uint32_t *p_a6)
{
	uint32_t count_2 = *p_count_2;
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t d4_2 = 0, d5_2 = 0, d6 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	for (;;)
	{
		d6 = mem_read8(*p_a6);
		(*p_a6)++;
		if ((int16_t)count_2 < 0)
			count_2 = d2;
		for (;;)
		{
			mem_write8(*p_a4, d4);
			(*p_a4)++;
			mem_write8(*p_a4, mem_read8(*p_a6));
			t1 = d6;
			d6 = (uint8_t)(t1 - 1u);
			(*p_a4)++;
			(*p_a6)++;
			if (t1 == 1u)
				break;
			t2 = count_2 - 1u;
			count_2 = t2;
			if (t2 != 0xFFFFu)
				continue;
			*p_a4 += (int16_t)d0;
			t3 = count - 1u;
			count = t3;
			if (t3 == 0xFFFFu)
			{
				*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count_2 & 0xFFFFu);
				*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
				return;
			}
			count_2 = d2;
		}
		t4 = count_2;
		count_2 = (uint16_t)(t4 - 1u);
		if (t4 == 0u)
		{
			*p_a4 += (int16_t)d0;
			t5 = count - 1u;
			count = t5;
			if (t5 == 0xFFFFu)
			{
				*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count_2 & 0xFFFFu);
				*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
				return;
			}
		}
		*p_a1 = TABLE32(code_table_00c532, (uint32_t)(int16_t)((uint32_t)(int8_t)mem_read8(*p_a6) << 2));
		(*p_a6)++;
		switch (*p_a1)
		{
		case func_00C54A_ADDRESS:
			func_00C54A(d0, count, d2, &count_2, &d4_2, &d5_2, &d6, p_a1, p_a4, p_a6);
			*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count_2 & 0xFFFFu);
			*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4_2 & 0xFFu);
			*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5_2 & 0xFFu);
			*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
			return;
		case func_00C56A_ADDRESS:
			func_00C56A();
			*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count_2 & 0xFFFFu);
			*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
			*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5 & 0xFFu);
			*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
			return;
		case func_00C57C_ADDRESS:
			continue;
		case func_00C5AC_ADDRESS:
			func_00C5AC(d0, count, d2, &count_2, &d4, &d5, &d6, p_a1, p_a4, p_a6);
			*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count_2 & 0xFFFFu);
			*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
			*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5 & 0xFFu);
			*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
			return;
		case func_00C5DC_ADDRESS:
			func_00C5DC(d0, count, d2, &count_2, &d4_2, &d5, &d6, p_a1, p_a4, p_a6);
			*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count_2 & 0xFFFFu);
			*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4_2 & 0xFFu);
			*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5 & 0xFFu);
			*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
			return;
		case func_00C5E2_ADDRESS:
			func_00C5E2(d0, count, d2, &count_2, &d4, &d5_2, &d6, p_a1, p_a4, p_a6);
			*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count_2 & 0xFFFFu);
			*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
			*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5_2 & 0xFFu);
			*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
			return;
		}
	}
}

void func_00C5AC(uint16_t d0, uint16_t count, uint16_t d2, uint32_t *p_count_2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a4, uint32_t *p_a6)
{
	uint32_t count_2 = *p_count_2;
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t d4_2 = 0, d5_2 = 0, d6 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	for (;;)
	{
		d6 = mem_read8(*p_a6);
		(*p_a6)++;
		if ((int16_t)count_2 < 0)
			count_2 = d2;
		for (;;)
		{
			mem_write8(*p_a4, mem_read8(*p_a6));
			(*p_a6)++;
			(*p_a4)++;
			mem_write8(*p_a4, mem_read8(*p_a6));
			t1 = d6;
			d6 = (uint8_t)(t1 - 1u);
			(*p_a6)++;
			(*p_a4)++;
			if (t1 == 1u)
				break;
			t2 = count_2 - 1u;
			count_2 = t2;
			if (t2 != 0xFFFFu)
				continue;
			*p_a4 += (int16_t)d0;
			t3 = count - 1u;
			count = t3;
			if (t3 == 0xFFFFu)
			{
				*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count_2 & 0xFFFFu);
				*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
				return;
			}
			count_2 = d2;
		}
		t4 = count_2;
		count_2 = (uint16_t)(t4 - 1u);
		if (t4 == 0u)
		{
			*p_a4 += (int16_t)d0;
			t5 = count - 1u;
			count = t5;
			if (t5 == 0xFFFFu)
			{
				*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count_2 & 0xFFFFu);
				*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
				return;
			}
		}
		*p_a1 = TABLE32(code_table_00c532, (uint32_t)(int16_t)((uint32_t)(int8_t)mem_read8(*p_a6) << 2));
		(*p_a6)++;
		switch (*p_a1)
		{
		case func_00C54A_ADDRESS:
			func_00C54A(d0, count, d2, &count_2, &d4_2, &d5_2, &d6, p_a1, p_a4, p_a6);
			*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count_2 & 0xFFFFu);
			*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4_2 & 0xFFu);
			*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5_2 & 0xFFu);
			*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
			return;
		case func_00C56A_ADDRESS:
			func_00C56A();
			*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count_2 & 0xFFFFu);
			*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
			*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5 & 0xFFu);
			*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
			return;
		case func_00C57C_ADDRESS:
			func_00C57C(d0, count, d2, &count_2, &d4, &d5, &d6, p_a1, p_a4, p_a6);
			*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count_2 & 0xFFFFu);
			*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
			*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5 & 0xFFu);
			*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
			return;
		case func_00C5AC_ADDRESS:
			continue;
		case func_00C5DC_ADDRESS:
			func_00C5DC(d0, count, d2, &count_2, &d4_2, &d5, &d6, p_a1, p_a4, p_a6);
			*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count_2 & 0xFFFFu);
			*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4_2 & 0xFFu);
			*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5 & 0xFFu);
			*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
			return;
		case func_00C5E2_ADDRESS:
			func_00C5E2(d0, count, d2, &count_2, &d4, &d5_2, &d6, p_a1, p_a4, p_a6);
			*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count_2 & 0xFFFFu);
			*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
			*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5_2 & 0xFFu);
			*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
			return;
		}
	}
}

void func_00C5DC(uint16_t d0, uint16_t count, uint16_t d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a4, uint32_t *p_a6)
{
	uint32_t d3 = *p_d3;
	uint32_t d5 = *p_d5;
	uint8_t d6 = (uint8_t)*p_d6;
	uint32_t d4 = 0, d5_2 = 0, d6_2 = 0;

	for (;;)
	{
		d4 = mem_read8(*p_a6);
		(*p_a6)++;
		*p_a1 = TABLE32(code_table_00c532, (uint32_t)(int16_t)((uint32_t)(int8_t)mem_read8(*p_a6) << 2));
		(*p_a6)++;
		switch (*p_a1)
		{
		case func_00C54A_ADDRESS:
			func_00C54A(d0, count, d2, &d3, &d4, &d5_2, &d6_2, p_a1, p_a4, p_a6);
			*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
			*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
			*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5_2 & 0xFFu);
			*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6_2 & 0xFFu);
			return;
		case func_00C56A_ADDRESS:
			func_00C56A();
			*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
			*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
			*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5 & 0xFFu);
			*p_d6 = (*p_d6 & 0xFFFFFF00u) | d6;
			return;
		case func_00C57C_ADDRESS:
			func_00C57C(d0, count, d2, &d3, &d4, &d5, &d6_2, p_a1, p_a4, p_a6);
			*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
			*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
			*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5 & 0xFFu);
			*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6_2 & 0xFFu);
			return;
		case func_00C5AC_ADDRESS:
			func_00C5AC(d0, count, d2, &d3, &d4, &d5, &d6_2, p_a1, p_a4, p_a6);
			*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
			*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
			*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5 & 0xFFu);
			*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6_2 & 0xFFu);
			return;
		case func_00C5DC_ADDRESS:
			continue;
		case func_00C5E2_ADDRESS:
			break;
		}
		break;
	}
	func_00C5E2(d0, count, d2, &d3, &d4, &d5_2, &d6_2, p_a1, p_a4, p_a6);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
	*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5_2 & 0xFFu);
	*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6_2 & 0xFFu);
}

void func_00C5E2(uint16_t d0, uint16_t count, uint16_t d2, uint32_t *p_count_2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a4, uint32_t *p_a6)
{
	uint32_t count_2 = *p_count_2;
	uint32_t d4 = *p_d4;
	uint32_t d4_2 = 0, d5 = 0, d6 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	for (;;)
	{
		d5 = mem_read8(*p_a6);
		(*p_a6)++;
		d6 = mem_read8(*p_a6);
		(*p_a6)++;
		if ((int16_t)count_2 < 0)
			count_2 = d2;
		for (;;)
		{
			mem_write8(*p_a4, d4);
			(*p_a4)++;
			mem_write8(*p_a4, d5);
			d5 = (uint8_t)(d5 + 1u);
			t1 = d6;
			d6 = (uint8_t)(t1 - 1u);
			(*p_a4)++;
			if (t1 == 1u)
				break;
			t2 = count_2 - 1u;
			count_2 = t2;
			if (t2 != 0xFFFFu)
				continue;
			*p_a4 += (int16_t)d0;
			t3 = count - 1u;
			count = t3;
			if (t3 == 0xFFFFu)
			{
				*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count_2 & 0xFFFFu);
				*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5 & 0xFFu);
				*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
				return;
			}
			count_2 = d2;
		}
		t4 = count_2;
		count_2 = (uint16_t)(t4 - 1u);
		if (t4 == 0u)
		{
			*p_a4 += (int16_t)d0;
			t5 = count - 1u;
			count = t5;
			if (t5 == 0xFFFFu)
			{
				*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count_2 & 0xFFFFu);
				*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5 & 0xFFu);
				*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
				return;
			}
		}
		*p_a1 = TABLE32(code_table_00c532, (uint32_t)(int16_t)((uint32_t)(int8_t)mem_read8(*p_a6) << 2));
		(*p_a6)++;
		switch (*p_a1)
		{
		case func_00C54A_ADDRESS:
			func_00C54A(d0, count, d2, &count_2, &d4_2, &d5, &d6, p_a1, p_a4, p_a6);
			*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count_2 & 0xFFFFu);
			*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4_2 & 0xFFu);
			*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5 & 0xFFu);
			*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
			return;
		case func_00C56A_ADDRESS:
			func_00C56A();
			*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count_2 & 0xFFFFu);
			*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
			*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5 & 0xFFu);
			*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
			return;
		case func_00C57C_ADDRESS:
			func_00C57C(d0, count, d2, &count_2, &d4, &d5, &d6, p_a1, p_a4, p_a6);
			*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count_2 & 0xFFFFu);
			*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
			*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5 & 0xFFu);
			*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
			return;
		case func_00C5AC_ADDRESS:
			func_00C5AC(d0, count, d2, &count_2, &d4, &d5, &d6, p_a1, p_a4, p_a6);
			*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count_2 & 0xFFFFu);
			*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
			*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5 & 0xFFu);
			*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
			return;
		case func_00C5DC_ADDRESS:
			func_00C5DC(d0, count, d2, &count_2, &d4_2, &d5, &d6, p_a1, p_a4, p_a6);
			*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count_2 & 0xFFFFu);
			*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4_2 & 0xFFu);
			*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5 & 0xFFu);
			*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
			return;
		case func_00C5E2_ADDRESS:
			continue;
		}
	}
}

void func_00C616(uint32_t *p_count, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t a6 = *p_a6;
	uint16_t count = 0, d7 = 0;
	uint32_t a4 = 0, a6_2 = 0, d6_2 = 0, d7_2 = 0;
	uint16_t t1 = 0;

	d7 = unk_104301;
	d7 = (uint8_t)((uint32_t)d7 << 2);
	a6_2 = mem_read32(a6 + d7);
	*p_a1 = mem_read32(a6_2 - 4u);
	*p_a2 = mem_read32(a6_2);
	a6_2 += 4u;
	count = (uint16_t)(mem_read16(a6_2) - 1u);
	a4 = 0x1052F0u;
	*p_a3 = a6_2 + 2u;
	do
	{
		a6_2 = *p_a1 + (int16_t)mem_read16(*p_a3);
		*p_a3 += 2u;
		do
		{
			a4 += 0x10u;
			if (a4 >= unk_105800_ADDRESS)
			{
				*p_count = (*p_count & 0xFFFF0000u) | count;
				*p_a4 = a4;
				*p_a6 = a6_2;
				return;
			}
		} while (mem_read8(a4 + 1u) != 0u);
		d7_2 = mem_read8(a6_2);
		d7_2 = (uint8_t)(d7_2 << 2);
		*p_a5 = data_00c6c4[d7_2 / 4u];
		a6_2++;
		d7_2 = mem_read8(a6_2);
		d6_2 = d7_2;
		d7_2 = d7_2 & 0xFu;
		d7_2 = (uint8_t)(d7_2 << 3);
		d6_2 = d6_2 & 0xF0u;
		d6_2 = (uint16_t)(d6_2 << 5);
		*p_a5 = *p_a5 + d7_2 + d6_2;
		a6_2++;
		for (;;)
		{
			d7 = mem_read16(a6_2);
			a6_2 += 2u;
			if ((d7 & 0x8000u) == 0u)
				break;
			a6_2 = mem_read32(a6_2);
		}
		mem_write16(a4, d7 & 0xFFu);
		*p_d6 = mem_read16(a6_2);
		a6_2 += 2u;
		mem_write32(a4 + 2u, a6_2);
		mem_write32(a4 + 6u, *p_a5);
		mem_write32(a4 + 8u, *p_a2);
		func_00C69C(a4, p_d6, p_a2, p_a5);
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_a4 = a4;
	*p_a6 = a6_2;
}

void func_00C69C(uint32_t a4, uint32_t *p_count, uint32_t *p_a2, uint32_t *p_a5)
{
	uint8_t count = (uint8_t)*p_count;
	uint32_t a5 = *p_a5;
	uint32_t a2 = 0, d6 = 0;
	uint16_t t9 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;

	a2 = mem_read32(a4 + 8u) + (uint16_t)((count & 0xFFu) << 5);
	d6 = 3u;
	do
	{
		t1 = a5;
		a5++;
		mem_write8(t1, mem_read8(a2));
		a2++;
		t2 = a5;
		a5++;
		mem_write8(t2, mem_read8(a2));
		a2++;
		t3 = a5;
		a5++;
		mem_write8(t3, mem_read8(a2));
		a2++;
		t4 = a5;
		a5++;
		mem_write8(t4, mem_read8(a2));
		a2++;
		t5 = a5;
		a5++;
		mem_write8(t5, mem_read8(a2));
		a2++;
		t6 = a5;
		a5++;
		mem_write8(t6, mem_read8(a2));
		a2++;
		t7 = a5;
		a5++;
		mem_write8(t7, mem_read8(a2));
		a2++;
		t8 = a5;
		mem_write8(t8, mem_read8(a2));
		a5 += 0x79u;
		t9 = d6 - 1u;
		d6 = t9;
		a2++;
	} while (t9 != 0xFFFFu);
	*p_count = d6;
	*p_a2 = a2;
	*p_a5 = a5;
}

void func_00C6D0(uint32_t *p_count, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint8_t d4 = (uint8_t)*p_d4;
	uint32_t a6 = *p_a6;
	uint16_t count = 0;
	uint32_t a4 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	unk_10419B = 0u;
	a4 = 0x105300u;
	count = 0x4Fu;
	do
	{
		if (mem_read8(a4 + 1u) != 0u)
		{
			t1 = mem_read8(a4 + 1u);
			mem_write8(a4 + 1u, t1 - 1u);
			if (t1 == 1u)
			{
				a6 = mem_read32(a4 + 2u);
				*p_a5 = mem_read32(a4 + 6u);
				for (;;)
				{
					d4 = mem_read8(a6);
					unk_10419B |= d4 & 0xFu;
					if ((d4 & 0x80u) != 0u)
					{
						mem_write8(a4 + 1u, 0u);
						break;
					}
					if ((d4 & 0x40u) != 0u)
					{
						a6 = mem_read32(a6 + 2u);
						continue;
					}
					if ((d4 & 0x20u) != 0u)
						break;
					if ((d4 & 0x10u) != 0u)
						mem_write8(a4, mem_read8(a4) ^ 0x10u);
					mem_write8(a4 + 1u, mem_read8(a6 + 1u));
					*p_d6 = mem_read16(a6 + 2u);
					func_00C69C(a4, p_d6, p_a2, p_a5);
					if ((mem_read8(a4) & 0x10u) != 0u)
						a6 -= 4u;
					else
						a6 += 4u;
					mem_write32(a4 + 2u, a6);
					break;
				}
			}
		}
		a4 += 0x10u;
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_d4 = (*p_d4 & 0xFFFFFF00u) | d4;
	*p_a4 = a4;
	*p_a6 = a6;
}

void func_00C75C(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t a6 = *p_a6;
	uint8_t d7_2 = 0;
	uint16_t d7 = 0;
	uint32_t a4 = 0, a5 = 0, a6_2 = 0, d5 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0;

	a4 = unk_105900_ADDRESS;
	a5 = mem_read32(a6 - 4u);
	unk_105902 = a5;
	for (;;)
	{
		d7 = mem_read16(a6);
		a6 += 2u;
		if ((d7 & 0x8000u) == 0u)
			break;
		a6 = a5 + (int16_t)mem_read16(a6);
	}
	if ((d7 & 0x2000u) != 0u)
	{
		stack = d7;
		d7_2 = (uint8_t)mem_read16(a6);
		stack_8 = a6 + 2u;
		func_00B18C(d7_2, a6);
		a6 = stack_8;
		d7 = (uint16_t)stack;
	}
	unk_105900 = d7 & 0xFFu;
	stack_C = a4;
	stack_8 = a5;
	stack = a6;
	a6_2 = a5 + (int16_t)mem_read16(a6);
	func_00C370(a6_2, p_d0, p_d2, p_d3, &d5, p_d6, p_a1, p_a2);
	a4 = stack_C;
	a5 = stack_8;
	a6_2 = stack + 2u;
	unk_105906 = a6_2;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_a4 = a4;
	*p_a5 = a5;
	*p_a6 = a6_2;
}

void func_00C7BC(uint32_t a1, uint32_t a2)
{
	uint8_t d7 = 0;
	uint16_t d4 = 0;
	uint32_t a4 = 0, a5 = 0, a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint32_t stack = 0, stack_C = 0;
	uint8_t t1 = 0;
	uint32_t jump_target = 0;

	a4 = unk_105900_ADDRESS;
	unk_10419C = 0u;
	if ((uint8_t)unk_105900 != 0u)
	{
		t1 = (uint8_t)unk_105900;
		AS8(unk_105900) = t1 - 1u;
		if (t1 != 1u)
			return;
		a6 = unk_105906;
		a5 = unk_105902;
		for (;;)
		{
			d4 = mem_read16(a6);
			unk_10419C |= (d4 >> 8) & 0xFu;
			a6 += 2u;
			if ((d4 & 0x8000u) != 0u)
			{
				AS8(unk_105900) = 0u;
				return;
			}
			if ((d4 & 0x4000u) == 0u)
				break;
			a6 = a5 + (int16_t)mem_read16(a6);
		}
		if ((d4 & 0x2000u) != 0u)
		{
			d7 = (uint8_t)mem_read16(a6);
			stack = a6 + 2u;
			func_00B18C(d7, a6);
			a6 = stack;
		}
		if ((d4 & 0x1000u) != 0u)
		{
			stack = a6 + 4u;
			jump_target = mem_read32(a6);
			switch (jump_target)
			{
			case func_05C20A_ADDRESS:
				func_05C20A();
				break;
			case func_05C21C_ADDRESS:
				a4 = func_05C21C();
				break;
			case func_05C236_ADDRESS:
				func_05C236();
				break;
			case func_05C248_ADDRESS:
				a4 = func_05C248();
				break;
			case func_05C262_ADDRESS:
				func_05C262();
				break;
			}
			a6 = stack;
		}
		mem_write8(a4 + 1u, (uint8_t)d4);
		stack_C = a4;
		stack = a6;
		a6 = a5 + (int16_t)mem_read16(a6);
		func_00C370(a6, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &a1, &a2);
		a4 = stack_C;
		a6 = stack;
		if ((mem_read8(a4) & 0x10u) != 0u)
			a6 -= 4u;
		else
			a6 += 2u;
		mem_write32(a4 + 6u, a6);
	}
}

void unreached_00c862(uint32_t a6)
{
	uint8_t d7 = 0;

	while (mem_read8(a6) != 0xFFu)
	{
		d7 = (uint8_t)mem_read16(a6);
		a6 += 2u;
		mem_write8(mem_read32(a6), d7);
		a6 += 4u;
	}
}

void unreached_00c872(void)
{
}

void func_00C874(void)
{
	switch ((uint32_t)(int8_t)unk_104007)
	{
	case 0:
		func_00C89E();
		return;
	case 1:
		func_00C8BC();
		return;
	case 2:
		func_00C90A();
		return;
	case 3:
		func_00C938();
		return;
	case 4:
		func_00CA58();
		return;
	}
}

void func_00C89E(void)
{
	uint16_t d7 = 0;

	func_0062E8();
	unk_104136++;
	d7 = 7u;
	func_002666(d7);
	unk_104007++;
}

void func_00C8BC(void)
{
	uint8_t d7_2 = 0;
	uint16_t d7 = 0;
	uint32_t a6 = 0, ignored = 0, ignored_10 = 0, ignored_11 = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0, ignored_9 = 0;

	if (unk_104136 != 0u)
		return;
	unk_104007++;
	unk_1040A4 = 0u;
	io_write8(TILES_603E00, 0u);
	io_write8(TILES_603B00, 0u);
	func_0024BA(&ignored, &ignored_2, &ignored_3);
	a6 = palette_record_00e19a_ADDRESS;
	func_00D04E(a6, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &ignored_8, &ignored_9);
	d7 = 8u;
	func_008CF4(d7, &ignored_10, &ignored_8, &ignored_11);
	d7_2 = 0xFCu;
	func_00B1B2(d7_2);
}

void func_00C90A(void)
{
	uint16_t d7 = 0;

	unk_104007++;
	unk_104006 = 7u;
	unk_104008 = 0x3Bu;
	unk_105E09 = 0u;
	unk_105E08 = 1u;
	d7 = 0x1200u;
	func_002666(d7);
}

void func_00C938(void)
{
	uint8_t d7_2 = 0;
	uint16_t count = 0, d1 = 0, d7 = 0;
	uint32_t a0 = 0, a6 = 0, d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0;
	uint16_t t2 = 0, t3 = 0;
	uint32_t t1 = 0;

	left_caller = func_00CA20();
	if (left_caller != 0u)
		return;
	func_00CA02();
	if (unk_105E09 != 0u)
	{
		unk_1040AC &= 0xEFu;
		io_write8(SPRITE_CONTROL_5A0009, unk_1040AC);
		d7_2 = 0xFFu;
		func_00B1B2(d7_2);
		unk_104005 = 0u;
		unk_104006 = 0u;
		unk_104007 = 0u;
		unk_104008 = 0u;
		unk_104009 = 0u;
		return;
	}
	if (unk_105E08 != 0u || (int8_t)io_read8(SOUND_5C0603) >= 0)
		return;
	unk_104007++;
	a0 = unk_105E00_ADDRESS;
	a6 = data_00cc98_ADDRESS;
	d0 = 0u;
	count = 3u;
	do
	{
		d0 = d0 << 1;
		d7 = mem_read16(a0);
		t1 = a6;
		a6 += 2u;
		a0 += 2u;
		if (d7 != DATA16(t1))
			d0 |= 1u;
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
	d0 = d0 << 1;
	if ((io_read8(SOUND_5C0603) & 0xFu) != 0u)
		d0 |= 1u;
	if (d0 != 0u)
		unk_104006 = 0u;
	else
		unk_104006 = 0u;
	d7 = 0xAu;
	func_008CF4(d7, &ignored, &ignored_2, &ignored_3);
	count = 4u;
	d1 = 0xBu;
	do
	{
		if ((d0 & shl32(1u, (int)(count & 0x1Fu))) != 0u)
		{
			d7 = (uint16_t)d1;
			func_008CF4(d7, &ignored, &ignored_2, &ignored_3);
		}
		d1++;
		t3 = count - 1u;
		count = t3;
	} while (t3 != 0xFFFFu);
}
