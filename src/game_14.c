/**
 *    Name:        game_14.c
 *    Description: the game's functions, part 14 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    30-11-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

void func_0249C2(uint32_t a0)
{
	if ((int8_t)io_read8(a0 + 0x31u) < 0)
	{
		io_write8(a0 + 0x31u, 1u);
		io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
		io_write8(a0 + 0x60u, 0u);
	}
}

void func_0249D8(uint32_t a0)
{
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 0x10u);
	io_write8(a0 + 0x13u, 0u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
}

void func_0249EE(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(handlers_0249f8, 0xCu + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_024A4E_ADDRESS:
		*p_d4 = func_024A4E(a0);
		break;
	case func_024AE6_ADDRESS:
		func_024AE6();
		break;
	case func_024AE8_ADDRESS:
		func_024AE8(a0);
		break;
	case func_024B12_ADDRESS:
		func_024B12(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_024B62_ADDRESS:
		func_024B62(a0);
		break;
	}
}

void func_024A0E(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024a18, 0xCu + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_024A62_ADDRESS:
		*p_d4 = func_024A62(a0);
		break;
	case func_024AE6_ADDRESS:
		func_024AE6();
		break;
	case func_024AE8_ADDRESS:
		func_024AE8(a0);
		break;
	case func_024B12_ADDRESS:
		func_024B12(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_024B62_ADDRESS:
		func_024B62(a0);
		break;
	}
}

void func_024A2E(uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t d1 = *p_d1;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024a38, 0xCu + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_024A76_ADDRESS:
		*p_d4 = func_024A76(a0);
		break;
	case func_024AAC_ADDRESS:
		func_024AAC(a0, &d1, p_d3, p_d4, p_d5, p_d6, p_a1, p_a5);
		break;
	case func_024AE8_ADDRESS:
		func_024AE8(a0);
		break;
	case func_024B12_ADDRESS:
		func_024B12(*p_d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_024B62_ADDRESS:
		func_024B62(a0);
		break;
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
}

uint32_t func_024A4E(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write8(a0 + 6u, 8u);
	io_write8(a0 + 0x13u, 8u);
	a6 = part_records_024a9c_ADDRESS;
	io_write32(a0 + 0x4Cu, 0x38F64u);
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

uint32_t func_024A62(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write8(a0 + 6u, 8u);
	io_write8(a0 + 0x13u, 0x1Au);
	a6 = part_records_024a9c_ADDRESS;
	io_write32(a0 + 0x4Cu, 0x38F64u);
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

uint32_t func_024A76(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write8(a0 + 6u, 8u);
	io_write8(a0 + 0x13u, 0x1Eu);
	a6 = part_records_024aa4_ADDRESS;
	io_write32(a0 + 0x4Cu, 0x38F64u);
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_024AAC(uint32_t a0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint16_t d7 = 0;
	uint32_t d1 = 0, d6 = 0;

	d6 = 0u;
	d7 = 0xFFEFu;
	func_0125E8((uint16_t)d6, d7, a0, &d1, p_d3, &d4, &d5, p_a5, &zero, &negative, &overflow, &carry, &extend);
	if (carry)
	{
		io_write32(a0 + 0x40u, *p_a5);
		func_024AE6();
	}
	else
	{
		io_write8(a0 + 0x31u, 0xFFu);
		if (io_read32(a0 + 0x40u) != 0u)
		{
			*p_a1 = io_read32(a0 + 0x40u);
			d6 = io_read8(a0 + 0x61u);
			d6 = d6 & ~0xFu;
			io_write8(a0 + 0x61u, (mem_read8(*p_a1 + 0x61u) & 0xFu) | d6);
		}
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d4 = (*p_d4 & 0xFFFF0000u) | (d4 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = d6;
}

void func_024AE6(void)
{
}

void func_024AE8(uint32_t a0)
{
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 0x80u);
	io_write16(a0 + 0x62u, 0xFFFFu);
	io_write16(a0 + 0xAu, io_read16(a0 + 0x62u));
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write16(a0 + 0x7Eu, 0xFFD0u);
	io_write8(a0 + 6u, 0x40u);
}

void func_024B12(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t carry = 0, extend = 0;
	uint32_t a4 = 0, d7 = 0;

	func_01CAE4(a0);
	*p_d6 = 0u;
	d7 = palettes_00fff0_ADDRESS;
	func_047226(d3, a0, a2, 0u, &d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	if (carry)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + *p_d5);
		func_01CCD6(a0);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
		func_024B68(a0);
		io_write8(a0 + 0x6Eu, 4u);
		d4 = (d4 & ~0xFFu) | 0x10u;
		if ((int8_t)io_read8(a0 + 0x26u) < 0)
			d4 = (d4 & ~0xFFFFu) | (uint16_t)(0u - d4);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
		*p_d5 = (*p_d5 & ~0xFFFFu) | 0x280u;
		a4 = a0;
		*p_d4 = d4;
		func_014904((uint16_t)*p_d5, a4, p_d4, p_d6);
		return;
	}
	*p_d4 = d4;
}

void func_024B62(uint32_t a0)
{
	func_01CAE4(a0);
}

void func_024B68(uint32_t a0)
{
	uint8_t d7 = 0;

	if (io_read8(a0 + 0x20u) == 0xCEu)
	{
		d7 = 0x50u;
		func_00B18C(d7, 0u);
		return;
	}
	d7 = 0x23u;
	func_00B18C(d7, 0u);
}

uint32_t func_024B84(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024b8e, 0x4u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_024B9C_ADDRESS:
		return func_024B9C(a0);
	case func_024BCA_ADDRESS:
		func_024BCA();
		return d4;
	}
	unreachable();
}

uint32_t func_024B9C(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write8(a0 + 6u, 8u);
	io_write8(a0 + 0x13u, 0x1Cu);
	io_write32(a0 + 0x4Cu, 0x38F64u);
	a6 = type_minus_62_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_024BCA(void)
{
}

uint32_t func_024BCC(uint32_t d4, uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		return func_024BE0(a0);
	case 4:
		func_024C42();
		return d4;
	}
	unreachable();
}

uint32_t func_024BE0(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x38F64u);
	io_write8(a0 + 0x13u, 0x12u);
	a6 = type_minus_46_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 2u);
	io_write8(a0 + 0x86u, 2u);
	io_write8(a0 + 0x106u, 2u);
	io_write8(a0 + 0x186u, 2u);
	io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) - 6u);
	unk_10615C = a0;
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_024C42(void)
{
}

uint32_t func_024C44(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024c4e, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_024C60_ADDRESS:
		return func_024C60(a0);
	case func_024C8E_ADDRESS:
		func_024C8E(a0);
		return d4;
	case func_024C9E_ADDRESS:
		func_024C9E();
		return d4;
	}
	unreachable();
}

uint32_t func_024C60(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x38F64u);
	io_write8(a0 + 0x13u, 0x1Du);
	a6 = type_minus_67_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 8u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_024C8E(uint32_t a0)
{
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0xDFu);
	func_024C9E();
}

void func_024C9E(void)
{
}

uint32_t func_024CA0(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024caa, 0x4u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_024CB8_ADDRESS:
		return func_024CB8(a0);
	case func_024CE8_ADDRESS:
		func_024CE8();
		return d4;
	}
	unreachable();
}

uint32_t func_024CB8(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x38F64u);
	io_write8(a0 + 0x13u, 0x20u);
	a6 = type_minus_73_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_024CE8(void)
{
}

void func_024CEA(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t a1 = *p_a1;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024cf4, 0x18u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_024D6E_ADDRESS:
		*p_d4 = func_024D6E(a0);
		break;
	case func_024DD8_ADDRESS:
		a1 = func_024DD8(a0, a1);
		break;
	case func_024E5A_ADDRESS:
		func_024E5A(a0);
		break;
	case func_024E7A_ADDRESS:
		func_024E7A(a0, p_d1, p_d2, p_d3, p_d5, p_d6, &a1, p_a2, p_a5);
		break;
	case func_024EDA_ADDRESS:
		func_024EDA(a0);
		break;
	case func_024EFA_ADDRESS:
		func_024EFA(a0);
		break;
	case func_024F24_ADDRESS:
		func_024F24(*p_d3, a0, *p_a2, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_024F72_ADDRESS:
		a1 = func_024F72(a0, a1);
		break;
	}
	*p_a1 = a1;
}

void func_024D16(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t a1 = *p_a1;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024d20, 0x18u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_024D7A_ADDRESS:
		*p_d4 = func_024D7A(a0);
		break;
	case func_024DD8_ADDRESS:
		a1 = func_024DD8(a0, a1);
		break;
	case func_024E5A_ADDRESS:
		func_024E5A(a0);
		break;
	case func_024E7A_ADDRESS:
		func_024E7A(a0, p_d1, p_d2, p_d3, p_d5, p_d6, &a1, p_a2, p_a5);
		break;
	case func_024EDA_ADDRESS:
		func_024EDA(a0);
		break;
	case func_024EFA_ADDRESS:
		func_024EFA(a0);
		break;
	case func_024F24_ADDRESS:
		func_024F24(*p_d3, a0, *p_a2, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_024F72_ADDRESS:
		a1 = func_024F72(a0, a1);
		break;
	}
	*p_a1 = a1;
}

void func_024D42(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t a1 = *p_a1;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024d4c, 0x18u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_024D80_ADDRESS:
		*p_d4 = func_024D80(a0);
		break;
	case func_024DEE_ADDRESS:
		a1 = func_024DEE(a0, a1);
		break;
	case func_024E6A_ADDRESS:
		func_024E6A(a0);
		break;
	case func_024E7A_ADDRESS:
		func_024E7A(a0, p_d1, p_d2, p_d3, p_d5, p_d6, &a1, p_a2, p_a5);
		break;
	case func_024EEA_ADDRESS:
		func_024EEA(a0);
		break;
	case func_024EFA_ADDRESS:
		func_024EFA(a0);
		break;
	case func_024F24_ADDRESS:
		func_024F24(*p_d3, a0, *p_a2, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_024F72_ADDRESS:
		a1 = func_024F72(a0, a1);
		break;
	}
	*p_a1 = a1;
}

uint32_t func_024D6E(uint32_t a0)
{
	uint8_t d0 = 0;

	io_write8(a0 + 0x2Bu, 1u);
	d0 = 0x23u;
	return func_024D8A(d0, a0);
}

uint32_t func_024D7A(uint32_t a0)
{
	uint8_t d0 = 0;

	d0 = 0x23u;
	return func_024D8A(d0, a0);
}

uint32_t func_024D80(uint32_t a0)
{
	uint8_t d0 = 0;

	d0 = 0x24u;
	io_write8(a0 + 0x18u, 1u);
	return func_024D8A(d0, a0);
}

uint32_t func_024D8A(uint8_t d0, uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x38F64u);
	io_write8(a0 + 0x13u, d0);
	io_write8(a0 + 6u, 0x10u);
	io_write8(a0 + 0x86u, 0x10u);
	io_write8(a0 + 0x106u, 0x10u);
	a6 = type_minus_80_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 0x72u, 0xC0u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

uint32_t func_024DD8(uint32_t a0, uint32_t a1)
{
	func_024DDE(a0);
	func_024E10(a0);
	if (unk_106158 != 0u)
	{
		a1 = unk_106158;
		if (mem_read8(a1 + 0x41u) == 1u)
			io_write8(a0 + 0x31u, 0xFDu);
	}
	return a1;
}

void func_024DDE(uint32_t a0)
{
	if (unk_1060AD != 0u)
		io_write8(a0 + 0x60u, 0x40u);
}

uint32_t func_024DEE(uint32_t a0, uint32_t a1)
{
	func_024DDE(a0);
	func_024E38(a0);
	if (unk_106158 != 0u)
	{
		a1 = unk_106158;
		if (mem_read8(a1 + 0x41u) == 1u)
			io_write8(a0 + 0x31u, 0xFDu);
	}
	return a1;
}

void func_024E10(uint32_t a0)
{
	uint16_t d0 = 0;

	d0 = io_read8(a0 + 0x72u);
	if (d0 < io_read16(a0 + 0xAu))
		return;
	if (d0 == 0xC0u)
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
	io_write8(a0 + 0x72u, io_read8(a0 + 0x72u) - 0x20u);
}

void func_024E38(uint32_t a0)
{
	uint16_t d0 = 0;

	d0 = io_read8(a0 + 0x72u);
	if (d0 < io_read16(a0 + 0xAu))
		return;
	if (d0 == 0xC0u)
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	io_write8(a0 + 0x72u, io_read8(a0 + 0x72u) - 0x20u);
}

void func_024E5A(uint32_t a0)
{
	io_write8(a0 + 0x13u, 0x25u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
}

void func_024E6A(uint32_t a0)
{
	io_write8(a0 + 0x13u, 0x26u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
}

void func_024E7A(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t a6 = 0, d6 = 0, d7 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0;

	mem_write8(unk_106158 + 0x41u, 1u);
	a6 = data_024eca_ADDRESS;
	d6 = 0xC8u;
	d7 = 0x20u;
	func_00C382(a6, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &d6, &d7, &ignored_6, &ignored_7, &ignored_8);
	a6 = data_024ed4_ADDRESS;
	d6 = 0xC8u;
	d7 = 0xE0u;
	func_00C382(a6, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &d6, &d7, &ignored_6, &ignored_7, &ignored_8);
	a6 = data_024ed4_ADDRESS;
	d6 = 0x128u;
	d7 = 0xE0u;
	func_00C382(a6, &ignored, p_d1, p_d2, p_d3, p_d5, &d6, &d7, p_a1, p_a2, p_a5);
	io_write8(a0 + 0x31u, 0xFAu);
	*p_d6 = d6;
}

void func_024EDA(uint32_t a0)
{
	io_write8(a0 + 0x13u, 0x27u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
}

void func_024EEA(uint32_t a0)
{
	io_write8(a0 + 0x13u, 0x28u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
}

void func_024EFA(uint32_t a0)
{
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 0x80u);
	io_write16(a0 + 0x7Eu, 0xFFD0u);
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0x86u, 0x40u);
	io_write8(a0 + 0x106u, 0x40u);
	io_write8(a0 + 0x72u, 8u);
}

void func_024F24(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d7 = 0;
	uint8_t t1 = 0;

	func_01CAE4(a0);
	if (io_read8(a0 + 0x72u) != 0u)
	{
		t1 = io_read8(a0 + 0x72u);
		io_write8(a0 + 0x72u, t1 - 1u);
		if (t1 == 1u)
		{
			*p_d6 = 0u;
			d7 = palettes_00fff0_ADDRESS;
			func_047226(d3, a0, a2, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
			if (carry && (*p_d4 & 0x800u) == 0u)
			{
				io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + *p_d5);
				func_01CCD6(a0);
				io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
				io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
				io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
				io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
				io_write8(a0 + 0x6Eu, 4u);
			}
		}
		return;
	}
	*p_d6 = 0u;
	d7 = palettes_00fff0_ADDRESS;
	func_047226(d3, a0, a2, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	if (carry && (*p_d4 & 0x800u) == 0u)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + *p_d5);
		func_01CCD6(a0);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
		io_write8(a0 + 0x6Eu, 4u);
	}
}

uint32_t func_024F72(uint32_t a0, uint32_t a1)
{
	uint32_t a1_2 = 0, ignored = 0;

	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return a1;
	func_0239FE(a0, &ignored, &a1_2);
	return a1_2;
}

void func_024F80(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024f8a, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_024F9C_ADDRESS:
		*p_d4 = func_024F9C(a0);
		return;
	case func_024FE6_ADDRESS:
		func_024FE6(a0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a5);
		return;
	case func_024FF8_ADDRESS:
		func_024FF8(a0, p_d2, p_d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		return;
	case func_025056_ADDRESS:
		func_025056(a0, p_d1, p_d2, p_d3, p_d5, p_d6, p_a1, p_a2, p_a5);
		return;
	}
}

uint32_t func_024F9C(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x38F64u);
	io_write8(a0 + 0x13u, 0x29u);
	io_write8(a0 + 6u, 2u);
	io_write8(a0 + 0x86u, 2u);
	io_write8(a0 + 0x106u, 2u);
	a6 = type_minus_81_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_024FE6(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = (uint16_t)*p_d1;
	uint16_t d2 = (uint16_t)*p_d2;
	uint16_t d3 = (uint16_t)*p_d3;
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t a4 = 0, d1_2 = 0, d2_2 = 0, d3_2 = 0;

	if (io_read16(a0 + 0x50u) >= 0x198u)
		return;
	a4 = a0;
	func_0126D8(a4, &d1_2, &d2_2, &d3_2, &d4, &d5, &d6, p_a5);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1_2 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2_2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3_2 & 0xFFFFu);
	*p_d4 = (*p_d4 & 0xFFFF0000u) | (d4 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_024FF8(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint32_t a4 = 0, a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write8(a0 + 0x72u, 0xCu);
	unk_104317 = 1u;
	unk_104318 = 1u;
	a6 = child_script_02503e_ADDRESS;
	a4 = a0;
	func_013D4E(a4, &ignored, &d2, &d3, p_d4, p_d5, p_d6, &ignored_2, p_a2, &ignored_3, &ignored_4, &a6, &extend);
	a6 = 0x25046u;
	a4 = a0;
	func_013D4E(a4, &ignored, &d2, &d3, p_d4, p_d5, p_d6, &ignored_2, p_a2, &ignored_3, &ignored_4, &a6, &extend);
	a6 = 0x2504Eu;
	a4 = a0;
	func_013D4E(a4, &ignored, &d2, &d3, p_d4, p_d5, p_d6, &ignored_2, p_a2, &ignored_3, p_a5, &a6, &extend);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_025056(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint8_t d0 = 0, d7 = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 != 1u)
		return;
	a6 = data_0250c2_ADDRESS;
	*p_d6 = 0u;
	d7 = 0x10u;
	func_0250B4(d7, a0, a6, &ignored, &ignored_2, p_d5, p_d6, p_a2, &ignored_3);
	a6 = data_0250d0_ADDRESS;
	*p_d6 = 0x60u;
	d7 = 0xD0u;
	func_0242F2(d7, a0, &ignored_4, &ignored_5, &ignored, p_d3, p_d5, p_d6, &ignored_6, p_a5, &a6);
	func_0239FE(a0, &ignored_7, &ignored_6);
	unk_104317 = 0u;
	d0 = 1u;
	*p_d2 = 0x20u;
	func_025092(d0, (uint8_t)*p_d2, p_d1, p_a1);
}

void func_025092(uint8_t d0, uint8_t d2, uint32_t *p_count, uint32_t *p_a1)
{
	uint32_t a1 = 0, count = 0;
	uint16_t t1 = 0;

	count = 3u;
	a1 = SPRITE_RAM + 0x1C80u;
	do
	{
		if (io_read8(a1 + 2u) != 0u)
			io_write8(a1 + 0xFAu, d0);
		a1 += 0x300u;
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	unk_106118 |= d2;
	*p_count = count;
	*p_a1 = a1;
}

void func_0250B4(uint32_t d7, uint32_t a0, uint32_t a6, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	*p_d6 = (uint16_t)(*p_d6 + io_read16(a0 + 0x50u));
	d7 = (uint16_t)(d7 + io_read16(a0 + 0x54u));
	func_00C382(a6, &ignored, &ignored_2, p_d2, p_d3, p_d5, p_d6, &d7, &ignored_3, p_a2, p_a5);
}

void func_0250D6(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0250e0, 0xCu + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_0250F6_ADDRESS:
		*p_d4 = func_0250F6(a0);
		return;
	case func_025164_ADDRESS:
		func_025164(a0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a5);
		return;
	case func_02516C_ADDRESS:
		func_02516C(a0, p_d2, p_d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		return;
	case func_0251B4_ADDRESS:
		func_0251B4(a0, p_d1, p_d2, p_d3, p_d5, p_d6, p_a1, p_a2, p_a5);
		return;
	case func_025230_ADDRESS:
		*p_a1 = func_025230(a0, *p_a1);
		return;
	}
}

uint32_t func_0250F6(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((uint16_t)(unk_106186 >> 16u) - (uint16_t)(unk_106016 >> 16u)));
	unk_10615C = a0;
	io_write32(a0 + 0x4Cu, 0x38F64u);
	io_write8(a0 + 0x13u, 0x2Au);
	io_write8(a0 + 6u, 2u);
	io_write8(a0 + 0x86u, 2u);
	io_write8(a0 + 0x106u, 2u);
	io_write8(a0 + 0x186u, 2u);
	a6 = type_minus_82_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_025164(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t a4 = 0, d1 = 0, d2 = 0, d3 = 0;

	a4 = a0;
	func_0126D8(a4, &d1, &d2, &d3, &d4, &d5, &d6, p_a5);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_d4 = (*p_d4 & 0xFFFF0000u) | (d4 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02516C(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint32_t a4 = 0, a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write8(a0 + 0x72u, 0xCu);
	unk_104317 = 1u;
	unk_104318 = 1u;
	a6 = child_script_0251a4_ADDRESS;
	a4 = a0;
	func_013D4E(a4, &ignored, &d2, &d3, p_d4, p_d5, p_d6, &ignored_2, p_a2, &ignored_3, &ignored_4, &a6, &extend);
	a6 = 0x251ACu;
	a4 = a0;
	func_013D4E(a4, &ignored, &d2, &d3, p_d4, p_d5, p_d6, &ignored_2, p_a2, &ignored_3, p_a5, &a6, &extend);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_0251B4(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint8_t d0 = 0, d7 = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(a0 + 2u, io_read8(a0 + 2u) & 0x7Fu);
	io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) & 0x7Fu);
	io_write8(a0 + 0x102u, io_read8(a0 + 0x102u) & 0x7Fu);
	io_write8(a0 + 0x182u, io_read8(a0 + 0x182u) & 0x7Fu);
	a6 = data_02520a_ADDRESS;
	*p_d6 = palettes_00ff70_ADDRESS;
	d7 = 0xC8u;
	func_0250B4(d7, a0, a6, &ignored, &ignored_2, &ignored_3, p_d6, &ignored_4, &ignored_5);
	a6 = data_025216_ADDRESS;
	*p_d6 = 0x10u;
	d7 = 0x28u;
	func_0250B4(d7, a0, a6, &ignored, p_d3, p_d5, p_d6, p_a2, p_a5);
	unk_104317 = 0u;
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
	d0 = 2u;
	*p_d2 = 0x10u;
	func_025092(d0, (uint8_t)*p_d2, p_d1, p_a1);
}

uint32_t func_025230(uint32_t a0, uint32_t a1)
{
	uint32_t ignored = 0;

	if ((unk_106118 & 0x10u) == 0u)
	{
		unk_10615C = 0u;
		func_0239FE(a0, &ignored, &a1);
	}
	return a1;
}

void func_025248(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025252, 0x4u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_02527E_ADDRESS:
		*p_d4 = func_02527E(a0);
		break;
	case func_0252BA_ADDRESS:
		func_0252BA(a0);
		break;
	case func_0252EA_ADDRESS:
		func_0252EA(a0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a5);
		break;
	}
}

void func_025260(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_02526a, 0x4u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_025278_ADDRESS:
		*p_d4 = func_025278(a0);
		break;
	case func_0252BA_ADDRESS:
		func_0252BA(a0);
		break;
	case func_0252EA_ADDRESS:
		func_0252EA(a0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a5);
		break;
	}
}

uint32_t func_025278(uint32_t a0)
{
	io_write8(a0 + 0x40u, 1u);
	return func_02527E(a0);
}

uint32_t func_02527E(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x38F64u);
	io_write8(a0 + 0x13u, 0x2Cu);
	io_write8(a0 + 6u, 0x10u);
	io_write8(a0 + 0x86u, 0x10u);
	a6 = part_records_0252aa_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_0252BA(uint32_t a0)
{
	if (io_read16(a0 + 0x50u) < 0x180u)
		io_write8(a0 + 0x60u, 0x40u);
	io_write8(a0 + 0x72u, io_read8(a0 + 0x72u) + 1u);
	if ((io_read8(a0 + 0x72u) & 7u) < 4u)
	{
		io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) & 0x7Fu);
		return;
	}
	io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) | 0x80u);
}

void func_0252EA(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t extend = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, ignored = 0, ignored_10 = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0, ignored_9 = 0;

	unk_1061AA = io_read8(a0 + 0x61u) & 0xFu;
	a6 = child_script_0253da_ADDRESS;
	a4 = a0;
	func_013D4E(a4, &ignored, &ignored_2, &ignored_3, p_d4, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &ignored_8, &ignored_9, &a6, &extend);
	a6 = 0x253E2u;
	a4 = a0;
	func_013D4E(a4, &ignored, &ignored_2, &ignored_3, p_d4, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &ignored_8, &ignored_9, &a6, &extend);
	a6 = 0x253EAu;
	a4 = a0;
	func_013D4E(a4, &ignored, &ignored_2, &ignored_3, p_d4, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &ignored_8, &ignored_9, &a6, &extend);
	a6 = 0x253FAu;
	a4 = a0;
	func_013D4E(a4, &ignored, &ignored_2, &ignored_3, p_d4, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &ignored_8, &ignored_9, &a6, &extend);
	a6 = 0x25402u;
	a4 = a0;
	func_013D4E(a4, &ignored, &ignored_2, &ignored_3, p_d4, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &ignored_8, &ignored_9, &a6, &extend);
	a6 = 0x2540Au;
	a4 = a0;
	func_013D4E(a4, &ignored, &ignored_2, &ignored_3, p_d4, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &ignored_8, &ignored_9, &a6, &extend);
	a6 = 0x25412u;
	a4 = a0;
	func_013D4E(a4, &ignored, &ignored_2, &ignored_3, p_d4, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &ignored_8, &ignored_9, &a6, &extend);
	if (io_read8(a0 + 0x40u) != 0u)
	{
		a6 = 0x25422u;
		a4 = a0;
		func_013D4E(a4, &ignored, &ignored_2, &ignored_3, p_d4, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &ignored_8, &ignored_9, &a6, &extend);
		a6 = data_025444_ADDRESS;
		*p_d6 = 0xFFC0u;
		d7 = 0x88u;
		func_0253CC(d7, a0, a6, p_d1, p_d2, p_d3, p_d5, p_d6, p_a2, p_a5);
		func_0239FE(a0, &ignored_6, p_a1);
		return;
	}
	a6 = 0x253F2u;
	a4 = a0;
	func_013D4E(a4, &ignored, &ignored_2, &ignored_3, p_d4, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &ignored_8, &ignored_9, &a6, &extend);
	a6 = 0x2541Au;
	a4 = a0;
	func_013D4E(a4, &ignored, &ignored_2, &ignored_3, p_d4, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &ignored_8, &ignored_9, &a6, &extend);
	a6 = data_02542a_ADDRESS;
	*p_d6 = 0xFFC0u;
	d7 = 0x88u;
	func_0253CC(d7, a0, a6, &ignored_10, &ignored_2, &ignored_3, &ignored_4, p_d6, &ignored_7, &ignored_9);
	a6 = data_02543e_ADDRESS;
	*p_d6 = 0xFFE0u;
	d7 = 0x28u;
	func_0253CC(d7, a0, a6, p_d1, p_d2, p_d3, p_d5, p_d6, p_a2, p_a5);
	func_0239FE(a0, &ignored_6, p_a1);
}

void func_0253CC(uint8_t d7, uint32_t a0, uint32_t a6, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	*p_d6 = (uint16_t)(*p_d6 + io_read16(a0 + 0x50u));
	d7 += io_read16(a0 + 0x54u);
	func_00C388(d7, a6, p_d1, p_d2, p_d3, p_d5, p_d6, p_a2, p_a5);
}

uint32_t func_025458(uint32_t d4, uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		return func_02546C(a0);
	case 4:
		func_0254B8(a0);
		return d4;
	}
	unreachable();
}

uint32_t func_02546C(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x38F64u);
	io_write8(a0 + 0x13u, 0x2Eu);
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0xFu, 0x20u);
	a6 = type_minus_86_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write16(a0 + 0x78u, 0xFE00u);
	io_write16(a0 + 0x7Cu, 0x600u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	io_write8(a0 + 0x32u, 2u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_0254B8(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x32u);
	io_write8(a0 + 0x32u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0xFu, io_read8(a0 + 0xFu) + 1u);
		io_write8(a0 + 0x32u, 2u);
	}
	func_01CAE4(a0);
}

uint32_t func_0254D0(uint32_t d4, uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 4:
		func_0254B8(a0);
		return d4;
	case 0:
		return func_0254E4(a0);
	}
	unreachable();
}

uint32_t func_0254E4(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x38F64u);
	io_write8(a0 + 0x13u, 0x2Fu);
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0xFu, 0x20u);
	a6 = type_minus_87_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write16(a0 + 0x78u, 0x200u);
	io_write16(a0 + 0x7Cu, 0x500u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	io_write8(a0 + 0x32u, 2u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

uint32_t func_025530(uint32_t d4, uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 4:
		func_0254B8(a0);
		return d4;
	case 0:
		return func_025544(a0);
	}
	unreachable();
}

uint32_t func_025544(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x38F64u);
	io_write8(a0 + 0x13u, 0x30u);
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0xFu, 0x20u);
	a6 = type_minus_88_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write16(a0 + 0x78u, 0xFF00u);
	io_write16(a0 + 0x7Cu, 0x600u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	io_write8(a0 + 0x32u, 2u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

uint32_t func_025590(uint32_t d4, uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 4:
		func_0254B8(a0);
		return d4;
	case 0:
		return func_0255A4(a0);
	}
	unreachable();
}

uint32_t func_0255A4(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x38F64u);
	io_write8(a0 + 0x13u, 0x31u);
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0xFu, 0x20u);
	a6 = type_minus_89_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write16(a0 + 0x78u, 0x300u);
	io_write16(a0 + 0x7Cu, 0x400u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	io_write8(a0 + 0x32u, 2u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

uint32_t func_0255F0(uint32_t d4, uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 4:
		func_0254B8(a0);
		return d4;
	case 0:
		return func_025604(a0);
	}
	unreachable();
}

uint32_t func_025604(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x38F64u);
	io_write8(a0 + 0x13u, 0x32u);
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0xFu, 0x20u);
	a6 = type_minus_90_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write16(a0 + 0x78u, 0xFD00u);
	io_write16(a0 + 0x7Cu, 0x500u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	io_write8(a0 + 0x32u, 2u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_025650(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		*p_d4 = func_025680(a0);
		break;
	case 4:
		func_0256CE(a0, p_d1, p_d2, p_d3, p_d5, p_d6, p_a1, p_a2, p_a5);
		break;
	case 8:
		*p_a1 = func_025830(a0, *p_a1);
		break;
	}
}

void func_025668(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		*p_d4 = func_025680(a0);
		break;
	case 4:
		func_025772(a0, p_d1, p_d2, p_d3, p_d5, p_d6, p_a1, p_a2, p_a5);
		break;
	case 8:
		*p_a1 = func_025830(a0, *p_a1);
		break;
	}
}

uint32_t func_025680(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x38F64u);
	io_write8(a0 + 0x13u, 0x2Du);
	io_write8(a0 + 6u, 2u);
	io_write8(a0 + 0x86u, 2u);
	a6 = part_records_0256be_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write16(a0 + 0x78u, 0x80u);
	io_write16(a0 + 0x7Cu, 0xFF40u);
	io_write8(a0 + 0x74u, 0x20u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_0256CE(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint8_t d7 = 0;
	uint32_t a6 = 0, d6_2 = 0, d7_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x74u);
	io_write8(a0 + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		a6 = data_025746_ADDRESS;
		d7 = 0xA0u;
		d6_2 = (uint16_t)(0xFFD0u + io_read16(a0 + 0x50u));
		func_00C388(d7, a6, &ignored, &ignored_2, &ignored_3, &ignored_4, &d6_2, &ignored_5, &ignored_6);
		a6 = data_02574e_ADDRESS;
		d7 = 0x80u;
		d6_2 = (uint16_t)(0xFFF0u + io_read16(a0 + 0x50u));
		func_00C388(d7, a6, &ignored, &ignored_2, &ignored_3, &ignored_4, &d6_2, &ignored_5, &ignored_6);
		a6 = data_025762_ADDRESS;
		d7 = 0x60u;
		d6_2 = (uint16_t)(0x50u + io_read16(a0 + 0x50u));
		func_00C388(d7, a6, &ignored, &ignored_2, &ignored_3, &ignored_4, &d6_2, &ignored_5, &ignored_6);
		a6 = data_025768_ADDRESS;
		d7_2 = 0x20u;
		*p_d6 = (uint16_t)(0xFFD0u + io_read16(a0 + 0x50u));
		func_00C382(a6, &ignored_7, p_d1, p_d2, p_d3, p_d5, p_d6, &d7_2, p_a1, p_a2, p_a5);
		io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) & 0x7Fu);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		io_write8(a0 + 0x74u, 0x20u);
	}
}

void func_025772(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint8_t d7 = 0;
	uint32_t a6 = 0, d6_2 = 0, d7_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x74u);
	io_write8(a0 + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		a6 = data_025804_ADDRESS;
		d7 = 0xA0u;
		d6_2 = (uint16_t)(0xFFD0u + io_read16(a0 + 0x50u));
		func_00C388(d7, a6, &ignored, &ignored_2, &ignored_3, &ignored_4, &d6_2, &ignored_5, &ignored_6);
		a6 = data_02580c_ADDRESS;
		d7 = 0x80u;
		d6_2 = (uint16_t)(0xFFF0u + io_read16(a0 + 0x50u));
		func_00C388(d7, a6, &ignored, &ignored_2, &ignored_3, &ignored_4, &d6_2, &ignored_5, &ignored_6);
		a6 = data_025814_ADDRESS;
		d7 = 0x80u;
		d6_2 = (uint16_t)(0x10u + io_read16(a0 + 0x50u));
		func_00C388(d7, a6, &ignored, &ignored_2, &ignored_3, &ignored_4, &d6_2, &ignored_5, &ignored_6);
		a6 = data_025822_ADDRESS;
		d7 = 0x80u;
		d6_2 = (uint16_t)(0x50u + io_read16(a0 + 0x50u));
		func_00C388(d7, a6, &ignored, &ignored_2, &ignored_3, &ignored_4, &d6_2, &ignored_5, &ignored_6);
		a6 = data_025826_ADDRESS;
		d7_2 = 0x20u;
		*p_d6 = (uint16_t)(0xFFD0u + io_read16(a0 + 0x50u));
		func_00C382(a6, &ignored_7, p_d1, p_d2, p_d3, p_d5, p_d6, &d7_2, p_a1, p_a2, p_a5);
		io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) & 0x7Fu);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		io_write8(a0 + 0x74u, 0x20u);
	}
}

uint32_t func_025830(uint32_t a0, uint32_t a1)
{
	uint32_t ignored = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x74u);
	io_write8(a0 + 0x74u, t1 - 1u);
	if (t1 == 1u)
		func_0239FE(a0, &ignored, &a1);
	return a1;
}

uint32_t func_02583E(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t a6 = 0;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		d4 = func_02587E(a0);
		break;
	case 4:
		func_0258F2(a0);
		break;
	}
	a6 = box_01449e_ADDRESS;
	func_014452(a0, a6);
	return d4;
}

uint32_t func_02585E(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t a6 = 0;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		d4 = func_02588C(a0);
		break;
	case 4:
		func_0258F2(a0);
		break;
	}
	a6 = box_01449e_ADDRESS;
	func_014452(a0, a6);
	return d4;
}

uint32_t func_02587E(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	a6 = part_records_0258d2_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	func_0258A2(a0);
	return d4;
}

uint32_t func_02588C(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	a6 = type_minus_97_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 0x61u, io_read8(a0 + 0x61u) | unk_1061AA);
	func_0258A2(a0);
	return d4;
}

void func_0258A2(uint32_t a0)
{
	uint8_t d7 = 0;

	io_write32(a0 + 0x4Cu, 0x309CCu);
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0x86u, 0x40u);
	unk_105801 = 0x20u;
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	d7 = 3u;
	func_00B18C(d7, 0u);
	if ((int8_t)unk_10619D >= 0)
	{
		unk_10619D = 0x30u;
		unk_106184 = 1u;
	}
}

void func_0258F2(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write16(a0, 0u);
		io_write16(a0 + 2u, 0u);
		io_write16(a0 + 0x60u, 0u);
		io_write16(a0 + 6u, 0u);
		io_write16(a0 + 0x22u, 0u);
	}
}

uint32_t func_025910(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_02591a, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_025994_ADDRESS:
		return func_025994(a0);
	case func_025A3E_ADDRESS:
		func_025A3E();
		return d4;
	case func_025A40_ADDRESS:
		func_025A40();
		return d4;
	case func_025A42_ADDRESS:
		func_025A42();
		return d4;
	}
	unreachable();
}

uint32_t func_02592C(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t a6 = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025932, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_02599C_ADDRESS:
		d4 = func_02599C(a0);
		break;
	case func_025A3E_ADDRESS:
		func_025A3E();
		break;
	case func_025A40_ADDRESS:
		func_025A40();
		break;
	case func_025A42_ADDRESS:
		func_025A42();
		break;
	}
	a6 = box_025944_ADDRESS;
	func_014452(a0, a6);
	return d4;
}

uint32_t func_02595C(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025966, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_0259CE_ADDRESS:
		return func_0259CE(a0);
	case func_025A3E_ADDRESS:
		func_025A3E();
		return d4;
	case func_025A40_ADDRESS:
		func_025A40();
		return d4;
	case func_025A42_ADDRESS:
		func_025A42();
		return d4;
	}
	unreachable();
}

uint32_t func_025978(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025982, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_0259E2_ADDRESS:
		return func_0259E2(a0);
	case func_025A3E_ADDRESS:
		func_025A3E();
		return d4;
	case func_025A40_ADDRESS:
		func_025A40();
		return d4;
	case func_025A42_ADDRESS:
		func_025A42();
		return d4;
	}
	unreachable();
}

uint32_t func_025994(uint32_t a0)
{
	io_write8(a0 + 0x42u, 1u);
	return func_0259D4(a0);
}

uint32_t func_02599C(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write8(a0 + 0x42u, 2u);
	io_write8(a0 + 0x43u, 0x4Du);
	io_write8(a0 + 0x13u, 1u);
	io_write32(a0 + 0x4Cu, 0x3AB8Au);
	a6 = type_minus_26_parts_2_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write16(a0 + 0xF4u, 0x384u);
	return d4;
}

uint32_t func_0259CE(uint32_t a0)
{
	io_write8(a0 + 0x42u, 3u);
	return func_0259D4(a0);
}

uint32_t func_0259D4(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write8(a0 + 0x43u, 0x4Du);
	io_write8(a0 + 0x13u, 1u);
	io_write32(a0 + 0x4Cu, 0x3AB8Au);
	a6 = type_minus_26_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write16(a0 + 0xF4u, 0x384u);
	return d4;
}

uint32_t func_0259E2(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write8(a0 + 0x43u, 0x4Cu);
	io_write8(a0 + 0x13u, 2u);
	io_write32(a0 + 0x4Cu, 0x3AB8Au);
	a6 = type_minus_26_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write16(a0 + 0xF4u, 0x384u);
	return d4;
}

void func_025A3E(void)
{
}

void func_025A40(void)
{
}

void func_025A42(void)
{
}

void stream_handler_025a44(uint32_t a0, uint32_t a4)
{
	io_write8(a4 + 0x6Cu, io_read8(a0 + 0x43u));
}

void stream_handler_025a4c(uint32_t a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t a6 = *p_a6;
	uint8_t d7 = 0;
	uint32_t a6_2 = 0;

	d7 = 0x14u;
	*p_a5 = a6;
	func_00B18C(d7, a6);
	a6_2 = *p_a5;
	stream_handler_025a5a(a4);
	*p_a6 = a6_2;
}

void stream_handler_025a5a(uint32_t a4)
{
	io_write8(a4 + 0x6Cu, 0u);
}

void func_025A60(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		*p_d4 = func_025AB4(a0);
		break;
	case 4:
		func_025B48(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		break;
	case 8:
		func_025BAC(a0);
		break;
	case 12:
		func_025BBA();
		break;
	}
}

void func_025A7C(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		*p_d4 = func_025ABC(a0);
		break;
	case 4:
		func_025B48(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		break;
	case 8:
		func_025BAC(a0);
		break;
	case 12:
		func_025BBA();
		break;
	}
}

void func_025A98(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		*p_d4 = func_025AF2(a0);
		break;
	case 4:
		func_025B48(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		break;
	case 8:
		func_025BAC(a0);
		break;
	case 12:
		func_025BBA();
		break;
	}
}

uint32_t func_025AB4(uint32_t a0)
{
	uint32_t a6 = 0;

	a6 = part_records_025b28_ADDRESS;
	return func_025AC2(a0, a6);
}

uint32_t func_025ABC(uint32_t a0)
{
	uint32_t a6 = 0;

	a6 = type_minus_94_parts_ADDRESS;
	return func_025AC2(a0, a6);
}

uint32_t func_025AC2(uint32_t a0, uint32_t a6)
{
	uint32_t d4 = 0, ignored = 0;

	func_013CDC(a0, &d4, &ignored, &a6);
	io_write32(a0 + 0x4Cu, 0x3AB8Au);
	io_write8(a0 + 6u, 0x40u);
	io_write16(a0 + 0x78u, 0xFF80u);
	io_write16(a0 + 0x7Cu, 0x300u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

uint32_t func_025AF2(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	a6 = type_minus_94_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write32(a0 + 0x4Cu, 0x3AB8Au);
	io_write8(a0 + 6u, 0x40u);
	io_write16(a0 + 0x78u, 0xFF00u);
	io_write16(a0 + 0x7Cu, 0x380u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_025B48(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d7_2 = 0;
	uint32_t d7 = 0;
	uint16_t t1 = 0, t2 = 0;

	if (io_read16(a0 + 0x7Cu) == 0u)
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	func_01CAE4(a0);
	*p_d6 = 0u;
	d7 = 0xFFF7u;
	func_047226(d3, a0, a2, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	if (carry == 0u)
	{
		return;
	}
	if ((io_read8(a0 + 3u) & 0x20u) == 0u)
	{
		t1 = *p_d4 & 0x800u;
		*p_d4 = (*p_d4 & ~0xFFFFu) | t1;
		if (t1 != 0u)
		{
			return;
		}
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + *p_d5);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 2u, io_read8(a0 + 2u) & 0x7Fu);
		io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) & 0x7Fu);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		d7_2 = 0x15u;
		func_00B18C(d7_2, 0u);
		return;
	}
	t2 = *p_d4 & 0x800u;
	*p_d4 = (*p_d4 & ~0xFFFFu) | t2;
	if (t2 == 0u)
	{
		return;
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + *p_d5);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 2u, io_read8(a0 + 2u) & 0x7Fu);
	io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) & 0x7Fu);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	d7_2 = 0x15u;
	func_00B18C(d7_2, 0u);
}

void func_025BAC(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
}

void func_025BBA(void)
{
}

void func_025BBC(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025bc6, 0x4u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_025C64_ADDRESS:
		func_025C64(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_025D06_ADDRESS:
		*p_a1 = func_025D06(a0, *p_a1);
		break;
	}
}

void func_025BD4(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025bde, 0x4u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_025C72_ADDRESS:
		func_025C72(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_025D06_ADDRESS:
		*p_a1 = func_025D06(a0, *p_a1);
		break;
	}
}

void func_025BEC(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025bf6, 0x4u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_025C80_ADDRESS:
		func_025C80(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_025D06_ADDRESS:
		*p_a1 = func_025D06(a0, *p_a1);
		break;
	}
}

void func_025C04(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025c0e, 0x4u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_025C8E_ADDRESS:
		func_025C8E(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_025D06_ADDRESS:
		*p_a1 = func_025D06(a0, *p_a1);
		break;
	}
}

void func_025C1C(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025c26, 0x4u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_025C9C_ADDRESS:
		func_025C9C(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_025D06_ADDRESS:
		*p_a1 = func_025D06(a0, *p_a1);
		break;
	}
}
