/**
 *    Name:        game_17.c
 *    Description: the game's functions, part 17 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    30-11-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

void func_0287D0(uint32_t a0)
{
	if (unk_106185 != 0u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
		io_write8(a0 + 0x2Bu, 1u);
	}
}

void func_0287F6(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x13u, 7u);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x72u, 0x10u);
	}
}

void func_028814(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		unk_106185 = 0u;
	}
}

void func_028826(uint32_t a0)
{
	if (unk_104318 == 0u)
	{
		io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 0xC0u);
		io_write8(a0 + 0x2Au, io_read8(a0 + 0x2Au) + 2u);
		io_write8(a0 + 0x73u, 0u);
		io_write8(a0 + 0x13u, 2u);
		io_write8(a0 + 0x16u, 0u);
	}
}

void func_028848(uint32_t a0)
{
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_02886C(a0);
		return;
	case 1:
		func_028886(a0);
		return;
	case 2:
		func_02889E(a0);
		return;
	case 3:
		func_0288B4(a0);
		return;
	}
}

void func_02886C(uint32_t a0)
{
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x26u, 0x40u);
	io_write8(a0 + 0xA6u, 0x40u);
	io_write8(a0 + 0x126u, 0x40u);
	io_write8(a0 + 0x1A6u, 0x40u);
}

void func_028886(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x13u, 8u);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
}

void func_02889E(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		unk_106185 = 1u;
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
}

void func_0288B4(uint32_t a0)
{
	if (unk_106185 == 0u)
	{
		unk_104318 = 0u;
		io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 0xC0u);
		io_write8(a0 + 0x2Au, io_read8(a0 + 0x2Au) + 1u);
		io_write8(a0 + 0x73u, 0u);
		io_write8(a0 + 0x13u, 3u);
		io_write8(a0 + 0x16u, 0u);
	}
}

void func_0288DC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;

	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_028900(a0, p_d5, p_d6, p_a1);
		break;
	case 1:
		*p_a1 = func_02896E(a0, *p_a1);
		break;
	case 2:
		func_0289D4(a0, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		break;
	case 3:
		func_0289FE(a0);
		break;
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_028900(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1)
{
	uint32_t d5 = 0, d6 = 0, d7 = 0;

	func_028928(a0, &d6, &d7);
	func_045946((uint16_t)d6, &d5, &d7);
	d6 = IN_PAGE(d6, unk_104310);
	d6 = LINKED(d6, d6 & 0xFu);
	*p_a1 = data_02895e_ADDRESS;
	d6 = (d6 & ~0xFFu) | data_02895e[(uint16_t)d6];
	io_write8(a0 + 0x72u, d7 - d6);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = d6;
}

void func_028928(uint32_t a0, uint32_t *p_d6, uint32_t *p_d7)
{
	uint32_t carry = 0;
	uint32_t d6 = 0, d7 = 0, ignored = 0;

	if (io_read8(a0 + 0x43u) != 0u)
	{
		d6 = 0xFFFFFF80u;
		d7 = 0xFFFFFF90u;
		if (unk_106185 == 0u)
		{
			func_028EA4(&ignored, &carry);
			if (carry == 0u)
			{
				d6 = 0xFFFFFF98u;
				d7 = 0xFFFFFFB0u;
			}
		}
	}
	else
	{
		d6 = 0x50u;
		d7 = 0x68u;
		if (unk_106185 == 0u)
		{
			func_028EA4(&ignored, &carry);
			if (carry == 0u)
			{
				d6 = 0x58u;
				d7 = 0x68u;
			}
		}
	}
	*p_d6 = d6;
	*p_d7 = d7;
}

uint32_t func_02896E(uint32_t a0, uint32_t a1)
{
	uint32_t carry = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 != 1u)
		return a1;
	a1 = SPRITE_RAM + 0x1C80u;
	carry = func_0289C0(a1);
	if (carry == 0u)
	{
		a1 = SPRITE_RAM + 0x1F80u;
		carry = func_0289C0(a1);
		if (carry == 0u)
		{
			a1 = SPRITE_RAM + 0x2280u;
			carry = func_0289C0(a1);
			if (carry == 0u)
			{
				a1 = SPRITE_RAM + 0x2580u;
				carry = func_0289C0(a1);
				if (carry == 0u)
				{
					io_write8(a0 + 0x72u, io_read8(a0 + 0x72u) + 1u);
					return a1;
				}
			}
		}
	}
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
	io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) & ~4u);
	return a1;
}

uint32_t func_0289C0(uint32_t a1)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;

	carry = 0u;
	if (io_read8(a1 + 2u) != 0u && (io_read8(a1 + 0x60u) & 0x80u) != 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	return carry;
}

void func_0289D4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;

	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return;
	func_028BA2(a0, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
	io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) & ~4u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_0289FE(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
		io_write8(a0 + 0x73u, 0u);
}

void func_028A0C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;

	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_028A48(a0);
		break;
	case 1:
		func_028AA4(a0);
		break;
	case 9:
		func_028AB0();
		break;
	case 2:
		func_028AB2(a0);
		break;
	case 3:
		func_028AC8(a0);
		break;
	case 4:
		func_028ADC(a0, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		break;
	case 5:
		func_028B12(a0, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		break;
	case 6:
		func_028B4C(a0);
		break;
	case 7:
		func_028B90(a0);
		break;
	case 8:
		func_028BA0();
		break;
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_028A48(uint32_t a0)
{
	uint8_t d7 = 0;
	uint32_t ignored = 0;

	io_write8(a0 + 0x2Bu, 0u);
	if (unk_106185 != 0u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 2u);
		io_write8(a0 + 0x13u, 5u);
		io_write8(a0 + 0x16u, 0u);
		d7 = 0x2Fu;
		func_00B18C(d7, 0u);
		d7 = 0xFEu;
		func_00B18C(d7, ignored);
		io_write8(a0 + 0x72u, 0x60u);
		return;
	}
	unk_106185++;
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x13u, 4u);
	io_write8(a0 + 0x16u, 0u);
	d7 = 0x2Eu;
	func_00B18C(d7, 0u);
	io_write8(a0 + 0x72u, 0x4Eu);
}

void func_028AA4(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 != 1u)
	{
		func_028AB0();
		return;
	}
	io_write8(a0 + 0x73u, 9u);
	func_028AB0();
}

void func_028AB0(void)
{
}

void func_028AB2(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x13u, 9u);
		io_write8(a0 + 0x16u, 0u);
	}
}

void func_028AC8(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write16(a0 + 0x7Eu, 0xFFC0u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
}

void func_028ADC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint8_t d7 = 0;
	uint32_t a6 = 0, ignored = 0, ignored_3 = 0;

	*p_d0 = (*p_d0 & ~0xFFFFu) | io_read16(a0 + 0x54u);
	if ((uint16_t)*p_d0 >= 0x61u)
	{
		return;
	}
	io_write16(a0 + 0x54u, 0x60u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	d7 = 0x4Eu;
	func_00B18C(d7, 0u);
	a6 = child_script_028b66_ADDRESS;
	func_013D4C(a0, a6, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, &ignored, &ignored_3, p_a5, &extend);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x32u, 0x28u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_028B12(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;

	func_028B2C(a0);
	func_013D5C(a0, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
	if (*p_d0 == 0xFu)
	{
		io_write16(a0 + 0x34u, 0x28u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_028B2C(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x32u);
	io_write8(a0 + 0x32u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 2u, io_read8(a0 + 2u) & 0x7Fu);
		io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) & 0x7Fu);
		io_write8(a0 + 0x102u, io_read8(a0 + 0x102u) & 0x7Fu);
		io_write8(a0 + 0x182u, io_read8(a0 + 0x182u) & 0x7Fu);
	}
}

void func_028B4C(uint32_t a0)
{
	uint16_t t1 = 0;

	t1 = io_read16(a0 + 0x34u);
	io_write16(a0 + 0x34u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write16(a0 + 0x34u, 0x12Cu);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		unk_105830 = 1u;
	}
}

void func_028B90(uint32_t a0)
{
	uint16_t t1 = 0;

	t1 = io_read16(a0 + 0x34u);
	io_write16(a0 + 0x34u, t1 - 1u);
	if (t1 != 1u)
	{
		func_028BA0();
		return;
	}
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	unk_104007++;
	func_028BA0();
}

void func_028BA0(void)
{
}

void func_028BA2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0;

	if (io_read8(a0 + 0x43u) == 0u)
	{
		a6 = 0x28BC8u;
		func_013D4C(a0, a6, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, &ignored, &ignored_2, p_a5, &extend);
	}
	else
	{
		a6 = child_script_028bc0_ADDRESS;
		func_013D4C(a0, a6, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, &ignored, &ignored_2, p_a5, &extend);
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

uint32_t stream_handler_028bd0(uint32_t d0, uint32_t a0)
{
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - 0x11u);
	return stream_handler_028bd6(d0, a0);
}

uint32_t stream_handler_028bd6(uint32_t d0, uint32_t a0)
{
	d0 = (d0 & ~0xFFu) | io_read8(a0 + 0x6Cu);
	d0 = d0 & ~0xE0u;
	d0 = d0 | 0x20u;
	io_write8(a0 + 0x6Cu, d0);
	io_write8(a0 + 0xECu, d0);
	io_write8(a0 + 0x16Cu, d0);
	io_write8(a0 + 0x1ECu, d0);
	io_write8(a0 + 6u, 0x10u);
	io_write8(a0 + 0x86u, 0x10u);
	io_write8(a0 + 0x106u, 0x10u);
	io_write8(a0 + 0x186u, 0x10u);
	return d0;
}

uint32_t func_028C0C(uint32_t d4, uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		return func_028C20(a0);
	case 4:
		func_028D5E(a0);
		return d4;
	}
	unreachable();
}

uint32_t func_028C20(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	a6 = part_records_028cac_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 0x20u);
	io_write8(a0 + 0x86u, 0x20u);
	func_028D20(a0);
	return d4;
}

void func_028C3C(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t d1 = *p_d1;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_028c46, 0x4u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_028C5C_ADDRESS:
		func_028C5C(a0, &d1, p_d4, p_d5, p_d6, p_a1);
		break;
	case func_028CBC_ADDRESS:
		func_028CBC(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_028D5E_ADDRESS:
		func_028D5E(a0);
		break;
	}
	if (io_read16(a0 + 0x54u) >= 0x200u)
		func_028D66(a0);
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
}

void func_028C5C(uint32_t a0, uint32_t *p_d1, uint32_t *p_count, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1)
{
	uint8_t d1 = 0;
	uint32_t a6 = 0, d0 = 0, d7 = 0;
	uint32_t t1 = 0;

	io_write32(a0 + 0x4Cu, 0x3D4AAu);
	a6 = part_records_028cac_ADDRESS;
	func_013CDC(a0, p_count, &d7, &a6);
	func_028E0E(d7, a0, p_d5, p_d6, p_a1);
	io_write16(a0 + 0x78u, *p_d6);
	d1 = 0x10u;
	t1 = io_read32(a0 + 0x40u);
	d0 = t1;
	if (t1 != 0u)
	{
		*p_a1 = d0;
		if ((mem_read8(*p_a1 + 3u) & 0x20u) != 0u)
			d1 = 0x20u;
	}
	io_write8(a0 + 0x40u, d1);
	io_write8(a0 + 0x13u, 6u);
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0x86u, 0x40u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | d1;
}

void func_028CBC(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d7_2 = 0;
	uint32_t d7 = 0;
	uint16_t t1 = 0;

	func_028D42(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
	func_01CAE4(a0);
	if ((int16_t)io_read16(a0 + 0x7Cu) >= 0)
	{
		return;
	}
	*p_d6 = 0u;
	d7 = 0xFFF8u;
	func_047226(d3, a0, a2, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	if (carry == 0u)
	{
		return;
	}
	if (io_read8(a0 + 0x40u) == 0x20u)
	{
		if ((uint8_t)*p_d4 == 0xBu)
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - 4u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + *p_d5);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - 8u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		io_write8(a0 + 3u, io_read8(a0 + 3u) | 0x30u);
		d7_2 = 3u;
		func_00B18C(d7_2, 0u);
		func_028D20(a0);
		return;
	}
	if ((uint8_t)*p_d4 == 0xBu)
	{
		return;
	}
	t1 = *p_d4 & 0x800u;
	*p_d4 = (*p_d4 & ~0xFFFFu) | t1;
	if (t1 != 0u)
	{
		return;
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + *p_d5);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - 8u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	io_write8(a0 + 3u, io_read8(a0 + 3u) | 0x30u);
	d7_2 = 3u;
	func_00B18C(d7_2, 0u);
	func_028D20(a0);
}

void func_028D20(uint32_t a0)
{
	io_write32(a0 + 0x4Cu, 0x38014u);
	io_write8(a0 + 0x13u, 0u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	unk_105801 = 0x20u;
	if ((int8_t)unk_10619D >= 0)
	{
		unk_10619D = 0x30u;
		unk_106184 = 1u;
	}
}

void func_028D42(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d7 = 0;

	if (io_read8(a0 + 0x40u) != 0x20u)
		return;
	io_write8(a0 + 2u, io_read8(a0 + 2u) | 4u);
	*p_d6 = 0u;
	d7 = 0xFFF8u;
	func_04715C(d3, d7, a0, a2, p_d4, p_d5, p_d6, p_a5);
}

void func_028D5E(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return;
	func_028D66(a0);
}

void func_028D66(uint32_t a0)
{
	io_write16(a0, 0u);
	io_write16(a0 + 2u, 0u);
	io_write16(a0 + 0x60u, 0u);
	io_write16(a0 + 6u, 0u);
	io_write16(a0 + 0x22u, 0u);
}

void func_028D7C(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t a1 = *p_a1;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_028d86, 0x4u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_025FFE_ADDRESS:
		a1 = func_025FFE(a0, a1);
		break;
	case func_026016_ADDRESS:
		a1 = func_026016(a0, a1);
		break;
	case func_026028_ADDRESS:
		a1 = func_026028(a0, a1);
		break;
	case func_028DA6_ADDRESS:
		func_028DA6(a0, p_d4, p_d5, p_d6, &a1);
		break;
	case func_028DDC_ADDRESS:
		func_028DDC(d3, a0, a2, p_d4, p_d5, p_d6, &a1, p_a5);
		break;
	}
	if (io_read16(a0 + 0x54u) >= 0x200u)
		func_028D66(a0);
	*p_a1 = a1;
}

void func_028DA6(uint32_t a0, uint32_t *p_count, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1)
{
	uint32_t a6 = 0, d6 = 0, d7 = 0;

	io_write32(a0 + 0x4Cu, 0x3AB8Au);
	a6 = type_minus_45_parts_ADDRESS;
	func_013CDC(a0, p_count, &d7, &a6);
	func_028DEE(d7, a0, p_d5, &d6, p_a1);
	d6 = (d6 & ~0xFFFFu) | (uint16_t)(0u - d6);
	io_write16(a0 + 0x78u, d6);
	io_write8(a0 + 0x13u, 0x1Du);
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	*p_d6 = d6;
}

void func_028DDC(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	if (io_read16(a0 + 0x7Cu) == 0u)
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	func_025EFA(d3, a0, a2, p_d4, p_d5, p_d6, p_a1, p_a5);
}

void func_028DEE(uint32_t d7, uint32_t a0, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1)
{
	uint32_t carry = 0;
	uint32_t t1 = 0, t2 = 0;

	func_028EA4(p_a1, &carry);
	if (carry == 0u)
	{
		func_01E898(p_d6, &d7, p_a1, &carry);
		if (carry)
		{
			io_write32(a0 + 0x40u, *p_a1);
			t1 = io_read32(*p_a1 + 0x50u);
			t2 = io_read32(a0 + 0x50u);
			*p_d6 = t2 - t1;
			if (t1 <= t2)
			{
				func_028E2A(a0, *p_a1, p_d5, p_d6);
				return;
			}
		}
		*p_d6 = func_028E7C(*p_d6, d7, a0);
		return;
	}
	io_write32(a0 + 0x40u, *p_a1);
	t1 = io_read32(*p_a1 + 0x50u);
	t2 = io_read32(a0 + 0x50u);
	*p_d6 = t2 - t1;
	if (t2 < t1)
	{
		*p_d6 = func_028E7C(*p_d6, d7, a0);
		return;
	}
	func_028E2A(a0, *p_a1, p_d5, p_d6);
}

void func_028E0E(uint32_t d7, uint32_t a0, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1)
{
	uint32_t carry = 0;
	uint32_t t1 = 0, t2 = 0;

	func_028EA4(p_a1, &carry);
	if (carry == 0u)
	{
		func_01E898(p_d6, &d7, p_a1, &carry);
		if (carry)
		{
			io_write32(a0 + 0x40u, *p_a1);
			t1 = io_read32(a0 + 0x50u);
			t2 = io_read32(*p_a1 + 0x50u);
			*p_d6 = t2 - t1;
			if (t1 <= t2)
			{
				func_028E2A(a0, *p_a1, p_d5, p_d6);
				return;
			}
		}
		*p_d6 = func_028E7C(*p_d6, d7, a0);
		return;
	}
	io_write32(a0 + 0x40u, *p_a1);
	t1 = io_read32(a0 + 0x50u);
	t2 = io_read32(*p_a1 + 0x50u);
	*p_d6 = t2 - t1;
	if (t2 < t1)
	{
		*p_d6 = func_028E7C(*p_d6, d7, a0);
		return;
	}
	func_028E2A(a0, *p_a1, p_d5, p_d6);
}

void func_028E2A(uint32_t a0, uint32_t a1, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint16_t d7 = 0;
	uint16_t t1 = 0;

	d7 = 0x200u;
	if ((io_read8(a1 + 3u) & 0x20u) != 0u)
	{
		d5 = ((d6 << 16) | (d6 >> 16)) & 0xFFu;
		d5 = d5 >> 2;
		d5 = ((d5 << 16) | (d5 >> 16)) >> 1;
		d6 = d6 + 0x280000u + d5;
		d5 = (d5 << 16) | (d5 >> 16);
		d5 = (d5 & ~0xFFFFu) | (uint16_t)(d5 << 4);
		d7 += d5;
	}
	d6 = d6 >> 8;
	d6 = 0x33u == 0u ? d6 : d6 / 0x33u;
	if (0x33u == 0u)
		func_001ED4();
	d6 = d6 & ~0x3Fu;
	d5 = (d5 & ~0xFFFFu) | (uint16_t)d6;
	t1 = d5;
	d5 = (d5 & ~0xFFFFu) | (uint16_t)(t1 - 0x600u);
	if (t1 >= 0x600u)
	{
		d5 = d5 & ~0xFE3Fu;
		d7 += d5;
		d6 = (d6 & ~0xFFFFu) | 0x600u;
	}
	io_write16(a0 + 0x7Cu, d7);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	*p_d5 = d5;
	*p_d6 = d6;
}

uint32_t func_028E7C(uint32_t d6, uint32_t d7, uint32_t a0)
{
	d7 = func_014526(d7);
	d6 = (d6 & ~0xFFFFu) | (uint16_t)d7;
	io_write16(a0 + 0x7Cu, ((d7 & 7u) + 1u) << 7);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	d6 = (d6 & ~0xFFFFu) | ((uint16_t)d6 >> 8);
	d6 = d6 & ~0xFFF8u;
	d6 = (d6 & ~0xFFFFu) | (uint16_t)(d6 << 6);
	d6 = (d6 & ~0xFFFFu) | (uint16_t)(d6 + 0x100u);
	return d6;
}

void func_028EA4(uint32_t *p_a1, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t a1 = 0;

	a1 = SPRITE_RAM + 0x1C80u;
	carry = func_028EC8(a1);
	if (carry == 0u)
	{
		a1 = SPRITE_RAM + 0x1F80u;
		carry = func_028EC8(a1);
		if (carry == 0u)
		{
			a1 = SPRITE_RAM + 0x2280u;
			carry = func_028EC8(a1);
			if (carry == 0u)
			{
				a1 = SPRITE_RAM + 0x2580u;
				carry = func_028EC8(a1);
			}
		}
	}
	*p_a1 = a1;
	*p_carry = carry;
}

uint32_t func_028EC8(uint32_t a1)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;

	carry = 0u;
	if (io_read8(a1 + 2u) != 0u && (io_read8(a1 + 0x60u) & 0x80u) != 0u && (io_read8(a1 + 3u) & 0x20u) != 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	return carry;
}

void func_028EE4(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_a1)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_028eee, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_028F00_ADDRESS:
		*p_d4 = func_028F00(a0);
		break;
	case func_028F3C_ADDRESS:
		func_028F3C(a0);
		break;
	case func_028F7A_ADDRESS:
		func_028F7A();
		break;
	case func_028F7C_ADDRESS:
		*p_a1 = func_028F7C(a0, *p_a1);
		break;
	}
}

uint32_t func_028F00(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x3D4AAu);
	a6 = type_minus_18_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 0x10u);
	io_write8(a0 + 0x13u, 0xAu);
	io_write8(a0 + 0x34u, 3u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_028F3C(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
		return;
	}
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	io_write8(a0 + 0x31u, 1u);
	io_write16(a0 + 0xAu, io_read16(a0 + 0x62u));
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 0x40u);
}

void func_028F7A(void)
{
}

uint32_t func_028F7C(uint32_t a0, uint32_t a1)
{
	uint32_t a1_2 = 0, ignored = 0;

	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		func_0239FE(a0, &ignored, &a1_2);
		return a1_2;
	}
	return a1;
}

uint32_t func_028F8C(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_028f96, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_028FA8_ADDRESS:
		return func_028FA8(a0);
	case func_028FF6_ADDRESS:
		func_028FF6();
		return d4;
	}
	unreachable();
}

uint32_t func_028FA8(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write8(a0 + 0x6Cu, 0xAu);
	io_write8(a0 + 0xECu, 0xAu);
	io_write8(a0 + 0x16Cu, 0xAu);
	io_write32(a0 + 0x4Cu, 0x3DCB0u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write16(a0 + 0xF4u, 0x384u);
	io_write8(a0 + 0x13u, 1u);
	a6 = part_records_028fde_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	return d4;
}

void func_028FF6(void)
{
}

uint32_t func_028FF8(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_029002, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_028FF6_ADDRESS:
		func_028FF6();
		return d4;
	case func_029014_ADDRESS:
		return func_029014(a0);
	}
	unreachable();
}

uint32_t func_029014(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write8(a0 + 0x6Cu, 0xBu);
	io_write8(a0 + 0xECu, 0xBu);
	io_write8(a0 + 0x16Cu, 0xBu);
	io_write32(a0 + 0x4Cu, 0x3DCB0u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write16(a0 + 0xF4u, 0x384u);
	io_write8(a0 + 0x13u, 1u);
	a6 = part_records_028fde_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	return d4;
}

void func_029028(uint16_t d0, uint16_t d1, uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_029032, 0x4u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_029058_ADDRESS:
		*p_d4 = func_029058(a0);
		break;
	case func_0290A4_ADDRESS:
		func_0290A4(d0, d1, d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		break;
	}
}

void func_029040(uint16_t d0, uint16_t d1, uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_02904a, 0x4u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_029066_ADDRESS:
		*p_d4 = func_029066(a0);
		break;
	case func_0290A4_ADDRESS:
		func_0290A4(d0, d1, d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		break;
	}
}

uint32_t func_029058(uint32_t a0)
{
	io_write16(a0 + 0x78u, 0xFD00u);
	io_write8(a0 + 0x2Bu, 1u);
	return func_02906C(a0);
}

uint32_t func_029066(uint32_t a0)
{
	io_write16(a0 + 0x78u, 0x300u);
	return func_02906C(a0);
}

uint32_t func_02906C(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write16(a0 + 0x7Cu, 0x500u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	io_write16(a0 + 0x26u, 0x40u);
	io_write8(a0 + 6u, 0x40u);
	io_write32(a0 + 0x4Cu, 0x3DCB0u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	a6 = part_records_02909c_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	return d4;
}

void func_0290A4(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d7 = 0;

	*p_d6 = 0u;
	d7 = 0xFFDFu;
	func_04715C(d3, d7, a0, a2, p_d4, p_d5, p_d6, p_a5);
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 3:
		func_01E512(d0, d1, d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		return;
	case 0:
		func_0290D4(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		func_029116(a0);
		return;
	case 2:
		func_02913C(a0);
		return;
	}
}

void func_0290D4(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d7 = 0;

	func_01CAE4(a0);
	if ((int16_t)io_read16(a0 + 0x7Cu) >= 0)
		return;
	*p_d6 = 0u;
	d7 = 0xFFDFu;
	func_047226(d3, a0, a2, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	if (carry == 0u)
	{
		return;
	}
	func_01CCD6(a0);
	io_write8(a0 + 0x13u, 0x1Du);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x6Eu, 0x60u);
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x7Fu);
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 0x10u);
}

void func_029116(uint32_t a0)
{
	io_write8(a0 + 0x6Eu, 0x60u);
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 0x10u);
	io_write8(a0 + 0x31u, 1u);
	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
	{
		io_write8(a0 + 0x74u, 0xB4u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
}

void func_02913C(uint32_t a0)
{
	uint8_t t1 = 0;

	io_write8(a0 + 0x6Eu, 0x60u);
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 0x10u);
	io_write8(a0 + 0x31u, 1u);
	t1 = io_read8(a0 + 0x74u);
	io_write8(a0 + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write16(a0 + 0x74u, 0x3Fu);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0xEFu);
	}
}

void func_029166(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_count, uint32_t *p_a2)
{
	uint32_t a2 = *p_a2;
	uint8_t d1 = 0;
	uint32_t a4 = 0, count = 0, d0 = 0;
	uint16_t t1 = 0;

	d0 = 0u;
	if (io_read16(a0 + 0x50u) >= 0x100u)
		d0 = d0 ^ 1u;
	io_write8(a0 + 0x2Bu, mem_read8(a2));
	io_write8(a0 + 0x2Bu, d0);
	a2++;
	d0 = mem_read8(a2);
	a2++;
	d1 = mem_read8(a2);
	a2++;
	io_write8(a0 + 0x2Au, mem_read8(a2));
	a2++;
	io_write16(a0 + 0x76u, mem_read16(a2));
	count = io_read8(a0 + 0x21u);
	count = (uint16_t)(count - 1u);
	a4 = a0;
	a2 += 2u;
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
	*p_d0 = d0;
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | d1;
	*p_count = count;
	*p_a2 = a2;
}

uint32_t func_0291B8(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0291c2, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_0291D4_ADDRESS:
		return func_0291D4(a0);
	case func_02924C_ADDRESS:
		func_02924C(a0);
		return d4;
	case func_029288_ADDRESS:
		func_029288(a0);
		return d4;
	case func_0292A4_ADDRESS:
		func_0292A4();
		return d4;
	}
	unreachable();
}

uint32_t func_0291D4(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	unk_10615C = a0;
	io_write32(a0 + 0x4Cu, 0x3E9D6u);
	unk_10615C = a0;
	unk_104318 = 1u;
	a6 = chief_scalpem_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	func_013D08(a0, a6);
	io_write8(a0 + 0x75u, 0u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	func_020EDA(a0);
	return d4;
}

void func_02924C(uint32_t a0)
{
	uint8_t d7 = 0;
	uint32_t ignored = 0;

	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
	unk_104317 = 1u;
	unk_104308 = 1u;
	unk_104007++;
	io_write8(a0 + 0x2Au, 4u);
	io_write8(a0 + 0x73u, 0u);
	io_write8(a0 + 0x40u, 0u);
	d7 = 0xFEu;
	func_00B18C(d7, 0u);
	d7 = 9u;
	func_00B18C(d7, ignored);
	func_029288(a0);
}

void func_029288(uint32_t a0)
{
	uint8_t d7 = 0;
	uint32_t a4 = 0;

	if (io_read8(a0 + 0x2Au) == 1u)
	{
		a4 = a0 + 0x80u;
		func_014226(a4);
	}
	d7 = 0x90u;
	func_020EF0(d7, a0);
	func_0292A4();
}

void func_0292A4(void)
{
}

void func_0292A6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;

	switch (io_read8(a0 + 0x2Au))
	{
	case 0:
		func_0292CE(a0);
		break;
	case 1:
		func_0293A2(a0, p_d0, p_d1, &d5, &d6, p_a1);
		break;
	case 2:
		*p_d0 = func_02946C(*p_d0, a0);
		break;
	case 3:
		func_0294DE(a0, p_d0, p_d1, &d2, p_d3, p_d4, &d5, &d6);
		break;
	case 4:
		func_02975E(a0, p_d0, p_d1);
		break;
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0292CE(uint32_t a0)
{
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_0292F2(a0);
		return;
	case 1:
		func_029314(a0);
		return;
	case 2:
		func_029358(a0);
		return;
	case 3:
		func_029370(a0);
		return;
	}
}

void func_0292F2(uint32_t a0)
{
	io_write16(a0 + 0x78u, 0xFE00u);
	io_write16(a0 + 0x7Cu, 0x400u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	io_write8(a0 + 0x13u, 5u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
}

void func_029314(uint32_t a0)
{
	func_01CAE4(a0);
	if (io_read16(a0 + 0x7Cu) == 0u)
	{
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
		return;
	}
	if ((int16_t)io_read16(a0 + 0x7Cu) < 0 && io_read16(a0 + 0x54u) < 0x39u)
	{
		io_write16(a0 + 0x54u, 0x38u);
		func_01CCD6(a0);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x13u, 0u);
		io_write8(a0 + 0x16u, 0u);
	}
}

void func_029358(uint32_t a0)
{
	if ((io_read8(a0 + 0x116u) & 4u) != 0u)
	{
		io_write8(a0 + 0x13u, 0xFu);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
}

void func_029370(uint32_t a0)
{
	if ((io_read8(a0 + 0x116u) & 4u) != 0u)
	{
		unk_104318 = 0u;
		io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 0x40u);
		io_write32(a0 + 0x48u, 0x152E4u);
		io_write8(a0 + 0x2Au, 1u);
		io_write8(a0 + 0x73u, 0u);
		io_write8(a0 + 0x13u, 2u);
		io_write8(a0 + 0x16u, 0u);
	}
}

void func_0293A2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;

	func_02943E(a0);
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_0293C2(a0, p_d0, p_d1, &d5, &d6, p_a1);
		break;
	case 1:
		func_02944A(a0, p_d0, p_d1, &d5, &d6, p_a1);
		break;
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0293C2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1)
{
	uint32_t d0 = *p_d0;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0;

	if (io_read8(a0 + 0x72u) == 0u)
		func_029402(a0, &d5, &d6);
	else
	{
		func_029876(a0, &d0, p_d1, p_a1, &carry);
		if (carry)
		{
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			io_write8(a0 + 0xE0u, io_read8(a0 + 0xE0u) | 0xC0u);
			d0 = (d0 & ~0xFFu) | 3u;
			if (io_read16(a0 + 0x54u) < 0x58u)
				d0 = (d0 & ~0xFFu) | (uint8_t)(d0 + 1u);
			io_write8(a0 + 0x13u, d0);
			io_write8(a0 + 0x16u, 0u);
		}
		else
		{
			func_0298EE(a0, &d0, p_d1, p_a1, &carry);
			if (carry)
			{
				io_write8(a0 + 0x2Au, 2u);
				io_write8(a0 + 0x73u, 0u);
			}
		}
	}
	*p_d0 = d0;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_029402(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint16_t d6 = 0;
	uint32_t d5 = 0, d7 = 0;

	d6 = unk_104310;
	if (d6 >= 8u)
		d6 = 7u;
	d6 &= 7u;
	d7 = d6;
	d6 = (uint8_t)((uint32_t)d6 << 1);
	d6 = (uint8_t)(d6 - 0x14u);
	d6 = (uint8_t)(0u - d6);
	d7 = (uint8_t)(d7 << 3);
	d7 = (uint8_t)(d7 - 0x60u);
	d7 = (uint8_t)(0u - d7);
	func_045946(d6, &d5, &d7);
	io_write8(a0 + 0x72u, d7);
	io_write8(a0 + 0x2Au, 3u);
	io_write8(a0 + 0x73u, 0u);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
}

void func_02943E(uint32_t a0)
{
	if (io_read8(a0 + 0x72u) != 0u)
		io_write8(a0 + 0x72u, io_read8(a0 + 0x72u) - 1u);
}

void func_02944A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0;

	if (io_read8(a0 + 0x72u) == 0u)
		func_029402(a0, &d5, &d6);
	else
	{
		func_029876(a0, p_d0, p_d1, p_a1, &carry);
		if (carry == 0u)
		{
			io_write8(a0 + 0xE0u, io_read8(a0 + 0xE0u) & 0x3Fu);
			io_write8(a0 + 0x13u, 2u);
			io_write8(a0 + 0x16u, 0u);
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) - 1u);
		}
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

uint32_t func_02946C(uint32_t d0, uint32_t a0)
{
	func_02943E(a0);
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_02948E(a0);
		return d0;
	case 1:
		return func_02949E(d0, a0);
	case 2:
		func_0294D2(a0);
		return d0;
	}
	unreachable();
}

void func_02948E(uint32_t a0)
{
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x13u, 6u);
	io_write8(a0 + 0x16u, 0u);
}

uint32_t func_02949E(uint32_t d0, uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return d0;
	d0 = 1u;
	if (io_read8(a0 + 0x2Bu) != 0u)
		d0 = (uint16_t)(0u - d0);
	io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) + d0);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
	io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) & ~4u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	return d0;
}

void func_0294D2(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return;
	io_write8(a0 + 0x2Au, 1u);
	io_write8(a0 + 0x73u, 0u);
	io_write8(a0 + 0x13u, 2u);
	io_write8(a0 + 0x16u, 0u);
}

void func_0294DE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x73u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_02950A(d7, a0, p_d0, p_d1, &d2, p_d3, p_d4, &d5, &d6);
		break;
	case 4:
		func_029516(a0, p_d0, p_d1, &d2, p_d3, p_d4, &d5, &d6);
		break;
	case 8:
		func_029606(a0);
		break;
	case 12:
		func_029626(a0);
		break;
	case 16:
		func_02965C(a0, p_d0, &d5, &d6);
		break;
	case 20:
		func_02968E(a0);
		break;
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02950A(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t ignored = 0;

	func_0145F4(a0, p_d0, &d1, &d2, p_d3, p_d4, &d5, &d6, &d7, &ignored);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_029516(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d0 = *p_d0;
	uint32_t d5 = *p_d5;
	uint16_t d6 = (uint16_t)*p_d6;
	uint32_t zero = 0, carry = 0;
	uint8_t d7_2 = 0;
	uint16_t d2 = 0, d4 = 0;
	uint32_t a4 = 0, a6 = 0, d1 = 0, d3 = 0, d4_2 = 0, d7 = 0;
	uint32_t t1 = 0;

	if (io_read16(a0 + 0x54u) >= 0x58u)
	{
		io_write16(a0 + 0xFCu, 0x4C0u);
		d2 = 0x38u;
		a4 = a0;
		func_014696(a4, &d7, &a6, &zero);
		if (zero)
		{
			d6 = 0x28u;
			d7 = 0x58u;
			func_045946(d6, &d5, &d7);
			if (io_read16(a0 + 0x50u) >= 0x11Au)
				d7 = (uint16_t)(0u - d7);
			d7 &= 0xFFFFu;
			d1 = io_read32(a0 + 0x50u) + ((d7 << 16) | (d7 >> 16));
		}
		else
		{
			d7 = func_014526(d7);
			if ((d7 & 8u) == 0u)
			{
				d6 = 0x28u;
				d7 = 0x58u;
				func_045946(d6, &d5, &d7);
				if (io_read16(a0 + 0x50u) >= 0x11Au)
					d7 = (uint16_t)(0u - d7);
				d7 &= 0xFFFFu;
				d1 = io_read32(a0 + 0x50u) + ((d7 << 16) | (d7 >> 16));
			}
			else
				d1 = mem_read32(a6 + 0x50u);
		}
		d0 = (d0 & ~0xFFFFu) | 0x35u;
		if (io_read16(a0 + 0x54u) < 0xC0u)
			d0 = (d0 & ~0xFFFFu) | 0x30u;
	}
	else
	{
		io_write16(a0 + 0xFCu, 0x840u);
		d0 = (d0 & ~0xFFFFu) | 0x2Cu;
		d1 = 0x11A0000u;
		d2 = 0xACu;
		d4 = io_read16(a0 + 0x50u);
		if (d4 >= 0xEAu)
		{
			d1 = 0xBA0000u;
			if (d4 >= 0x11Au)
			{
				d1 = 0x11A0000u;
				if (d4 < 0x14Au)
				{
					d1 = 0x17A0000u;
					d2 = 0x8Cu;
					d0 = (d0 & ~0xFFFFu) | 0x35u;
				}
			}
		}
	}
	io_write16(a0 + 0xF2u, d2);
	d7_2 = 0u;
	d3 = 0x80000u;
	d4_2 = io_read32(a0 + 0x50u);
	t1 = d1;
	d1 = t1 - d4_2;
	if (t1 < d4_2)
	{
		d3 += 0x100000u;
		d7_2++;
	}
	d1 = (int32_t)(d1 - d3) >> 8;
	d1 = (uint16_t)d0 == 0u ? d1 : m68k_divs(d1, (uint16_t)d0);
	if ((uint16_t)d0 == 0u)
		func_001ED4();
	io_write16(a0 + 0xF8u, d1);
	io_write16(a0 + 0xFEu, 0xFFC0u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x13u, 5u);
	io_write8(a0 + 0x16u, 0u);
	d1 = (d1 & ~0xFFu) | d7_2;
	func_0298CE((uint8_t)d1, a0, &d0, &carry);
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
	*p_d3 = d3;
	*p_d4 = d4_2;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
}

void func_029606(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write16(a0 + 0x78u, io_read16(a0 + 0xF8u));
		io_write16(a0 + 0x7Cu, io_read16(a0 + 0xFCu));
		io_write16(a0 + 0x7Eu, io_read16(a0 + 0xFEu));
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
}

void func_029626(uint32_t a0)
{
	func_01CAE4(a0);
	if (io_read16(a0 + 0x7Cu) < 0x200u)
	{
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
		io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0xBFu);
		io_write8(a0 + 0x75u, 0u);
		io_write8(a0 + 0x74u, 8u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
}

void func_02965C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint16_t d0 = (uint16_t)*p_d0;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;

	func_02969A(a0, &d5, &d6);
	func_01CAE4(a0);
	if ((int16_t)io_read16(a0 + 0x7Cu) < 0)
	{
		d0 = io_read16(a0 + 0xF2u);
		if (io_read16(a0 + 0x54u) <= d0)
		{
			io_write16(a0 + 0x54u, d0);
			func_01CCD6(a0);
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			io_write8(a0 + 0x13u, 0xDu);
			io_write8(a0 + 0x16u, 0u);
		}
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02968E(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return;
	io_write8(a0 + 0x2Au, 1u);
	io_write8(a0 + 0x73u, 0u);
	io_write8(a0 + 0x13u, 2u);
	io_write8(a0 + 0x16u, 0u);
}

void func_02969A(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;

	switch ((uint32_t)(int8_t)io_read8(a0 + 0x75u))
	{
	case 0:
		func_0296BA(a0, &d5, &d6);
		break;
	case 1:
		d6 = func_02971C(d6, a0);
		break;
	case 2:
		func_029754();
		break;
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0296BA(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint16_t d5 = (uint16_t)*p_d5;
	uint16_t d6 = (uint16_t)*p_d6;
	uint32_t zero = 0;
	uint8_t d6_2 = 0;
	uint32_t a4 = 0, a6 = 0, d5_2 = 0, d6_3 = 0, ignored = 0;

	a4 = a0;
	func_014696(a4, &ignored, &a6, &zero);
	if (zero || (mem_read8(a6 + 0x60u) & 0x40u) == 0u)
	{
		io_write8(a0 + 0x75u, 2u);
		return;
	}
	d6_2 = (uint8_t)(((unk_104310 & 0xCu) >> 2) + 2u);
	if (d6_2 < 3u)
		d6_2 = 3u;
	io_write8(a0 + 0x43u, d6_2);
	io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
	func_01477E(a0, a4, a6, &d5_2, &d6_3, &ignored);
	d6_3 = (d6_3 & ~0xFFu) | unk_104310;
	if ((uint8_t)d6_3 >= 8u)
		d6_3 = (d6_3 & ~0xFFu) | 7u;
	d6_3 = d6_3 & ~0xF9u;
	d6_3 = (d6_3 & ~0xFFu) | (uint8_t)(d6_3 - 0x12u);
	d6_3 = (d6_3 & ~0xFFu) | (uint8_t)(0u - d6_3);
	io_write8(a0 + 0x28u, io_read8(a0 + 0x28u) + d6_3);
	io_write8(a0 + 0x39u, io_read8(a0 + 0x39u) | 0x10u);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5_2 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6_3 & 0xFFFFu);
}

uint32_t func_02971C(uint32_t d6, uint32_t a0)
{
	uint8_t t1 = 0;

	if ((io_read8(a0 + 0x39u) & 0x10u) != 0u)
	{
		func_029754();
		return d6;
	}
	t1 = io_read8(a0 + 0x43u);
	io_write8(a0 + 0x43u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
		func_029754();
		return d6;
	}
	d6 = (d6 & ~0xFFu) | unk_104310;
	if ((uint8_t)d6 >= 8u)
		d6 = (d6 & ~0xFFu) | 7u;
	d6 = d6 & ~0xF9u;
	d6 = (d6 & ~0xFFu) | (uint8_t)(d6 - 0x12u);
	d6 = (d6 & ~0xFFu) | (uint8_t)(0u - d6);
	io_write8(a0 + 0x28u, io_read8(a0 + 0x28u) - d6);
	io_write8(a0 + 0x39u, io_read8(a0 + 0x39u) | 0x10u);
	return d6;
}

void func_029754(void)
{
}

void func_02975E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1)
{
	uint32_t d0 = *p_d0;

	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_02978E(a0, &d0, p_d1);
		break;
	case 1:
		func_0297DC(a0);
		break;
	case 2:
		func_02980C(a0);
		break;
	case 3:
		func_02983A(a0);
		break;
	case 4:
		func_029850(a0);
		break;
	case 5:
		func_029864(a0);
		break;
	case 6:
		func_029874();
		break;
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
}

void func_02978E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1)
{
	uint16_t d0 = 0;
	uint32_t d1 = 0;

	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0xBFu);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x13u, 7u);
	io_write8(a0 + 0x16u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	d0 = 0x100u;
	d1 = 1u;
	if (io_read16(a0 + 0x50u) >= 0x120u || (io_read16(a0 + 0x50u) >= 0xE0u && (int8_t)io_read8(a0 + 0x6Fu) < 0))
	{
		d0 = (uint16_t)(0u - d0);
		d1 = (uint8_t)(d1 - 1u);
	}
	io_write16(a0 + 0x78u, d0);
	io_write8(a0 + 0x2Bu, d1);
	io_write16(a0 + 0x7Cu, 0x400u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_d1 = d1;
}

void func_0297DC(uint32_t a0)
{
	func_01CAE4(a0);
	if ((int16_t)io_read16(a0 + 0x7Cu) < 0 && io_read16(a0 + 0x54u) < 0x39u)
	{
		io_write16(a0 + 0x54u, 0x38u);
		func_01CCD6(a0);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x13u, 0xEu);
		io_write8(a0 + 0x16u, 0u);
	}
}

void func_02980C(uint32_t a0)
{
	uint8_t d7 = 0;

	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
	{
		io_write8(a0 + 0x13u, 8u);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 0x2Bu, 1u);
		d7 = 0x33u;
		func_00B18C(d7, 0u);
		io_write8(a0 + 0x72u, 0x66u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
}

void func_02983A(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x13u, 9u);
		io_write8(a0 + 0x16u, 0u);
	}
}

void func_029850(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write16(a0 + 0x34u, 0x30u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
}

void func_029864(uint32_t a0)
{
	uint16_t t1 = 0;

	t1 = io_read16(a0 + 0x34u);
	io_write16(a0 + 0x34u, t1 - 1u);
	if (t1 != 1u)
	{
		func_029874();
		return;
	}
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	unk_104007++;
	func_029874();
}

void func_029874(void)
{
}

void func_029876(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_a1, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t a1 = 0;

	a1 = SPRITE_RAM + 0x2880u;
	do
	{
		if (io_read8(a1 + 2u) != 0u)
		{
			d0 = (d0 & ~0xFFFFu) | io_read16(a1 + 0x50u);
			d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 - io_read16(a0 + 0x3Cu));
			d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + 0x38u);
			if ((uint16_t)d0 < 0x70u)
			{
				d1 = (d1 & ~0xFFFFu) | io_read16(a1 + 0x54u);
				d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 - io_read16(a0 + 0x3Eu));
				d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 + 0x38u);
				if ((uint16_t)d1 < 0x70u)
				{
					d1 = 0u;
					if (io_read16(a0 + 0x54u) < 0x58u && (uint16_t)d0 < 0x38u)
						d1 = (uint8_t)(d1 + 1u);
					func_0298CE((uint8_t)d1, a0, &d0, &carry);
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
					break;
				}
			}
		}
		a1 += 0x80u;
		carry = a1 < SPRITE_RAM + 0x3880u;
	} while (a1 < SPRITE_RAM + 0x3880u);
	*p_d0 = d0;
	*p_d1 = d1;
	*p_a1 = a1;
	*p_carry = carry;
}

void func_0298CE(uint8_t d1, uint32_t a0, uint32_t *p_d0, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t carry = *p_carry;
	uint8_t t1 = 0;
	uint16_t t2 = 0, t3 = 0;

	t1 = io_read8(a0 + 0x2Bu);
	carry = (uint8_t)d1 < t1;
	if ((uint8_t)d1 != t1)
	{
		io_write8(a0 + 0x2Bu, d1);
		t2 = io_read16(a0 + 0x54u);
		carry = t2 < 0x58u;
		if (t2 >= 0x58u)
		{
			d0 = 0x10u;
			if ((uint8_t)d1 != 0u)
				d0 = (uint16_t)(0u - d0);
			t3 = io_read16(a0 + 0x50u);
			carry = (uint16_t)(t3 + d0) < t3;
			io_write16(a0 + 0x50u, t3 + d0);
		}
	}
	*p_d0 = d0;
	*p_carry = carry;
}

void func_0298EE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_a1, uint32_t *p_carry)
{
	uint16_t d0 = (uint16_t)*p_d0;
	uint32_t d1 = *p_d1;
	uint32_t a1 = *p_a1;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = io_read16(a0 + 0x54u);
	carry = t1 < 0x58u;
	if (t1 < 0x58u)
	{
		a1 = SPRITE_RAM + 0x1C80u;
		do
		{
			if (io_read8(a1 + 2u) != 0u)
			{
				d0 = (uint16_t)(io_read16(a1 + 0x50u) - io_read16(a0 + 0x3Cu) + 0x30u);
				if (d0 < 0x60u)
				{
					d1 = (d1 & ~0xFFFFu) | io_read16(a1 + 0x54u);
					d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 - io_read16(a0 + 0x3Eu));
					d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 + 0x30u);
					if ((uint16_t)d1 < 0x60u)
					{
						d1 = 0u;
						if (d0 < 0x30u)
							d1 = (uint8_t)(d1 + 1u);
						carry = 0u;
						io_write8(a0 + 0x2Bu, d1);
						carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
						break;
					}
				}
			}
			a1 += 0x300u;
			carry = a1 < SPRITE_RAM + 0x2880u;
		} while (a1 < SPRITE_RAM + 0x2880u);
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_d1 = d1;
	*p_a1 = a1;
	*p_carry = carry;
}

void func_029948(uint16_t d7, uint32_t a0)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_029952, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_029968_ADDRESS:
		func_029968(a0);
		return;
	case func_029994_ADDRESS:
		func_029994(a0);
		return;
	case func_0299B2_ADDRESS:
		func_0299B2(a0);
		return;
	case func_0299C0_ADDRESS:
		func_0299C0();
		return;
	}
}

void func_029968(uint32_t a0)
{
	io_write32(a0 + 0x4Cu, 0x3E9D6u);
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0x13u, 1u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write16(a0 + 2u, data_029990);
	io_write16(a0 + 0x60u, rom_029992);
}

void func_029994(uint32_t a0)
{
	if (io_read16(a0 + 0x54u) < 0x19u)
	{
		io_write16(a0 + 0x54u, 0x18u);
		io_write8(a0 + 0x13u, 0x10u);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	}
}

void func_0299B2(uint32_t a0)
{
	io_write8(a0 + 0x13u, 0x11u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
	func_0299C0();
}

void func_0299C0(void)
{
}

uint32_t func_0299C2(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0299cc, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_0299E2_ADDRESS:
		return func_0299E2(a0);
	case func_029A60_ADDRESS:
		func_029A60(a0);
		return d4;
	case func_029AB6_ADDRESS:
		func_029AB6(a0);
		return d4;
	case func_029AD0_ADDRESS:
		func_029AD0(a0);
		return d4;
	case func_029ADA_ADDRESS:
		func_029ADA();
		return d4;
	}
	unreachable();
}

uint32_t func_0299E2(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	unk_106158 = a0;
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + 6u);
	io_write32(a0 + 0x4Cu, 0x3F80Au);
	unk_104318 = 1u;
	a6 = sir_richard_rose_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	func_013D08(a0, a6);
	io_write8(a0 + 0x75u, 0u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_029A60(uint32_t a0)
{
	uint8_t d7 = 0;
	uint32_t ignored = 0;

	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
	unk_104317 = 1u;
	unk_104308 = 1u;
	if (io_read8(a0 + 0xC3u) == 0u)
	{
		io_write8(a0 + 0x2Au, 0xDu);
		io_write8(a0 + 0x73u, 0u);
		d7 = 9u;
		func_00B18C(d7, 0u);
		return;
	}
	unk_104007++;
	io_write8(a0 + 0x2Au, 0xCu);
	io_write8(a0 + 0x73u, 0u);
	d7 = 0xFEu;
	func_00B18C(d7, 0u);
	d7 = 9u;
	func_00B18C(d7, ignored);
}

void func_029AB6(uint32_t a0)
{
	if ((unk_104302 & 0x80u) != 0u)
	{
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		func_020EDA(a0);
	}
}
