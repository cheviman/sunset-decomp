/**
 *    Name:        game_07.c
 *    Description: the game's functions, part 07 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    07-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

void func_0184DE(void)
{
	uint8_t d1 = 0, d2 = 0;
	uint16_t d0 = 0;
	uint32_t a5 = 0, a6 = 0;
	uint8_t t1 = 0, t2 = 0;

	d0 = unk_1061A4;
	d1 = (uint8_t)d0;
	if (d0 == 0u)
	{
		func_01864A();
		return;
	}
	t1 = d0 & 0xCu;
	d0 = t1;
	if (t1 != 0u)
	{
		switch (d0)
		{
		case 4:
			func_018500();
			return;
		case 8:
			func_0185A2();
			return;
		case 0:
		case 12:
		case 16:
			func_01864A();
			return;
		}
	}
	d2 = 3u;
	if (unk_1061A5 >= 5u)
		d2 = 0x10u;
	t2 = d1 & d2;
	d1 = t2;
	if (t2 == 0u)
	{
		func_01864A();
		return;
	}
	a6 = unk_106400_ADDRESS;
	a5 = data_019a52_ADDRESS;
	switch (unk_1061A5)
	{
	case 6:
		func_01819A();
		return;
	case 7:
		func_0181A2();
		return;
	case 0:
		func_0186A6(a6);
		return;
	case 1:
		func_0186AE(a6);
		return;
	case 2:
		func_0186C6(d1, a6);
		return;
	case 3:
		func_0186F0(d1, a6);
		return;
	case 4:
		func_01872C(d1, a6);
		return;
	case 5:
		func_0187BE(a5, a6);
		return;
	}
}

void func_018500(void)
{
	uint8_t d7 = 0;
	uint8_t t1 = 0;

	d7 = unk_1061A5;
	t1 = unk_1061A5;
	unk_1061A5 = t1 - 1u;
	if (t1 == 0u)
		unk_1061A5 = 7u;
	if (unk_1061A5 == 4u)
	{
		if (unk_106400(0) == 0u)
		{
			func_0187D8(d7);
			return;
		}
		func_01852A(d7);
		return;
	}
	if (unk_1061A5 != 3u)
	{
		if (unk_1061A5 != 2u)
		{
			if (unk_1061A5 != 1u)
			{
				func_0187D8(d7);
				return;
			}
			unk_1061A5 = 0u;
			func_0187D8(d7);
			return;
		}
		if (unk_106400(0) != 0u)
		{
			func_01852A(d7);
			return;
		}
		if (unk_106406 != 0u)
		{
			func_0187D8(d7);
			return;
		}
		unk_1061A5--;
		func_0187D8(d7);
		return;
	}
	if (unk_106400(0) != 0u)
	{
		func_01852A(d7);
		return;
	}
	if (unk_106406 == 0u)
	{
		func_0187D8(d7);
		return;
	}
	unk_1061A5--;
	func_0187D8(d7);
}

void func_01852A(uint8_t d7)
{
	unk_1061A5 = 0u;
	func_0187D8(d7);
}

void unreached_018596(uint8_t d7)
{
	if (unk_106400(0) != 0u)
	{
		func_01852A(d7);
		return;
	}
	func_0187D8(d7);
}

void func_0185A2(void)
{
	uint8_t d7 = 0;

	d7 = unk_1061A5;
	unk_1061A5++;
	if (unk_1061A5 >= 8u)
		unk_1061A5 = 0u;
	if (unk_1061A5 == 1u)
	{
		if (unk_106400(0) != 0u)
		{
			unk_1061A5 = 5u;
			func_0187D8(d7);
			return;
		}
		unk_1061A5++;
		func_0187D8(d7);
		return;
	}
	if (unk_1061A5 != 2u)
	{
		if (unk_1061A5 != 3u)
		{
			if (unk_1061A5 != 4u)
			{
				func_0187D8(d7);
				return;
			}
			if (unk_106400(0) != 0u)
			{
				unk_1061A5 = 5u;
				func_0187D8(d7);
				return;
			}
			func_0187D8(d7);
			return;
		}
		if (unk_106400(0) != 0u)
		{
			unk_1061A5 = 5u;
			func_0187D8(d7);
			return;
		}
		if (unk_106406 == 0u)
		{
			func_0187D8(d7);
			return;
		}
		unk_1061A5++;
		func_0187D8(d7);
		return;
	}
	if (unk_106400(0) != 0u)
	{
		unk_1061A5 = 5u;
		func_0187D8(d7);
		return;
	}
	if (unk_106406 != 0u)
	{
		func_0187D8(d7);
		return;
	}
	unk_1061A5++;
	func_0187D8(d7);
}

void func_01864A(void)
{
}

void func_0186A6(uint32_t a6)
{
	unk_106400(0) ^= 0xFFu;
}

void func_0186AE(uint32_t a6)
{
	unk_106406 ^= 0xFFu;
	unk_106401 = 0u;
	if (unk_106406 == 0u)
	{
		func_01864A();
		return;
	}
	unk_106407 = unk_106408;
	func_018714(a6);
}

void func_0186C6(uint8_t d1, uint32_t a6)
{
	uint8_t t1 = 0;

	if ((d1 & 1u) != 0u)
	{
		t1 = unk_106401;
		unk_106401 = t1 - 1u;
		if (t1 != 0u)
		{
			func_01864A();
			return;
		}
		unk_106401 = 4u;
		return;
	}
	unk_106401++;
	if (unk_106401 < 5u)
	{
		func_01864A();
		return;
	}
	unk_106401 = 0u;
}

void func_0186F0(uint8_t d1, uint32_t a6)
{
	uint8_t t1 = 0;

	if ((d1 & 1u) != 0u)
	{
		t1 = unk_106407;
		unk_106407 = t1 - 1u;
		if (t1 != 0u)
		{
			func_018714(a6);
			return;
		}
		unk_106407 = 0xFu;
		func_018714(a6);
		return;
	}
	unk_106407++;
	if (unk_106407 < 0x10u)
	{
		func_018714(a6);
		return;
	}
	unk_106407 = 0u;
	func_018714(a6);
}

void func_018714(uint32_t a6)
{
	AT16(unk_106402, -1) = data_01879e[unk_106407];
}

void func_01872C(uint8_t d1, uint32_t a6)
{
	uint8_t t1 = 0, t2 = 0;

	if (unk_106406 != 0u)
	{
		if ((d1 & 1u) != 0u)
		{
			t1 = unk_106408;
			unk_106408 = t1 - 1u;
			if (t1 == 0u)
				unk_106408 = 0xFu;
		}
		else
		{
			unk_106408++;
			if (unk_106408 >= 0x10u)
				unk_106408 = 0u;
		}
		unk_106407 = unk_106408;
		func_018714(a6);
	}
	else if ((d1 & 1u) != 0u)
	{
		t2 = unk_106408;
		unk_106408 = t2 - 1u;
		if (t2 == 0u)
			unk_106408 = 0xFu;
	}
	else
	{
		unk_106408++;
		if (unk_106408 >= 0x10u)
			unk_106408 = 0u;
	}
	AT16(unk_106404, -1) = data_01879e[unk_106408];
}

void func_0187BE(uint32_t a5, uint32_t a6)
{
	AT32(unk_106400(0), -3) = mem_read32(a5);
	AT32(unk_106404, -3) = mem_read32(a5 + 4u);
	AT32(unk_106408, -3) = mem_read32(a5 + 8u);
	unk_10640C = mem_read32(a5 + 0xCu);
}

void func_0187D8(uint32_t d7)
{
	uint32_t a0 = 0, d7_2 = 0;

	a0 = data_0193f4_ADDRESS;
	d7 = d7 & 0xFFu;
	d7 = func_0187FC(d7, a0);
	func_002666((uint16_t)d7);
	d7_2 = unk_1061A5;
	d7_2 = func_018824(d7_2, a0);
	func_002666((uint16_t)d7_2);
}

uint32_t func_0187FC(uint32_t d7, uint32_t a0)
{
	uint32_t d7_2 = 0;

	if (unk_106406 != 0u)
	{
		d7 = (uint16_t)(d7 << 2);
		d7_2 = mem_read16(a0 + d7);
		return d7_2;
	}
	if (d7 == 3u)
	{
		d7_2 = 0x1952u;
		return d7_2;
	}
	if (d7 == 4u)
	{
		d7_2 = 0x1912u;
		return d7_2;
	}
	d7 = (uint16_t)(d7 << 2);
	d7_2 = mem_read16(a0 + d7);
	return d7_2;
}

uint32_t func_018824(uint32_t d7, uint32_t a0)
{
	uint32_t d7_2 = 0;

	if (unk_106406 != 0u)
	{
		d7 = (uint16_t)(d7 << 2);
		d7_2 = mem_read16(a0 + 2u + d7);
		return d7_2;
	}
	if (d7 == 3u)
	{
		d7_2 = 0x1953u;
		return d7_2;
	}
	if (d7 == 4u)
	{
		d7_2 = 0x1913u;
		return d7_2;
	}
	d7 = (uint16_t)(d7 << 2);
	d7_2 = mem_read16(a0 + 2u + d7);
	return d7_2;
}

void func_01884C(void)
{
	uint8_t d7_2 = 0;
	uint16_t count = 0, d7 = 0;
	uint32_t a0 = 0, a1 = 0;
	uint16_t t3 = 0;
	uint32_t t1 = 0, t2 = 0;

	a0 = unk_104380_ADDRESS;
	a1 = unk_106400_ADDRESS;
	count = 0x1Fu;
	for (;;)
	{
		t1 = mem_read32(a0);
		t2 = a1;
		a1 += 4u;
		a0 += 4u;
		if (mem_read32(t2) != t1)
			break;
		t3 = count - 1u;
		count = t3;
		if (t3 == 0xFFFFu)
		{
			unk_106202 = 0u;
			unk_104004 = 0u;
			unk_104005 = 0u;
			unk_104006 = 0u;
			unk_104007 = 0u;
			return;
		}
	}
	if (unk_106202 != 0u)
	{
		unk_106202 = 0u;
		unk_104004 = 0u;
		unk_104005 = 0u;
		unk_104006 = 0u;
		unk_104007 = 0u;
		return;
	}
	unk_106202 = 0xFFu;
	unk_104007++;
	if (unk_1061A5 != 6u)
	{
		unk_1061A5 = 0u;
		d7 = 0x1948u;
		func_002666(d7);
		d7 = 0x1943u;
		func_002666(d7);
		d7_2 = unk_1061A5;
		func_0188D4(d7_2);
		return;
	}
	unk_1061A5 = 0u;
	d7 = 0x195Au;
	func_002666(d7);
	d7 = 0x1943u;
	func_002666(d7);
	d7_2 = unk_1061A5;
	func_0188D4(d7_2);
}

void func_0188D4(uint8_t d7)
{
	uint32_t a0 = 0;

	a0 = data_019414_ADDRESS;
	func_0181EC(d7, a0);
}

void func_0188DE(void)
{
	uint8_t d0 = 0, d1 = 0;
	uint16_t d0_2 = 0, d7 = 0;
	uint16_t t1 = 0;

	d0 = unk_1061A4;
	d1 = (uint8_t)d0;
	if (d0 == 0u)
	{
		func_01864A();
		return;
	}
	t1 = d0 & 3u;
	d0_2 = t1;
	if (t1 != 0u)
	{
		switch ((uint16_t)((uint32_t)d0_2 << 2))
		{
		case 0:
		case 12:
			func_01864A();
			return;
		case 4:
			func_018900();
			return;
		case 8:
			func_018918();
			return;
		}
	}
	if ((d1 & 0x10u) == 0u)
	{
		func_01864A();
		return;
	}
	if (unk_1061A5 == 0u)
	{
		unk_104007++;
		d7 = 0x19C3u;
		func_002666(d7);
		return;
	}
	unk_104007 += 6u;
	d7 = 0x19C3u;
	func_002666(d7);
	d7 = 0x1976u;
	func_002666(d7);
	unk_104006 = 0x78u;
}

void func_018900(void)
{
	uint8_t d7 = 0;
	uint8_t t1 = 0;

	d7 = unk_1061A5;
	t1 = unk_1061A5;
	unk_1061A5 = t1 - 1u;
	if (t1 != 0u)
	{
		func_0188D4(d7);
		return;
	}
	unk_1061A5 = 1u;
	func_0188D4(d7);
}

void func_018918(void)
{
	uint8_t d7 = 0;

	d7 = unk_1061A5;
	unk_1061A5++;
	if (unk_1061A5 < 2u)
	{
		func_0188D4(d7);
		return;
	}
	unk_1061A5 = 0u;
	func_0188D4(d7);
}

void func_01897A(void)
{
	uint16_t count = 0, d7 = 0;
	uint32_t a0 = 0, a1 = 0;
	uint16_t t2 = 0;
	uint32_t t1 = 0;

	unk_104007++;
	d7 = 0x1963u;
	func_002666(d7);
	unk_106201 = 3u;
	a0 = unk_106400_ADDRESS;
	a1 = unk_104380_ADDRESS;
	count = 0x1Fu;
	do
	{
		t1 = a1;
		a1 += 4u;
		mem_write32(t1, mem_read32(a0));
		t2 = count - 1u;
		count = t2;
		a0 += 4u;
	} while (t2 != 0xFFFFu);
}

void func_0189A4(void)
{
	uint16_t d7 = 0;

	unk_104007++;
	unk_104136 = 1u;
	d7 = 0x1D00u;
	func_002666(d7);
}

void func_0189BC(void)
{
	uint16_t d7 = 0;

	if (unk_104136 != 0u)
		return;
	unk_106200 = 0u;
	unk_104007++;
	unk_104136 = 1u;
	d7 = 0x1E00u;
	func_002666(d7);
}

void func_0189E4(void)
{
	uint16_t d7 = 0;
	uint8_t t1 = 0;

	if (unk_104136 != 0u)
		return;
	if (unk_106200 != 0u)
	{
		t1 = unk_106201;
		unk_106201 = t1 - 1u;
		if (t1 == 1u)
		{
			d7 = 0x1F00u;
			func_002666(d7);
			return;
		}
		unk_104007 -= 2u;
		return;
	}
	unk_104007++;
}

void func_018A16(void)
{
	unk_104007++;
	unk_104006 = 1u;
}

void func_018A26(void)
{
	uint8_t d0 = 0;
	uint8_t t1 = 0;

	t1 = unk_104006;
	unk_104006 = t1 - 1u;
	if (t1 == 1u)
	{
		d0 = unk_10439E;
		func_01815C(d0);
		unk_106202 = 0u;
		unk_104004 = 0u;
		unk_104005 = 0u;
		unk_104006 = 0u;
		unk_104007 = 0u;
	}
}

void func_018A46(void)
{
	func_00C874();
}

void func_018A4E(void)
{
	uint32_t jump_target = 0;

	if (unk_104136 != 0u)
	{
		func_017AAE();
		return;
	}
	jump_target = code_table_018a58[unk_104007];
	switch (jump_target)
	{
	case func_017CC0_ADDRESS:
		func_017CC0();
		return;
	case func_017CD8_ADDRESS:
		func_017CD8();
		return;
	case func_017CE6_ADDRESS:
		func_017CE6();
		return;
	case func_017D02_ADDRESS:
		func_017D02();
		return;
	case func_017D22_ADDRESS:
		func_017D22();
		return;
	case func_018250_ADDRESS:
		func_018250();
		return;
	case func_018274_ADDRESS:
		func_018274();
		return;
	case func_01884C_ADDRESS:
		func_01884C();
		return;
	case func_0188DE_ADDRESS:
		func_0188DE();
		return;
	case func_01897A_ADDRESS:
		func_01897A();
		return;
	case func_0189A4_ADDRESS:
		func_0189A4();
		return;
	case func_0189BC_ADDRESS:
		func_0189BC();
		return;
	case func_0189E4_ADDRESS:
		func_0189E4();
		return;
	case func_018A16_ADDRESS:
		func_018A16();
		return;
	case func_018A26_ADDRESS:
		func_018A26();
		return;
	case func_018A64_ADDRESS:
		func_018A64();
		return;
	case func_018A88_ADDRESS:
		func_018A88();
		return;
	case func_018AB2_ADDRESS:
		func_018AB2();
		return;
	case func_018AEE_ADDRESS:
		func_018AEE();
		return;
	case func_018B14_ADDRESS:
		func_018B14();
		return;
	case func_018E66_ADDRESS:
		func_018E66();
		return;
	case func_018EA8_ADDRESS:
		func_018EA8();
		return;
	}
}

void func_018A64(void)
{
	uint16_t d7 = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	unk_104007++;
	a6 = palette_record_00e174_ADDRESS;
	func_00D04E(a6, &ignored, &ignored_2, &ignored_3);
	unk_104136 = 1u;
	d7 = 0x1C00u;
	func_002666(d7);
}

void func_018A88(void)
{
	if ((unk_1061A4 & 0x10u) != 0u)
	{
		unk_104004 = 0u;
		unk_104005 = 0u;
		unk_104006 = 0u;
		unk_104007 = 0u;
	}
}

void func_018A9C(void)
{
	uint32_t jump_target = 0;

	if (unk_104136 != 0u)
	{
		func_017AAE();
		return;
	}
	jump_target = code_table_018aa6[unk_104007];
	switch (jump_target)
	{
	case func_017CC0_ADDRESS:
		func_017CC0();
		return;
	case func_017CD8_ADDRESS:
		func_017CD8();
		return;
	case func_017CE6_ADDRESS:
		func_017CE6();
		return;
	case func_017D02_ADDRESS:
		func_017D02();
		return;
	case func_017D22_ADDRESS:
		func_017D22();
		return;
	case func_018250_ADDRESS:
		func_018250();
		return;
	case func_018274_ADDRESS:
		func_018274();
		return;
	case func_01884C_ADDRESS:
		func_01884C();
		return;
	case func_0188DE_ADDRESS:
		func_0188DE();
		return;
	case func_01897A_ADDRESS:
		func_01897A();
		return;
	case func_0189A4_ADDRESS:
		func_0189A4();
		return;
	case func_0189BC_ADDRESS:
		func_0189BC();
		return;
	case func_0189E4_ADDRESS:
		func_0189E4();
		return;
	case func_018A16_ADDRESS:
		func_018A16();
		return;
	case func_018A26_ADDRESS:
		func_018A26();
		return;
	case func_018A64_ADDRESS:
		func_018A64();
		return;
	case func_018A88_ADDRESS:
		func_018A88();
		return;
	case func_018AB2_ADDRESS:
		func_018AB2();
		return;
	case func_018AEE_ADDRESS:
		func_018AEE();
		return;
	case func_018B14_ADDRESS:
		func_018B14();
		return;
	case func_018E66_ADDRESS:
		func_018E66();
		return;
	case func_018EA8_ADDRESS:
		func_018EA8();
		return;
	}
}

void func_018AB2(void)
{
	uint16_t d7 = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	unk_104007++;
	a6 = palette_record_00e260_ADDRESS;
	func_00D04E(a6, &ignored, &ignored_2, &ignored_3);
	d7 = 0x1977u;
	func_002666(d7);
	d7 = 0x1978u;
	func_002666(d7);
}

void func_018AD8(void)
{
	uint32_t jump_target = 0;

	if (unk_104136 != 0u)
	{
		func_017AAE();
		return;
	}
	jump_target = code_table_018ae2[unk_104007];
	switch (jump_target)
	{
	case func_017CC0_ADDRESS:
		func_017CC0();
		return;
	case func_017CD8_ADDRESS:
		func_017CD8();
		return;
	case func_017CE6_ADDRESS:
		func_017CE6();
		return;
	case func_017D02_ADDRESS:
		func_017D02();
		return;
	case func_017D22_ADDRESS:
		func_017D22();
		return;
	case func_018250_ADDRESS:
		func_018250();
		return;
	case func_018274_ADDRESS:
		func_018274();
		return;
	case func_01884C_ADDRESS:
		func_01884C();
		return;
	case func_0188DE_ADDRESS:
		func_0188DE();
		return;
	case func_01897A_ADDRESS:
		func_01897A();
		return;
	case func_0189A4_ADDRESS:
		func_0189A4();
		return;
	case func_0189BC_ADDRESS:
		func_0189BC();
		return;
	case func_0189E4_ADDRESS:
		func_0189E4();
		return;
	case func_018A16_ADDRESS:
		func_018A16();
		return;
	case func_018A26_ADDRESS:
		func_018A26();
		return;
	case func_018A64_ADDRESS:
		func_018A64();
		return;
	case func_018A88_ADDRESS:
		func_018A88();
		return;
	case func_018AB2_ADDRESS:
		func_018AB2();
		return;
	case func_018AEE_ADDRESS:
		func_018AEE();
		return;
	case func_018B14_ADDRESS:
		func_018B14();
		return;
	case func_018E66_ADDRESS:
		func_018E66();
		return;
	case func_018EA8_ADDRESS:
		func_018EA8();
		return;
	}
}

void func_018AEE(void)
{
	uint16_t d7 = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	unk_104007++;
	a6 = palette_record_00e19a_ADDRESS;
	func_00D04E(a6, &ignored, &ignored_2, &ignored_3);
	d7 = 0x1902u;
	func_002666(d7);
	d7 = 0x193Fu;
	func_002666(d7);
}

void func_018B14(void)
{
	uint8_t d0 = 0, d1 = 0, d7 = 0;
	uint32_t a1 = 0, a2 = 0, d0_2 = 0;

	if (unk_104136 != 0u)
		return;
	if ((uint8_t)((unk_104058 & 0x10u) | ((unk_104059 & 0x10u) << 1)) == 0x30u)
	{
		unk_104004 = 0u;
		unk_104005 = 0u;
		unk_104006 = 0u;
		unk_104007 = 0u;
		return;
	}
	a1 = TILE_RAM + 0x52Au;
	a2 = TILE_RAM + 0x31Eu;
	d0 = unk_104058;
	d7 = unk_104054 >> 4;
	d1 = (uint8_t)d0;
	func_018BC4(d0, d7, a1);
	func_018BF6(d1, a2);
	a1 = TILE_RAM + 0x53Cu;
	a2 = TILE_RAM + 0x330u;
	d0 = unk_104059;
	d7 = d7 >> 1;
	d1 = (uint8_t)d0;
	func_018BC4(d0, d7, a1);
	func_018BF6(d1, a2);
	a1 = TILE_RAM + 0x54Eu;
	a2 = TILE_RAM + 0x342u;
	d0 = unk_10405A;
	d7 = d7 >> 1;
	d1 = (uint8_t)d0;
	func_018BC4(d0, d7, a1);
	func_018BF6(d1, a2);
	a1 = TILE_RAM + 0x560u;
	a2 = TILE_RAM + 0x354u;
	d0 = unk_10405B;
	d7 = d7 >> 1;
	d1 = (uint8_t)d0;
	func_018BC4(d0, d7, a1);
	func_018BF6(d1, a2);
	d0_2 = unk_104054;
	a1 = TILE_RAM + 0xAC8u;
	func_018BDC(&d0_2, &a1);
	func_018BDC(&d0_2, &a1);
	func_018BDC(&d0_2, &a1);
	func_018BDC(&d0_2, &a1);
}

void func_018BC4(uint32_t d0, uint8_t d7, uint32_t a1)
{
	uint32_t d0_2 = 0;

	func_018BDC(&d0, &a1);
	func_018BDC(&d0, &a1);
	func_018BDC(&d0, &a1);
	func_018BDC(&d0, &a1);
	a1 += 0x80u;
	func_018BDC(&d0, &a1);
	func_018BDC(&d0, &a1);
	a1 += 0x80u;
	d0_2 = d7;
	func_018BDC(&d0_2, &a1);
}

void func_018BDC(uint32_t *p_d0, uint32_t *p_a1)
{
	uint8_t d0 = (uint8_t)*p_d0;
	uint32_t a1 = *p_a1;
	uint32_t carry = 0, extend = 0;
	uint8_t d2 = 0;

	carry = d0 & 1u;
	extend = carry;
	d0 = (uint8_t)d0 >> 1;
	d2 = m68k_shift(M68K_ROXL, 0u, 1u, extend, 8);
	io_write8(a1, (uint32_t)d2 << 5);
	io_write8(a1 + 1u, d2);
	a1 += 0x80u;
	*p_d0 = (*p_d0 & 0xFFFFFF00u) | d0;
	*p_a1 = a1;
}

void func_018BF6(uint8_t d1, uint32_t a2)
{
	uint32_t a3 = 0;

	a3 = data_018c50[d1 & 0xFu];
	io_write8(a2, mem_read8(a3));
	a3++;
	a2++;
	io_write8(a2, mem_read8(a3));
	a3++;
	a2++;
	io_write8(a2, mem_read8(a3));
	a3++;
	a2++;
	io_write8(a2, mem_read8(a3));
	a3++;
	a2++;
	io_write8(a2, mem_read8(a3));
	a3++;
	a2++;
	io_write8(a2, mem_read8(a3));
	a3++;
	a2 += 0x7Bu;
	for (uint32_t repeat = 0; repeat < 15u; repeat++)
	{
		io_write8(a2, mem_read8(a3));
		a3++;
		a2++;
	}
	io_write8(a2, mem_read8(a3));
	a3++;
	a2 += 0x71u;
	io_write8(a2, mem_read8(a3));
	a3++;
	a2++;
	io_write8(a2, mem_read8(a3));
	a3++;
	a2++;
	io_write8(a2, mem_read8(a3));
	a3++;
	a2++;
	io_write8(a2, mem_read8(a3));
	a3++;
	a2++;
	io_write8(a2, mem_read8(a3));
	io_write8(a2 + 1u, mem_read8(a3 + 1u));
}

void func_018E50(void)
{
	uint32_t jump_target = 0;

	if (unk_104136 != 0u)
	{
		func_017AAE();
		return;
	}
	jump_target = code_table_018e5a[unk_104007];
	switch (jump_target)
	{
	case func_017CC0_ADDRESS:
		func_017CC0();
		return;
	case func_017CD8_ADDRESS:
		func_017CD8();
		return;
	case func_017CE6_ADDRESS:
		func_017CE6();
		return;
	case func_017D02_ADDRESS:
		func_017D02();
		return;
	case func_017D22_ADDRESS:
		func_017D22();
		return;
	case func_018250_ADDRESS:
		func_018250();
		return;
	case func_018274_ADDRESS:
		func_018274();
		return;
	case func_01884C_ADDRESS:
		func_01884C();
		return;
	case func_0188DE_ADDRESS:
		func_0188DE();
		return;
	case func_01897A_ADDRESS:
		func_01897A();
		return;
	case func_0189A4_ADDRESS:
		func_0189A4();
		return;
	case func_0189BC_ADDRESS:
		func_0189BC();
		return;
	case func_0189E4_ADDRESS:
		func_0189E4();
		return;
	case func_018A16_ADDRESS:
		func_018A16();
		return;
	case func_018A26_ADDRESS:
		func_018A26();
		return;
	case func_018A64_ADDRESS:
		func_018A64();
		return;
	case func_018A88_ADDRESS:
		func_018A88();
		return;
	case func_018AB2_ADDRESS:
		func_018AB2();
		return;
	case func_018AEE_ADDRESS:
		func_018AEE();
		return;
	case func_018B14_ADDRESS:
		func_018B14();
		return;
	case func_018E66_ADDRESS:
		func_018E66();
		return;
	case func_018EA8_ADDRESS:
		func_018EA8();
		return;
	}
}

void func_018E66(void)
{
	uint8_t d7_2 = 0;
	uint16_t d7 = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	unk_104007++;
	a6 = palette_record_00e19a_ADDRESS;
	func_00D04E(a6, &ignored, &ignored_2, &ignored_3);
	d7 = 0x1979u;
	func_002666(d7);
	unk_1061A7 = 0u;
	unk_1061A6 = 0u;
	unk_1061A8 = 0u;
	unk_1061A9 = 0u;
	d7_2 = unk_1061A6;
	func_018F1E(d7_2);
	func_01901A();
}

void func_018EA8(void)
{
	if ((unk_1061A4 & 0x10u) != 0u)
	{
		unk_104004 = 0u;
		unk_104005 = 0u;
		unk_104006 = 0u;
		unk_104007 = 0u;
		return;
	}
	func_018ED0();
	switch ((uint16_t)((unk_1061A6 & 3u) << 2))
	{
	case 0:
		func_018F5C();
		return;
	case 4:
		func_018F74();
		return;
	case 8:
		func_018F8C();
		return;
	}
}

void func_018ED0(void)
{
	uint8_t d0 = 0, d7 = 0;
	uint8_t t1 = 0, t2 = 0;

	d7 = unk_1061A6;
	t1 = unk_1061A4 & 0xCu;
	d0 = t1;
	if (t1 == 0u)
		return;
	if ((d0 & 4u) != 0u)
	{
		t2 = unk_1061A6;
		unk_1061A6 = t2 - 1u;
		if (t2 == 0u)
			unk_1061A6 = 2u;
	}
	else
	{
		unk_1061A6++;
		if (unk_1061A6 >= 3u)
			unk_1061A6 = 0u;
	}
	unk_1061A7 = 0u;
	unk_1061A9 = 0u;
	func_018F1E(d7);
}

void func_018F1E(uint16_t d7)
{
	d7 = (uint16_t)d7;
	d7 = (uint16_t)(((uint8_t)((uint32_t)d7 << 1) + 0x7Au) | 0x1900u);
	func_002666(d7);
	d7 = (uint16_t)((d7 & ~0xFFu) | unk_1061A6);
	d7 = (uint16_t)((((d7 & ~0xFFu) | (uint8_t)((uint32_t)d7 << 1)) + 0x7Bu) | 0x1900u);
	func_002666(d7);
}

void func_018F5C(void)
{
	uint8_t d7 = 0;

	if (unk_1061A7 == 0u)
	{
		d7 = 0x97u;
		func_018FB0(d7);
		unk_1061A7 = 1u;
	}
}

void func_018F74(void)
{
	uint8_t d7 = 0;

	if (unk_1061A7 == 0u)
	{
		d7 = 0xF9u;
		func_018FB0(d7);
		unk_1061A7 = 1u;
	}
}

void func_018F8C(void)
{
	uint8_t d7 = 0;

	func_018FB8();
	if (unk_1061A7 != 0u)
		return;
	unk_1061A7 = 1u;
	d7 = 0xF9u;
	func_018FB0(d7);
	d7 = unk_1061A8;
	func_018FB0(d7);
}

void func_018FB0(uint8_t d7)
{
	func_00B1B2(d7);
}

void func_018FB8(void)
{
	uint8_t d0 = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	t1 = unk_1061A4 & 3u;
	d0 = t1;
	if (t1 != 0u)
	{
		t2 = d0 & 1u;
		d0 = t2;
		if (t2 == 0u)
			d0 = 0xFFu;
		unk_1061A8 -= d0;
		unk_1061A7 = 0u;
		unk_1061A9 = 0x1Eu;
		func_01901A();
		return;
	}
	t3 = unk_104058 & 3u;
	d0 = t3;
	if (t3 == 0u)
		return;
	t4 = unk_1061A9;
	unk_1061A9 = t4 - 1u;
	if (t4 != 1u)
		return;
	t5 = d0 & 1u;
	d0 = t5;
	if (t5 == 0u)
		d0 = 0xFFu;
	unk_1061A8 -= d0;
	unk_1061A7 = 0u;
	unk_1061A9 = 8u;
	func_01901A();
}

void func_01901A(void)
{
	uint8_t d1 = 0, d6 = 0;
	uint16_t d7 = 0;
	uint32_t a2 = 0;

	a2 = TILE_RAM + 0x5C6u;
	d7 = unk_1061A8;
	d1 = 0u;
	d6 = (uint8_t)d7;
	a2 = func_01903C(d1, d6, a2);
	d6 = d7 >> 4;
	a2 = func_01903C(d1, d6, a2);
	d6 = (uint8_t)(d7 >> 8);
	func_01903C(d1, d6, a2);
}

uint32_t func_01903C(uint8_t d1, uint8_t d6, uint32_t a2)
{
	d6 &= 0xFu;
	io_write8(a2, d1);
	a2++;
	if (d6 >= 0xAu)
		d6 += 7u;
	io_write8(a2, d6);
	a2 -= 3u;
	return a2;
}

void func_019052(void)
{
	uint16_t d7 = 0;

	d7 = 0x2000u;
	func_002666(d7);
}

void func_019434(uint32_t *p_count, uint32_t *p_a5, uint32_t *p_a6)
{
	uint16_t d7 = 0;
	uint32_t a0 = 0, count = 0, d1 = 0, ignored = 0;
	uint16_t t1 = 0;

	a0 = unk_104380_ADDRESS;
	d7 = 0u;
	count = 0x7Fu;
	*p_a6 = 0x1944Au;
	do
	{
		func_0196CE(d7, &ignored, &d1, p_a5);
		r41 = d1 & 0xFF00u;
		mem_write8(a0, d1);
		d7 += 0x200u;
		t1 = count - 1u;
		count = t1;
		a0++;
	} while (t1 != 0xFFFFu);
	*p_count = count;
}

void func_019578(uint16_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d5, uint32_t *p_a5, uint32_t *p_a6)
{
	bool L_0195D4 = false;
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint16_t a2 = 0, a4 = 0, d2 = 0, d3 = 0, d7_2 = 0;
	uint32_t a1 = 0, count = 0, d1 = 0, d7_3 = 0, ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0;
	uint16_t t2 = 0;

	a1 = (int16_t)d7;
	d7_2 = 0u;
	count = 0x7Fu;
	*p_d5 = 0u;
	do
	{
		func_0196CE(d7_2, &ignored, &d1, &ignored_2);
		t1 = io_read8(IO_1C0401);
		*p_d5 = (uint16_t)(*p_d5 + d1);
		d7_2 += 0x200u;
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
	d7_2 = 0xFC00u;
	func_0196CE(d7_2, &ignored, &d1, &ignored_2);
	t3 = io_read8(IO_1C0401);
	d3 = (uint8_t)d1;
	d7_2 = 0xFE00u;
	*p_a6 = 0x195C0u;
	func_0196CE(d7_2, p_d0, &d1, p_a5);
	t4 = io_read8(IO_1C0401);
	d3 = (uint16_t)((uint32_t)d3 << 8);
	d1 = (d1 & 0xFFu) | d3;
	r41 = (r41 & ~0xFFFFu) | d1;
	L_0195D4 = *p_d5 != d1;
	if (!L_0195D4)
	{
		d7_2 = 0xF000u;
		func_0196CE(d7_2, p_d0, &d1, p_a5);
		r41 = (r41 & ~0xFFFFu) | d1;
		t5 = io_read8(IO_1C0401);
		*p_a6 = test_values_001dc6_ADDRESS;
		d3 |= test_values_001dc6;
		L_0195D4 = (uint8_t)d3 != (uint8_t)r41;
		if (!L_0195D4)
		{
			d7_2 = 0xF200u;
			func_0196CE(d7_2, p_d0, &d1, p_a5);
			r41 = (r41 & ~0xFFFFu) | d1;
			t6 = io_read8(IO_1C0401);
			*p_a6 = rom_001DC7_ADDRESS;
			d3 = (uint16_t)((d3 & ~0xFFu) | rom_001DC7);
			L_0195D4 = (uint8_t)d3 != (uint8_t)r41;
			if (!L_0195D4)
			{
				d7_2 = 0xF400u;
				func_0196CE(d7_2, p_d0, &d1, p_a5);
				r41 = (r41 & ~0xFFFFu) | d1;
				t7 = io_read8(IO_1C0401);
				*p_a6 = rom_001DC8_ADDRESS;
				d3 = (uint16_t)((d3 & ~0xFFu) | rom_001DC8);
				L_0195D4 = (uint8_t)d3 != (uint8_t)r41;
				if (!L_0195D4)
				{
					d7_2 = 0xF600u;
					func_0196CE(d7_2, p_d0, &d1, p_a5);
					r41 = (r41 & ~0xFFFFu) | d1;
					t8 = io_read8(IO_1C0401);
					*p_a6 = rom_001DC9_ADDRESS;
					d3 = (uint16_t)((d3 & ~0xFFu) | rom_001DC9);
					L_0195D4 = (uint8_t)d3 != (uint8_t)r41;
					if (!L_0195D4)
					{
						d7_2 = 0xF800u;
						func_0196CE(d7_2, p_d0, &d1, p_a5);
						r41 = (r41 & ~0xFFFFu) | d1;
						t9 = io_read8(IO_1C0401);
						*p_a6 = rom_001DCA_ADDRESS;
						d3 = (uint16_t)((d3 & ~0xFFu) | rom_001DCA);
						L_0195D4 = (uint8_t)d3 != (uint8_t)r41;
						if (!L_0195D4)
						{
							d7_2 = 0xFA00u;
							func_0196CE(d7_2, p_d0, &d1, p_a5);
							r41 = (r41 & ~0xFFFFu) | d1;
							t10 = io_read8(IO_1C0401);
							*p_a6 = rom_001DCB_ADDRESS;
							d3 = (uint16_t)((d3 & ~0xFFu) | rom_001DCB);
							L_0195D4 = (uint8_t)d3 != (uint8_t)r41;
							if (!L_0195D4)
							{
								d7_3 = a1;
								r47 = d7_3;
								carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
								switch (a0)
								{
								case func_00110E_ADDRESS:
									func_00110E((uint8_t)d7_3, p_d0, p_d5, p_a5, p_a6);
									return;
								case func_0016A8_ADDRESS:
									r43 = (r43 & ~0xFF00u) | (d3 & 0xFF00u);
									r46 &= 0xFFFFu;
									func_0016A8(carry, p_d0, p_d5, p_a5, p_a6);
									return;
								case func_0016B8_ADDRESS:
									r43 = (r43 & ~0xFF00u) | (d3 & 0xFF00u);
									r49 = a1;
									func_0016B8(p_d0, p_d5, p_a5, p_a6);
									return;
								case func_0019A4_ADDRESS:
									d2 = (uint16_t)(r42 & 0xFFFFu);
									d7_3 = (d7_3 & 0xFFFFu) | (r47 & ~0xFFFFu);
									a2 = (uint16_t)(r50 & 0xFFFFu);
									a4 = (uint16_t)(r52 & 0xFFFFu);
									func_0019A4(d2, d7_3, a2, a4, carry, p_d0, p_d5, p_a5, p_a6);
									return;
								case func_05AFFE_ADDRESS:
									r43 = (r43 & ~0xFF00u) | (d3 & 0xFF00u);
									r45 = (r45 & ~0xFFu) | (*p_d5 & 0xFFu);
									r46 = (r46 & 0xFF00u) | (count & ~0xFF00u);
									r49 = a1;
									func_05AFFE((uint8_t)d7_3, carry);
									return;
								}
							}
						}
					}
				}
			}
		}
	}
	if (L_0195D4)
	{
		carry = 0u;
		d7_3 = a1;
		r47 = d7_3;
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		switch (a0)
		{
		case func_00110E_ADDRESS:
			func_00110E((uint8_t)d7_3, p_d0, p_d5, p_a5, p_a6);
			return;
		case func_0016A8_ADDRESS:
			r43 = (r43 & ~0xFF00u) | (d3 & 0xFF00u);
			r46 &= 0xFFFFu;
			func_0016A8(carry, p_d0, p_d5, p_a5, p_a6);
			return;
		case func_0016B8_ADDRESS:
			r43 = (r43 & ~0xFF00u) | (d3 & 0xFF00u);
			r49 = a1;
			func_0016B8(p_d0, p_d5, p_a5, p_a6);
			return;
		case func_0019A4_ADDRESS:
			d2 = (uint16_t)(r42 & 0xFFFFu);
			d7_3 = (d7_3 & 0xFFFFu) | (r47 & ~0xFFFFu);
			a2 = (uint16_t)(r50 & 0xFFFFu);
			a4 = (uint16_t)(r52 & 0xFFFFu);
			func_0019A4(d2, d7_3, a2, a4, carry, p_d0, p_d5, p_a5, p_a6);
			return;
		case func_05AFFE_ADDRESS:
			r43 = (r43 & ~0xFF00u) | (d3 & 0xFF00u);
			r45 = (r45 & ~0xFFu) | (*p_d5 & 0xFFu);
			r46 = (r46 & 0xFF00u) | (count & ~0xFF00u);
			r49 = a1;
			func_05AFFE((uint8_t)d7_3, carry);
			return;
		}
	}
}

void func_0196A6(void)
{
	uint32_t carry = 0;
	uint8_t d4 = 0;
	uint16_t t1 = 0;

	do
	{
		d4 = 2u;
		carry = (uint16_t)r41 >> 15;
		r41 = (uint16_t)(r41 << 1);
		if (carry)
			d4 |= 1u;
		d4 |= 0x10u;
		io_write8(IO_1C0201, d4);
		io_write8(IO_1C0201, d4 | 4u | 0x10u);
		t1 = r40 - 1u;
		r40 = t1;
	} while (t1 != 0xFFFFu);
}

void func_0196CE(uint16_t d7, uint32_t *p_count, uint32_t *p_d1, uint32_t *p_a5)
{
	uint32_t carry = 0;
	uint32_t count = 0, d1 = 0;
	uint16_t t1 = 0;

	r40 = 5u;
	r41 = 0x6000u;
	func_0196A6();
	r40 = 6u;
	r41 = d7;
	func_0196A6();
	count = 7u;
	d1 = 0u;
	do
	{
		io_write8(IO_1C0201, 0x12u);
		carry = func_019750();
		d1 = (uint16_t)(d1 << 1);
		io_write8(IO_1C0201, 0x16u);
		carry = func_019750();
		if ((io_read8(IO_1C0103) & 1u) != 0u)
			d1 = (d1 & ~0xFFu) | (uint8_t)(d1 + 1u);
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	io_write8(IO_1C0201, 0x12u);
	carry = func_019750();
	io_write8(IO_1C0201, 0x14u);
	carry = func_019750();
	io_write8(IO_1C0201, 0x10u);
	*p_a5 = 0x1974Eu;
	carry = func_019750();
	r40 = count;
	*p_count = count;
	*p_d1 = d1;
}

uint32_t func_019750(void)
{
	uint32_t carry = 0;
	uint16_t count = 0;
	uint16_t t1 = 0;

	carry = 0u;
	count = 5u;
	do
	{
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	r44 = count;
	return carry;
}

void unreached_019758(uint16_t d0)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;

	io_write8(IO_1C0201, 0x10u);
	carry = func_019750();
	d0 = (uint16_t)((d0 & ~0xFFu) | 0xCu);
	r40 = d0 & 0xFFFFu;
	r41 = 0x4800u;
	func_0196A6();
	func_01979A(&ignored, &carry);
}

void func_01977A(void)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;

	io_write8(IO_1C0201, 0x10u);
	carry = func_019750();
	r40 = 0xCu;
	r41 = 0x4C00u;
	func_0196A6();
	func_01979A(&ignored, &carry);
}

void func_01979A(uint32_t *p_a5, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	io_write8(IO_1C0201, 0x12u);
	carry = func_019750();
	io_write8(IO_1C0201, 0x10u);
	carry = func_019750();
	io_write8(IO_1C0201, 0x14u);
	carry = func_019750();
	*p_a5 = 0x197DCu;
	io_write8(IO_1C0201, 0x10u);
	carry = func_019750();
	*p_carry = carry;
}

void func_0197DE(uint32_t *p_d0, uint32_t *p_a5, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	*p_d0 = 0xCu;
	r40 = (r40 & ~0xFFFFu) | 0xCu;
	r41 = (r41 & ~0xFFFFu) | 0x4000u;
	func_0196A6();
	func_01979A(p_a5, &carry);
	*p_carry = carry;
}

void func_0197EE(uint16_t d7)
{
	uint32_t carry = 0;
	uint8_t d3 = 0;
	uint16_t count = 0;
	uint16_t t1 = 0;

	r40 = 5u;
	r41 = 0x7000u;
	func_0196A6();
	r40 = 6u;
	r41 = (uint16_t)d7;
	func_0196A6();
	count = 7u;
	do
	{
		d3 = 2u;
		carry = (uint8_t)r46 >> 7;
		r46 = (uint8_t)(r46 << 1);
		if (carry)
			d3 |= 1u;
		d3 |= 0x10u;
		io_write8(IO_1C0201, d3);
		carry = func_019750();
		io_write8(IO_1C0201, d3 | 4u | 0x10u);
		carry = func_019750();
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	io_write8(IO_1C0201, 0x12u);
	carry = func_019750();
	io_write8(IO_1C0201, 0x10u);
	carry = func_019750();
	io_write8(IO_1C0201, 0x14u);
	carry = func_019750();
	io_write8(IO_1C0201, 0x10u);
	carry = func_019750();
	func_019892();
}

void func_019892(void)
{
	do
	{
	} while ((io_read8(IO_1C0103) & 2u) == 0u);
}

void func_01989E(void)
{
	do
	{
	} while ((io_read8(IO_1C0103) & 2u) == 0u);
}

uint32_t func_0198AA(uint8_t d6, uint32_t d7, uint8_t a1, uint8_t a2, uint8_t a3)
{
	uint8_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	d7 = (d7 & ~0xFFFFu) | 0xFC00u;
	r46 = (r46 & ~0xFFu) | (d6 & 0xFFu);
	func_0197EE((uint16_t)d7);
	t1 = io_read8(IO_1C0401);
	d7 = (d7 & ~0xFFFFu) | 0xFE00u;
	r46 = (r46 & ~0xFFu) | ((uint16_t)a1 & 0xFFu);
	func_0197EE((uint16_t)d7);
	t2 = io_read8(IO_1C0401);
	d7 = (d7 & ~0xFFFFu) | 0xEC00u;
	r46 = (r46 & ~0xFFu) | a2;
	func_0197EE((uint16_t)d7);
	t3 = io_read8(IO_1C0401);
	d7 = (d7 & ~0xFFFFu) | 0xEE00u;
	r46 = (r46 & ~0xFFu) | a3;
	func_0197EE((uint16_t)d7);
	t4 = io_read8(IO_1C0401);
	return d7;
}

void func_019902(uint32_t *p_d6, uint32_t *p_a1)
{
	uint32_t a1 = *p_a1;
	uint16_t count = 0, d0 = 0, d1 = 0, d6 = 0;
	uint32_t a1_2 = 0;
	uint16_t t1 = 0;

	d0 = 0u;
	d1 = 0u;
	count = 0x7Fu;
	do
	{
		d0 = mem_read8(a1);
		d1 += d0;
		t1 = count - 1u;
		count = t1;
		a1++;
	} while (t1 != 0xFFFFu);
	d0 = (uint16_t)(0xFFFFu - d1);
	d6 = d1 >> 8;
	a1_2 = (int16_t)d1;
	r51 = (int16_t)d0;
	r50 = d0 >> 8;
	r42 = count;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
	*p_a1 = a1_2;
}

uint32_t func_019924(uint32_t d6)
{
	uint16_t count = 0, d0 = 0, d1 = 0;
	uint32_t a1 = 0;
	uint16_t t1 = 0, t2 = 0;

	a1 = data_019a52_ADDRESS;
	d0 = 0u;
	d1 = 0u;
	count = 0x77u;
	do
	{
		d0 = DATA8(a1);
		d1 += d0;
		t1 = count - 1u;
		count = t1;
		a1++;
	} while (t1 != 0xFFFFu);
	a1 = test_values_001dc6_ADDRESS;
	count = 5u;
	do
	{
		d0 = DATA8(a1);
		d1 += d0;
		t2 = count - 1u;
		count = t2;
		a1++;
	} while (t2 != 0xFFFFu);
	d0 = data_019ad0;
	d1 += d0;
	d0 = rom_019AD1;
	d1 += d0;
	d0 = (uint16_t)(0xFFFFu - d1);
	d6 = (d6 & ~0xFFFFu) | d1;
	d6 = (d6 & ~0xFFFFu) | ((uint16_t)d6 >> 8);
	r49 = (int16_t)d1;
	r51 = (int16_t)d0;
	r50 = d0 >> 8;
	r42 = count;
	return d6;
}

uint32_t func_01996A(uint32_t a1)
{
	uint16_t count = 0, d7 = 0;
	uint32_t count_2 = 0;
	uint8_t t1 = 0, t3 = 0;
	uint16_t t2 = 0, t4 = 0;

	d7 = 0u;
	count = 0x75u;
	do
	{
		r46 = (r46 & ~0xFFu) | mem_read8(a1);
		a1++;
		func_0197EE(d7);
		t1 = io_read8(IO_1C0401);
		d7 += 0x200u;
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
	d7 += 0x400u;
	a1 += 2u;
	count_2 = 5u;
	do
	{
		r46 = (r46 & ~0xFFu) | mem_read8(a1);
		a1++;
		func_0197EE(d7);
		t3 = io_read8(IO_1C0401);
		d7 += 0x200u;
		t4 = count_2 - 1u;
		count_2 = t4;
	} while (t4 != 0xFFFFu);
	r45 = count_2 & 0xFFu;
	r49 = a1;
	return count_2;
}

uint32_t func_0199B0(void)
{
	uint16_t count = 0, d7 = 0;
	uint32_t a1 = 0, count_2 = 0;
	uint8_t t1 = 0, t3 = 0;
	uint16_t t2 = 0, t4 = 0;

	a1 = data_019a52_ADDRESS;
	d7 = 0u;
	count = 0x75u;
	do
	{
		r46 = DATA8(a1);
		a1++;
		func_0197EE(d7);
		t1 = io_read8(IO_1C0401);
		d7 += 0x200u;
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
	d7 += 0x400u;
	a1 = test_values_001dc6_ADDRESS;
	count_2 = 5u;
	do
	{
		r46 = DATA8(a1);
		a1++;
		func_0197EE(d7);
		t3 = io_read8(IO_1C0401);
		d7 += 0x200u;
		t4 = count_2 - 1u;
		count_2 = t4;
	} while (t4 != 0xFFFFu);
	r45 = count_2 & 0xFFu;
	return count_2;
}

void unreached_0199fe(uint16_t d0, uint32_t a6)
{
	uint8_t d6 = 0, d7 = 0;
	uint32_t a0 = 0, a4 = 0;

	d0 = (uint16_t)((uint32_t)d0 << 2);
	if ((d0 & 0x200u) != 0u)
	{
		a4 = TABLE32(data_019ad2, d0 & 0x1FFu);
		for (;;)
		{
			a0 = mem_read32(a4);
			a4 += 4u;
			d6 = mem_read8(a4);
			a4++;
			for (;;)
			{
				d7 = mem_read8(a4);
				a4++;
				if (d7 == 0x7Eu)
				{
					invalid_jump(a6);
					return;
				}
				if (d7 == 0x7Fu)
					break;
				mem_write8(a0, d6);
				a0++;
				mem_write8(a0, 0x10u);
				a0++;
			}
		}
	}
	a4 = TABLE32(data_019ad2, (uint32_t)(int16_t)d0);
	for (;;)
	{
		a0 = mem_read32(a4);
		a4 += 4u;
		d6 = mem_read8(a4);
		a4++;
		for (;;)
		{
			d7 = mem_read8(a4);
			a4++;
			if (d7 == 0x7Eu)
			{
				invalid_jump(a6);
				return;
			}
			if (d7 == 0x7Fu)
				break;
			mem_write8(a0, d6);
			a0++;
			mem_write8(a0, d7 - 0x30u);
			a0++;
		}
	}
}

void unreached_019a50(uint32_t a6)
{
	invalid_jump(a6);
}

void func_01BDBE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t a6 = 0;

	a6 = box_01bdd0_ADDRESS;
	*p_a5 = code_table_01bdd8_ADDRESS;
	func_01E9DC(a0, a6, p_d0, &d3, p_d4, p_d5, p_d6, p_a5);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_01BDFC(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, d2 = 0;
	uint32_t d6 = 0, d7 = 0, ignored = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, &d6, &ignored, p_a5);
	if (io_read8(a0 + 0x73u) != 0u)
	{
		d6 = (uint16_t)r42;
		r46 = (r46 & ~0xFFFFu) | d6;
		d7 = (uint16_t)((d3 & ~0xFF00u) | (r43 & 0xFF00u));
		func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
		r44 = LINKED(r44, *p_d4 & 0xFFFFu);
		if (carry || (uint8_t)r44 == 1u || (uint8_t)r44 == 2u)
		{
			if ((uint8_t)r44 != 3u)
			{
				d6 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
				r46 = (r46 & ~0xFFFFu) | d6;
				d7 = (uint16_t)r41;
				func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
				r44 = LINKED(r44, *p_d4 & 0xFFFFu);
				if (carry == 0u)
					func_01BEF8(a0);
				else
				{
					switch ((uint32_t)(int8_t)r44)
					{
					case 3:
						d2 = (uint16_t)(r42 & 0xFFFFu);
						d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
						func_01BEA8(d2, d3, a0, p_d4, p_d5, &d6, p_a5);
						break;
					case 1:
						func_01BED2(a0);
						break;
					case 2:
						func_01BEF0(a0);
						break;
					case 5:
						func_01BEF8(a0);
						break;
					case 0:
					case 4:
					case 6:
					case 7:
					case 8:
					case 9:
					case 10:
					case 11:
					case 12:
					case 13:
					case 14:
					case 15:
						func_01BF04(a0);
						break;
					}
				}
			}
			else
			{
				io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
				d2 = (uint16_t)(r42 & 0xFFFFu);
				d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
				func_01BEA8(d2, d3, a0, p_d4, p_d5, &d6, p_a5);
			}
		}
		else
			func_01BE9C(a0);
	}
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x13u, 2u);
		io_write8(a0 + 0x16u, 0u);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01BE9C(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 5u);
	func_01CCD2(a0);
}

void func_01BEA8(uint16_t d2, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = d2;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = (uint16_t)(d3 + 0x48u);
	r43 = (r43 & ~0xFF00u) | (d3 & 0xFF00u);
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u || (uint8_t)r44 != 3u)
		func_01BEC6(a0);
	else
	{
		io_write8(a0 + 0x2Bu, io_read8(a0 + 0x2Bu) ^ 1u);
		func_01BF04(a0);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01BEC6(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 4u);
	func_01CCD2(a0);
}

void func_01BED2(uint32_t a0)
{
	if (io_read8(a0 + 0x2Bu) != 0u)
	{
		io_write8(a0 + 0x2Au, 3u);
		func_01CCD2(a0);
		return;
	}
	io_write8(a0 + 0x2Au, 2u);
	func_01CCD2(a0);
}

void func_01BEF0(uint32_t a0)
{
	if (io_read8(a0 + 0x2Bu) != 0u)
	{
		io_write8(a0 + 0x2Au, 2u);
		func_01CCD2(a0);
		return;
	}
	io_write8(a0 + 0x2Au, 3u);
	func_01CCD2(a0);
}

void func_01BEF8(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 6u);
	func_01CCD2(a0);
}

void func_01BF04(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 1u);
	func_01CCD2(a0);
}

void func_01BF10(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, d2 = 0;
	uint32_t d7 = 0, ignored = 0, ignored_2 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, p_d6, &ignored, &ignored_2);
	if (io_read8(a0 + 0x73u) == 0u)
	{
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = (uint16_t)r41;
		func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = LINKED(r44, *p_d4 & 0xFFFFu);
		if (carry == 0u)
		{
			func_01BEF8(a0);
			return;
		}
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		func_01CE08(a0, p_d5, p_d6);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)r42;
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)((d3 & ~0xFF00u) | (r43 & 0xFF00u));
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = LINKED(r44, *p_d4 & 0xFFFFu);
	if (carry == 0u && (uint8_t)r44 != 1u && (uint8_t)r44 != 2u)
	{
		func_01BE9C(a0);
		return;
	}
	if ((uint8_t)r44 == 3u)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_01BEA8(d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)r41;
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = LINKED(r44, *p_d4 & 0xFFFFu);
	if (carry == 0u)
	{
		func_01BEF8(a0);
		return;
	}
	*p_d4 = (*p_d4 & ~0xFFu) | (r44 & 0xFFu);
	func_047070((uint8_t)*p_d4, a0, *p_a5);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	switch ((uint32_t)(int8_t)r44)
	{
	case 5:
		func_01BE9C(a0);
		return;
	case 3:
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_01BEA8(d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		func_01BED2(a0);
		return;
	case 2:
		func_01BEF0(a0);
		return;
	case 0:
	case 4:
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		func_01BFC6();
		return;
	}
}

void func_01BFC6(void)
{
}

void func_01BFC8(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, d2 = 0;
	uint32_t d7 = 0, ignored = 0, ignored_2 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, p_d6, &ignored, &ignored_2);
	if (io_read8(a0 + 0x73u) == 0u)
	{
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = (uint16_t)r41;
		func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = LINKED(r44, *p_d4 & 0xFFFFu);
		if (carry == 0u || (uint8_t)r44 == 5u)
		{
			func_01BEF8(a0);
			return;
		}
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		func_01D2A0(a0, p_d5, p_d6);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)r42;
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)((d3 & ~0xFF00u) | (r43 & 0xFF00u));
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, &ignored_2, &carry, &extend);
	if (carry && (uint8_t)*p_d4 == 3u)
	{
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_01BEA8(d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)r41;
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
	{
		func_01BEF8(a0);
		return;
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	switch ((uint32_t)(int8_t)r44)
	{
	case 3:
		func_01BEC6(a0);
		return;
	case 5:
		func_01BEF8(a0);
		return;
	case 0:
	case 4:
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		func_01BF04(a0);
		return;
	case 1:
		func_01C070(a0);
		return;
	case 2:
		func_01C07A(a0);
		return;
	}
}

void func_01C070(uint32_t a0)
{
	if (io_read8(a0 + 0x2Bu) == 0u)
		return;
	io_write8(a0 + 0x2Au, 3u);
	func_01CCD2(a0);
}

void func_01C07A(uint32_t a0)
{
	if (io_read8(a0 + 0x2Bu) == 0u)
	{
		io_write8(a0 + 0x2Au, 3u);
		func_01CCD2(a0);
		return;
	}
}

void func_01C084(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, d2 = 0;
	uint32_t d7 = 0, ignored = 0, ignored_2 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, p_d6, &ignored, &ignored_2);
	if (io_read8(a0 + 0x73u) == 0u)
	{
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = (uint16_t)r41;
		func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = LINKED(r44, *p_d4 & 0xFFFFu);
		if (carry == 0u || (uint8_t)r44 == 5u)
		{
			func_01BEF8(a0);
			return;
		}
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		func_01D3EA(a0, p_d5, p_d6);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)r42;
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)((d3 & ~0xFF00u) | (r43 & 0xFF00u));
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, &ignored_2, &carry, &extend);
	if (carry && (uint8_t)*p_d4 == 3u)
	{
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_01BEA8(d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)r41;
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = LINKED(r44, *p_d4 & 0xFFFFu);
	if (carry == 0u)
	{
		func_01BEF8(a0);
		return;
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	switch ((uint32_t)(int8_t)r44)
	{
	case 3:
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_01BEA8(d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 5:
		func_01BEF8(a0);
		return;
	case 0:
	case 4:
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		func_01BF04(a0);
		return;
	case 1:
		func_01C12C(a0);
		return;
	case 2:
		func_01C136(a0);
		return;
	}
}

void func_01C12C(uint32_t a0)
{
	if (io_read8(a0 + 0x2Bu) != 0u)
		return;
	io_write8(a0 + 0x2Au, 2u);
	func_01CCD2(a0);
}

void func_01C136(uint32_t a0)
{
	if (io_read8(a0 + 0x2Bu) != 0u)
	{
		io_write8(a0 + 0x2Au, 2u);
		func_01CCD2(a0);
		return;
	}
}

void func_01C140(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01C166(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		func_01C188(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01C1A0(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_01C166(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d2 = 0;
	uint32_t d7 = 0;

	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
	if (carry == 0u)
	{
		func_01BEF8(a0);
		return;
	}
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	io_write8(a0 + 0x13u, 4u);
	d2 = (uint16_t)(r42 & 0xFFFFu);
	d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
	func_01F342(d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
}

void func_01C188(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d6 = (uint16_t)*p_d6;
	uint16_t d1 = 0, d2 = 0;
	uint32_t d6_2 = 0, ignored = 0, ignored_2 = 0;

	func_01CAE4(a0);
	if ((int16_t)io_read16(a0 + 0x7Cu) >= 0)
		return;
	d2 = (uint16_t)(r42 & 0xFFFFu);
	d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
	func_01E768(d2, d3, a0, p_d4, p_d5, &ignored, &ignored_2);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_01D7C4(d0, d1, d3, a0, p_d4, p_d5, &d6_2, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6_2 & 0xFFFFu);
}

void func_01C1A0(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
		func_01BEF8(a0);
	else
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		switch ((uint32_t)(int8_t)r44)
		{
		case 5:
			func_01BEF8(a0);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 4:
		case 6:
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			func_01C204(a0);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01C204(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 7u);
	func_01CCD2(a0);
}

void func_01C210(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 1:
		func_01C188(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01C1A0(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 0:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01C236(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_01C236(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d2 = 0;
	uint32_t d7 = 0;

	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
	if (carry == 0u)
	{
		func_01BEF8(a0);
		return;
	}
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	io_write8(a0 + 0x13u, 4u);
	d2 = (uint16_t)(r42 & 0xFFFFu);
	d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
	func_01D73C(d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
}

void func_01C258(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 2:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01C1A0(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
		break;
	case 0:
		func_01C27E(a0);
		break;
	case 1:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01D86E(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
		break;
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01C27E(uint32_t a0)
{
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x13u, 5u);
	io_write8(a0 + 0x16u, 0u);
	func_01CCD6(a0);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
}

void func_01C28E(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, &ignored, &ignored_2, &ignored_3);
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01C2B0(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
		break;
	case 1:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01C2E6(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
		break;
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01C2B0(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	func_01CCD6(a0);
	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, &d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = d4 & 0xFFFFu;
	if (carry == 0u || (uint8_t)r44 == 5u)
		func_01BEF8(a0);
	else
	{
		d4 = (d4 & ~0xFFu) | (r44 & 0xFFu);
		func_047070((uint8_t)d4, a0, *p_a5);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 5u);
		io_write8(a0 + 0x16u, 0u);
	}
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01C2E6(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d2 = 0;
	uint32_t d6 = 0, d7 = 0;

	func_047064(d0, d1, d3, a0, 0u, p_d4, p_d5, &d6, p_a5);
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		d6 = (uint16_t)d0;
		r46 = (r46 & ~0xFFFFu) | d6;
		d7 = d1;
		func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
		r44 = LINKED(r44, *p_d4 & 0xFFFFu);
		if (carry == 0u)
			func_01BEF8(a0);
		else
		{
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
			switch ((uint32_t)(int8_t)r44)
			{
			case 3:
				d2 = (uint16_t)(r42 & 0xFFFFu);
				d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
				func_01BEA8(d2, d3, a0, p_d4, p_d5, &d6, p_a5);
				break;
			case 1:
				func_01BED2(a0);
				break;
			case 2:
				func_01BEF0(a0);
				break;
			case 5:
				func_01BEF8(a0);
				break;
			case 0:
			case 4:
			case 6:
			case 7:
			case 8:
			case 9:
			case 10:
			case 11:
			case 12:
			case 13:
			case 14:
			case 15:
				func_01BF04(a0);
				break;
			}
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01C35A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d0 = *p_d0;
	uint32_t d3 = *p_d3;
	uint16_t d1 = 0;

	r41 = (r41 & ~0xFFFFu) | (uint16_t)(r41 + 0x10u);
	d3 = (d3 & ~0xFFFFu) | (uint16_t)(((d3 & ~0xFF00u) | (r43 & 0xFF00u)) + 0x10u);
	r43 = (r43 & ~0xFFFFu) | (d3 & 0xFFFFu);
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_01C386(d3, a0, &d0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 1:
		func_01C3B2((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 2:
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01C3DA(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 3:
		func_01C476(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	}
	*p_d0 = d0;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_01C386(uint32_t d3, uint32_t a0, uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d0 = (uint16_t)*p_d0;
	uint32_t d4 = *p_d4;
	uint16_t d1 = 0;
	uint32_t d0_2 = 0, d6 = 0, ignored = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, &d4, p_d5, &d6, &ignored, p_a5);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	d4 = (d4 & ~0xFFu) | (r44 & 0xFFu);
	func_047070((uint8_t)d4, a0, *p_a5);
	d0_2 = 0u;
	r40 = 0u;
	if (io_read16(a0 + 0x50u) < 0x120u)
		d0_2 = (uint8_t)(d0_2 + 1u);
	io_write8(a0 + 0x2Bu, d0_2);
	io_write8(a0 + 0x13u, 8u);
	io_write8(a0 + 0x16u, 0u);
	*p_d0 = d0_2;
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01C3B2(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint16_t d1 = 0;
	uint32_t a4 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047064(d0, d1, d3, a0, 0u, &d4, &d5, p_d6, p_a5);
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		d4 = (d4 & ~0xFFu) | 0x18u;
		if (io_read8(a0 + 0x2Bu) == 0u)
			d4 = (d4 & ~0xFFu) | (uint8_t)(0u - d4);
		d5 = (d5 & ~0xFFFFu) | 0x400u;
		r45 = d5 & 0xFFFFu;
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
		a4 = a0;
		*p_d6 = func_014904((uint8_t)d4, (uint16_t)d5, a4);
	}
	*p_d4 = d4;
	*p_d5 = d5;
}

void func_01C3DA(uint32_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d5 = *p_d5;
	uint32_t carry = 0, extend = 0;
	uint16_t d2 = 0;
	uint32_t d6 = 0, d7 = 0, ignored = 0, ignored_2 = 0;
	uint16_t stack = 0;

	d0 = (d0 & ~0xFF00u) | (r40 & 0xFF00u);
	d2 = (uint16_t)(r42 & 0xFFFFu);
	d0 = func_01C49C(d0, d2, a0);
	r40 = d0 & 0xFF00u;
	d0 = (d0 & ~0xFF00u) | r40;
	func_047064((uint16_t)d0, d1, d3, a0, 0u, p_d4, &d5, &ignored, p_a5);
	d0 = (d0 & ~0xFF00u) | (r40 & 0xFF00u);
	func_047158((uint16_t)d0, d1, d3, a0, p_d4, &d5, &d6, p_a5);
	func_01CAE4(a0);
	if ((int16_t)io_read16(a0 + 0x7Cu) < 0)
	{
		io_write8(a0 + 0x13u, 9u);
		io_write8(a0 + 0x16u, 0u);
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_01E768(d2, d3, a0, p_d4, &d5, &ignored, &ignored_2);
		d6 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | d6;
		d7 = d1;
		func_047226(d3, a0, 0u, p_d4, &d5, &d6, &d7, p_a5, &carry, &extend);
		r44 = *p_d4 & 0xFFFFu;
		if (carry)
		{
			if ((uint8_t)r44 == 0xBu || (uint8_t)r44 == 0xCu)
			{
				io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
				func_01CCD6(a0);
				io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
				d6 = 0xB0Au;
				r46 = 0xB0Au;
				if (io_read8(a0 + 0x43u) != 0xEu)
				{
					d6 = d6 >> 8;
					r46 = d6;
				}
				io_write8(a0 + 0x13u, d6);
				io_write8(a0 + 0x16u, 0u);
			}
			else if ((uint8_t)r44 < 8u && (uint8_t)r44 != 5u)
			{
				if ((uint8_t)r44 != 3u)
				{
					io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
					func_01CCD6(a0);
					io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
					d6 = 0xB0Au;
					r46 = 0xB0Au;
					if (io_read8(a0 + 0x43u) != 0xEu)
					{
						d6 = d6 >> 8;
						r46 = d6;
					}
					io_write8(a0 + 0x13u, d6);
					io_write8(a0 + 0x16u, 0u);
				}
				else
				{
					stack = (d5 & ~0xFFu) | (r45 & 0xFFu);
					d6 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
					r46 = (r46 & ~0xFFFFu) | d6;
					d7 = (uint16_t)(d1 - 8u);
					func_047226(d3, a0, 0u, p_d4, &d5, &d6, &d7, p_a5, &carry, &extend);
					r44 = *p_d4 & 0xFFFFu;
					if (carry == 0u || (uint8_t)r44 != 3u)
					{
						d5 = (d5 & ~0xFFFFu) | stack;
						r45 = d5 & 0xFFFFu;
						io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
						func_01CCD6(a0);
						io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
						d6 = 0xB0Au;
						r46 = 0xB0Au;
						if (io_read8(a0 + 0x43u) != 0xEu)
						{
							d6 = d6 >> 8;
							r46 = d6;
						}
						io_write8(a0 + 0x13u, d6);
						io_write8(a0 + 0x16u, 0u);
					}
					else
					{
						d5 = (d5 & ~0xFFFFu) | stack;
						r45 = d5 & 0xFFFFu;
					}
				}
			}
		}
	}
	*p_d5 = d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01C476(uint32_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0, d2 = 0;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0;

	d0 = (d0 & ~0xFF00u) | (r40 & 0xFF00u);
	d2 = (uint16_t)(r42 & 0xFFFFu);
	d0 = func_01C49C(d0, d2, a0);
	r40 = d0 & 0xFF00u;
	d0 = (d0 & ~0xFF00u) | r40;
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047064((uint16_t)d0, d1, d3, a0, 0u, p_d4, p_d5, &ignored, p_a5);
	d0 = (d0 & ~0xFF00u) | (r40 & 0xFF00u);
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4((uint16_t)d0, d1, d3, a0, p_d4, p_d5, &d6, &ignored_2, p_a5);
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
		io_write8(a0 + 0x75u, 0u);
		io_write8(a0 + 6u, 8u);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

uint32_t func_01C49C(uint32_t d0, uint16_t d2, uint32_t a0)
{
	uint16_t d6 = 0;

	d6 = 0x10u;
	if (io_read8(a0 + 0x2Bu) != 0u)
		d6 = (uint16_t)(0u - d6);
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + d6);
	d2 -= d6;
	d6 = 0xFu;
	if (io_read8(a0 + 0x2Bu) == 0u)
		d6 = (uint16_t)(0u - d6);
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + d6);
	r42 = (uint16_t)(d2 + d6);
	return d0;
}

void func_01C4BE(uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t a6 = 0, ignored = 0;

	a6 = box_01c4d0_ADDRESS;
	*p_a5 = code_table_01c4d8_ADDRESS;
	func_01CB14(a0, a6, &ignored, &d3, p_d4, p_d5, p_d6, p_a5);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_01C4FC(void)
{
}

void func_01C4FE(void)
{
}

void func_01C500(uint8_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_01C520(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		func_01C540(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		*p_d6 = r46 & ~0xFFFFu;
		func_01C6BC(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_01C520(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	func_01C950(a0);
	if (io_read8(a0 + 0x40u) == 0u)
		io_write8(a0 + 0x13u, 5u);
	else
		io_write8(a0 + 0x13u, 0xBu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01C540(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		if (io_read8(a0 + 0x40u) == 0u)
			io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
		else
			io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x74u, 0x3Fu);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01C574(uint8_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_01C59C(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		func_01C5D6(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		func_01C5F4(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 3:
		func_01C65C(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 4:
		*p_d6 = r46 & ~0xFFFFu;
		func_01C6BC(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_01C59C(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint8_t d7 = 0;
	uint16_t d1 = 0;
	uint32_t d6 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	func_01C950(a0);
	d7 = 0x40u;
	if ((io_read8(a0 + 0x6Fu) & 0x80u) != 0u)
		d7 = (uint8_t)(0u - d7);
	io_write8(a0 + 0x26u, d7);
	if (io_read8(a0 + 0x40u) == 0u)
	{
		io_write8(a0 + 0x126u, d7);
		io_write8(a0 + 0x13u, 6u);
	}
	else
	{
		io_write8(a0 + 0xA6u, d7);
		io_write8(a0 + 0x13u, 0xCu);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01C5D6(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		func_01C934(a0);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01C5F4(uint8_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint32_t a4 = 0, d7 = 0, ignored = 0;
	uint16_t stack = 0, saved_r44 = 0;

	func_01CAE4(a0);
	if ((int8_t)io_read8(a0 + 0x7Cu) >= 0)
		func_01C656(d0, d3, a0, &d4, &d5, &d6, p_a5);
	else
	{
		func_01C656(d0, d3, a0, &d4, &d5, &d6, &ignored);
		d6 = (d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | (d6 & 0xFFFFu);
		d7 = palettes_00fff0_ADDRESS;
		func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
		r44 = (r44 & ~0xFFFFu) | (d4 & 0xFFFFu);
		if (carry && (uint8_t)r44 < 8u)
		{
			io_write16(a0 + 0x78u, 0u);
			saved_r44 = r44;
			stack = (d5 & ~0xFFu) | (r45 & 0xFFu);
			d6 = (d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
			r46 = (r46 & ~0xFFFFu) | (d6 & 0xFFFFu);
			d7 = 0xFFE8u;
			func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
			if (carry == 0u || (uint8_t)d4 != 3u)
			{
				d4 = (int16_t)saved_r44;
				d5 = (int16_t)stack;
				io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + d5);
				func_01CCD6(a0);
				func_01C934(a0);
				io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
				io_write16(a0 + 0x7Eu, 0xFFC0u);
				d4 &= ~0xFFu;
				d5 = (d5 & ~0xFFFFu) | 0x240u;
				r45 = d5 & 0xFFFFu;
				a4 = a0;
				d6 = func_014904((uint8_t)d4, (uint16_t)d5, a4);
			}
			else
			{
				d4 = (int16_t)saved_r44;
				r44 = d4;
				d5 = (int16_t)stack;
				r45 = d5;
			}
		}
	}
	*p_d4 = d4;
	*p_d5 = d5;
	*p_d6 = d6;
}

void func_01C656(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	func_01E45E(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01C65C(uint8_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d5 = *p_d5;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;
	uint16_t stack = 0;

	func_01C656(d0, d3, a0, p_d4, &d5, &d6, p_a5);
	func_01CAE4(a0);
	if ((int8_t)io_read8(a0 + 0x7Cu) < 0)
	{
		d6 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | d6;
		d7 = palettes_00fff0_ADDRESS;
		func_047226(d3, a0, 0u, p_d4, &d5, &d6, &d7, p_a5, &carry, &extend);
		r44 = *p_d4 & 0xFFFFu;
		if (carry && (uint8_t)r44 < 8u)
		{
			if ((uint8_t)r44 != 3u)
			{
				io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
				func_01CCD6(a0);
				func_01C934(a0);
				io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
				io_write16(a0 + 0x74u, 0x3Fu);
			}
			else
			{
				stack = (d5 & ~0xFFu) | (r45 & 0xFFu);
				d6 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
				r46 = (r46 & ~0xFFFFu) | d6;
				d7 = 0xFFE8u;
				func_047226(d3, a0, 0u, p_d4, &d5, &d6, &d7, p_a5, &carry, &extend);
				r44 = *p_d4 & 0xFFFFu;
				if (carry == 0u || (uint8_t)r44 != 3u)
				{
					d5 = (d5 & ~0xFFFFu) | stack;
					r45 = d5 & 0xFFFFu;
					io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
					func_01CCD6(a0);
					func_01C934(a0);
					io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
					io_write16(a0 + 0x74u, 0x3Fu);
				}
				else
				{
					d5 = (d5 & ~0xFFFFu) | stack;
					r45 = d5 & 0xFFFFu;
				}
			}
		}
	}
	*p_d5 = d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01C6BC(uint8_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint8_t d7 = 0;
	uint16_t t1 = 0;

	func_01C656(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
	d6 = LINKED(d6, io_read16(a0 + 0x74u));
	d7 = (uint8_t)(uint16_t)d6;
	d6 = LINKED(d6, (uint16_t)d6 >> 4);
	d6 = LINKED(d6, (uint16_t)(d6 << 1));
	d6 = LINKED(d6, bit_masks_01e57a[(uint16_t)d6 / 2u]);
	if ((d6 & shl32(1u, (int)(d7 & 0xFu))) != 0u)
	{
		io_write8(a0 + 2u, io_read8(a0 + 2u) | 0x80u);
		if (io_read8(a0 + 0x40u) == 0u)
			io_write8(a0 + 0x102u, io_read8(a0 + 0x102u) | 0x80u);
		else
			io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) | 0x80u);
	}
	else
	{
		io_write8(a0 + 2u, io_read8(a0 + 2u) & 0x7Fu);
		if (io_read8(a0 + 0x40u) == 0u)
			io_write8(a0 + 0x102u, io_read8(a0 + 0x102u) & 0x7Fu);
		else
			io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) & 0x7Fu);
	}
	t1 = io_read16(a0 + 0x74u);
	io_write16(a0 + 0x74u, t1 - 1u);
	if (t1 == 0u)
	{
		io_write16(a0 + 2u, 0u);
		io_write16(a0 + 0x60u, 0u);
		io_write16(a0, 0u);
		io_write16(a0 + 6u, 0u);
	}
	r46 = d6 & 0xFFu;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01C716(uint8_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_01C73E(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		func_01C766(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		func_01C79C(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 3:
		func_01C81E(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 4:
		*p_d6 = r46 & ~0xFFFFu;
		func_01C888(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}
