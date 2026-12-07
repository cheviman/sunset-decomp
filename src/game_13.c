/**
 *    Name:        game_13.c
 *    Description: the game's functions, part 13 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    07-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

uint32_t func_023A38(uint32_t count, uint32_t a0)
{
	io_write8(a0 + 3u, io_read8(a0 + 3u) & 0x7Fu);
	io_write8(a0 + 0x31u, 0xFDu);
	io_write8(a0 + 0xFu, 8u);
	io_write16(a0 + 0x7Cu, 0x80u);
	io_write8(a0 + 0x74u, 0x20u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x60u, 0u);
	io_write8(a0 + 0x6Cu, 0x3Fu);
	count = func_04719A(count, a0);
	io_write8(a0 + 6u, 0x40u);
	return count;
}

void func_023A72(uint32_t a0)
{
	io_write8(a0 + 0x6Eu, io_read8(a0 + 0x43u));
	io_write8(a0 + 0x60u, 0x80u);
	io_write8(a0 + 0x6Fu, 0u);
	io_write16(a0 + 0xAu, io_read16(a0 + 0x62u));
	io_write16(a0 + 0x32u, 0x1A4u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
}

void func_023A98(uint32_t a0)
{
	uint32_t carry = 0;
	uint8_t d0 = 0;
	uint32_t a1 = 0;

	d0 = io_read8(a0 + 0x43u) & 1u;
	r49 = SPRITE_RAM + 0x1C80u;
	a1 = SPRITE_RAM + 0x1C80u;
	carry = func_023AD2(d0, a1);
	if (carry == 0u)
	{
		r49 = SPRITE_RAM + 0x1F80u;
		a1 = SPRITE_RAM + 0x1F80u;
		carry = func_023AD2(d0, a1);
		if (carry == 0u)
		{
			r49 = SPRITE_RAM + 0x2280u;
			a1 = SPRITE_RAM + 0x2280u;
			carry = func_023AD2(d0, a1);
			if (carry == 0u)
			{
				r49 = SPRITE_RAM + 0x2580u;
				a1 = SPRITE_RAM + 0x2580u;
				carry = func_023AD2(d0, a1);
				if (carry)
					io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
				io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
				return;
			}
		}
	}
	io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
	io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
}

uint32_t func_023AD2(uint8_t d0, uint32_t a1)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;

	carry = 0u;
	if (io_read8(a1 + 2u) != 0u && (io_read8(a1 + 0x27u) & shl32(1u, (int)(d0))) == 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	return carry;
}

void func_023AE4(uint32_t a0)
{
	io_write16(a0 + 0x32u, 0x3Cu);
	io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
}

void func_023AF0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d0 = *p_d0;
	uint32_t d3 = *p_d3;
	uint32_t d6 = *p_d6;

	if ((int8_t)io_read8(a0 + 0x31u) < 0)
		func_023B3E(a0);
	else
	{
		io_write16(a0 + 0x32u, io_read16(a0 + 0x32u) - 1u);
		d0 = (d0 & ~0xFFu) | io_read8(a0 + 0x2Au);
		d0 = (d0 & ~0xFFu) | (uint8_t)(d0 - 2u);
		if ((uint8_t)d0 >= 2u || (int16_t)io_read16(a0 + 0x32u) >= 0)
			func_01BDBE(a0, &d0, &d3, p_d4, p_d5, &d6, p_a5);
		else
		{
			io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
			io_write8(a0 + 0x2Au, 0u);
			io_write8(a0 + 0x75u, 0u);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
			d6 = (d6 & ~0xFFFFu) | 0x707u;
			if (io_read8(a0 + 0x43u) != 0xEu)
				d6 = (d6 & ~0xFFFFu) | ((uint16_t)d6 >> 8);
			io_write8(a0 + 0x13u, d6);
			io_write8(a0 + 0x16u, 0u);
			r46 = (r46 & ~0xFFu) | (d6 & 0xFFu);
		}
	}
	*p_d0 = d0;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_d6 = d6;
}

void func_023B32(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;

	if ((int8_t)io_read8(a0 + 0x31u) < 0)
		func_023B3E(a0);
	else
		func_01BDBE(a0, p_d0, &d3, p_d4, p_d5, p_d6, p_a5);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_023B3E(uint32_t a0)
{
	uint8_t d7 = 0;

	io_write8(a0 + 0x71u, 8u);
	io_write8(a0 + 0x60u, 0u);
	io_write8(a0 + 0x2Au, 8u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	io_write8(a0 + 0x31u, 1u);
	d7 = 6u;
	func_00B18C(d7, 0u);
}

void func_023B6C(uint32_t a0)
{
	if ((int8_t)io_read8(a0 + 0x31u) < 0)
	{
		func_023B3E(a0);
		return;
	}
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
		io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
}

void func_023B80(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023b8a, 0x10u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_023BF4_ADDRESS:
		func_023BF4(a0, p_d4, p_d5);
		break;
	case func_023C72_ADDRESS:
		func_023C72(a0);
		break;
	case func_023C9C_ADDRESS:
		func_023C9C(a0);
		break;
	case func_023CBC_ADDRESS:
		func_023CBC();
		break;
	case func_023CBE_ADDRESS:
		func_023CBE(a0);
		break;
	case func_023CF0_ADDRESS:
		func_023CF0(a0);
		break;
	case func_023D18_ADDRESS:
		func_023D18(a0);
		break;
	}
	*p_d6 = func_023BBE(*p_d6, a0);
}

void func_023BB2(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023bbc, 0x10u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_023C08_ADDRESS:
		func_023C08(a0, p_d4, p_d5);
		break;
	case func_023C72_ADDRESS:
		func_023C72(a0);
		break;
	case func_023C9C_ADDRESS:
		func_023C9C(a0);
		break;
	case func_023CBC_ADDRESS:
		func_023CBC();
		break;
	case func_023CBE_ADDRESS:
		func_023CBE(a0);
		break;
	case func_023CF0_ADDRESS:
		func_023CF0(a0);
		break;
	case func_023D18_ADDRESS:
		func_023D18(a0);
		break;
	}
	*p_d6 = func_023BBE(*p_d6, a0);
}

uint32_t func_023BBE(uint32_t d6, uint32_t a0)
{
	uint32_t a6 = 0;

	d6 = func_04719A(d6, a0);
	a6 = box_01448e_ADDRESS;
	func_014452(a0, a6);
	return d6;
}

void func_023BF4(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5)
{
	io_write8(a0 + 0x43u, 0xEu);
	io_write8(a0 + 0xECu, 0x52u);
	io_write8(a0 + 0x16Cu, 0x52u);
	func_023C1A(a0, p_d4, p_d5);
}

void func_023C08(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5)
{
	io_write8(a0 + 0x43u, 0xFu);
	io_write8(a0 + 0xECu, 0x53u);
	io_write8(a0 + 0x16Cu, 0x53u);
	func_023C1A(a0, p_d4, p_d5);
}

void func_023C1A(uint32_t a0, uint32_t *p_count, uint32_t *p_d5)
{
	uint16_t d0 = 0;
	uint32_t a6 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x37416u);
	a6 = part_records_023c52_ADDRESS;
	func_013CDC(a0, p_count, &ignored, &a6);
	*p_d5 = func_023D64(a0);
	d0 = 0x380u;
	if ((int16_t)io_read16(a0 + 0x50u) < 0 || io_read16(a0 + 0x50u) < 0x100u)
		d0 = 0x480u;
	io_write16(a0 + 0x78u, d0);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
}

void func_023C72(uint32_t a0)
{
	uint16_t t1 = 0;

	if ((unk_104302 & 0x80u) != 0u)
	{
		io_write16(a0 + 0x78u, 0x100u);
		return;
	}
	t1 = io_read16(a0 + 0x32u);
	io_write16(a0 + 0x32u, t1 - 1u);
	if (t1 != 1u)
	{
		func_023CBC();
		return;
	}
	io_write8(a0 + 0x83u, io_read8(a0 + 0x83u) | 0x80u);
	io_write16(a0 + 0x32u, 0x3Cu);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
}

void func_023C9C(uint32_t a0)
{
	if ((unk_104302 & 0x80u) != 0u)
	{
		io_write16(a0 + 0x78u, 0x100u);
		return;
	}
	if (io_read16(a0 + 0x50u) < 0x180u)
	{
		func_023CBC();
		return;
	}
	io_write16(a0 + 0x78u, 0x380u);
	func_023CBC();
}

void func_023CBC(void)
{
}

void func_023CBE(uint32_t a0)
{
	uint16_t t1 = 0;

	if ((unk_104302 & 0x80u) != 0u)
		io_write16(a0 + 0x78u, 0x100u);
	t1 = io_read16(a0 + 0x32u);
	io_write16(a0 + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	func_023CD4(a0);
}

void func_023CD4(uint32_t a0)
{
	io_write16(a0 + 0x78u, 0x100u);
	io_write8(a0 + 0x60u, 0u);
	io_write8(a0 + 0x31u, 4u);
	io_write8(a0 + 0x13u, 0xFu);
	io_write8(a0 + 0x16u, 0u);
}

void func_023CF0(uint32_t a0)
{
	uint8_t t1 = 0;

	if ((io_read8(a0 + 0x74u) & 1u) == 0u)
		io_write16(a0 + 0x88u, io_read16(a0 + 0x88u) + 1u);
	io_write8(a0 + 0x8Fu, io_read8(a0 + 0x8Fu) + 1u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) | 1u);
	t1 = io_read8(a0 + 0x74u);
	io_write8(a0 + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x74u, 0x10u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
	}
}

void func_023D18(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x74u);
	io_write8(a0 + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		func_023CD4(a0);
		return;
	}
}

void func_023D20(uint32_t a0)
{
	uint8_t d7 = 0;

	d7 = (uint8_t)mem_read16(r50);
	if (io_read8(a0 + 0x43u) != 0xEu)
		d7++;
	io_write8(a0 + 0x13u, d7);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
}

void stream_handler_023d3c(uint32_t a0, uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_a6)
{
	uint16_t d6 = 0;

	*p_a5 = data_023d54_ADDRESS;
	d6 = (uint16_t)((uint32_t)mem_read16(*p_a6) << 1);
	io_write16(a0 + 0xDCu, TABLE16(data_023d54, (uint32_t)(int16_t)d6));
	io_write16(a0 + 0x15Cu, TABLE16(data_023d54, (uint32_t)(int16_t)d6));
	r46 = d6 & 0xFFu;
	*p_a6 += 2u;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
}

uint32_t func_023D64(uint32_t a0)
{
	uint8_t d7 = 0;
	uint16_t count = 0, d4 = 0;
	uint32_t d5 = 0;
	uint16_t t1 = 0;

	d4 = io_read16(a0 + 0x54u);
	d5 = 0u;
	count = 5u;
	r46 = 5u;
	do
	{
		if ((int16_t)TABLE16(data_023d94, 0x2u + (uint32_t)(int16_t)d5) <= (int16_t)d4)
			break;
		d5 = (uint16_t)(d5 + 4u);
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	d7 = (uint8_t)TABLE16(data_023d94, (uint32_t)(int16_t)d5);
	io_write8(a0 + 6u, d7);
	io_write8(a0 + 0x86u, d7);
	io_write8(a0 + 0x106u, d7);
	io_write8(a0 + 0x186u, d7);
	r44 = d4;
	r45 = d5 & 0xFFu;
	return d5;
}

void stream_handler_023db0(uint32_t a0, uint32_t a4)
{
	io_write8(a0 + 0x2Bu, 0u);
	stream_handler_023db4(a4);
}

void stream_handler_023db4(uint32_t a4)
{
	io_write8(a4 + 0x6Cu, io_read8(a4 + 0x6Cu) + 2u);
}

void stream_handler_023dba(uint32_t a4)
{
	io_write8(a4 + 0x6Cu, io_read8(a4 + 0x6Cu) - 2u);
}

void func_023DC0(uint32_t a0)
{
	uint16_t d0 = 0;

	d0 = 0x480u;
	if (io_read16(a0 + 0x78u) < 0x400u)
		d0 = 0x380u;
	io_write16(a0 + 0x78u, d0);
	io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
	r40 = d0 & 0xFF00u;
}

void func_023DDA(uint16_t d7, uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t jump_target = 0;

	func_024620(a0);
	jump_target = TABLE32(state_handlers_023de8, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_023E7E_ADDRESS:
		func_023E7E(d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_023F6C_ADDRESS:
		func_023F6C();
		break;
	case func_023F6E_ADDRESS:
		*p_d6 = func_023F6E(*p_d6, d7, a0);
		break;
	case func_023FC2_ADDRESS:
		func_023FC2(a0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	}
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_023DFA(uint16_t d7, uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023e04, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_023E8C_ADDRESS:
		func_023E8C(d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_023F6C_ADDRESS:
		func_023F6C();
		break;
	case func_023F78_ADDRESS:
		*p_d6 = func_023F78(*p_d6, d7, a0);
		break;
	case func_023FC2_ADDRESS:
		func_023FC2(a0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	}
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_023E16(uint16_t d7, uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023e20, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_023EAE_ADDRESS:
		func_023EAE(d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_023F6C_ADDRESS:
		func_023F6C();
		break;
	case func_023F78_ADDRESS:
		*p_d6 = func_023F78(*p_d6, d7, a0);
		break;
	case func_023FC2_ADDRESS:
		func_023FC2(a0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	}
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_023E32(uint16_t d7, uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023e3c, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_023EFE_ADDRESS:
		func_023EFE(d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_023F6C_ADDRESS:
		func_023F6C();
		break;
	case func_023F78_ADDRESS:
		*p_d6 = func_023F78(*p_d6, d7, a0);
		break;
	case func_023FC2_ADDRESS:
		func_023FC2(a0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	}
	if ((int16_t)io_read16(a0 + 0x50u) < 0 || (int16_t)io_read16(a0 + 0x54u) < 0)
		func_0239FE(a0);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_023E62(uint16_t d7, uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023e6c, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_023EC2_ADDRESS:
		func_023EC2(d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_023F6C_ADDRESS:
		func_023F6C();
		break;
	case func_023F78_ADDRESS:
		*p_d6 = func_023F78(*p_d6, d7, a0);
		break;
	case func_023FC2_ADDRESS:
		func_023FC2(a0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	}
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_023E7E(uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	io_write32(a0 + 0x148u, 0x152ACu);
	io_write8(a0 + 0x40u, 0u);
	func_023ED4(d3, a0, p_d4, p_d5, p_d6, p_a5);
}

void func_023E8C(uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + 2u);
	io_write32(a0 + 0xC8u, 0x152ACu);
	io_write8(a0 + 0x40u, 1u);
	if (unk_104300 != 2u)
	{
		func_023ED4(d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
	io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) - 2u);
	func_023ED4(d3, a0, p_d4, p_d5, p_d6, p_a5);
}

void func_023EAE(uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + 5u);
	io_write32(a0 + 0xC8u, 0x152ACu);
	io_write8(a0 + 0x40u, 1u);
	func_023ED4(d3, a0, p_d4, p_d5, p_d6, p_a5);
}

void func_023EC2(uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + 4u);
	io_write32(a0 + 0xC8u, 0x152ACu);
	io_write8(a0 + 0x40u, 1u);
	func_023ED4(d3, a0, p_d4, p_d5, p_d6, p_a5);
}

void func_023ED4(uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d7 = 0;
	uint32_t a6 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x3820Au);
	io_write8(a0 + 0x6Cu, 0x28u);
	a6 = part_records_023f3c_ADDRESS;
	func_013CDC(a0, p_d4, &ignored, &a6);
	*p_d6 = 0u;
	r46 = 0u;
	d7 = 0u;
	func_04715C(d3, d7, a0, p_d4, p_d5, p_d6, p_a5);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
}

void func_023EFE(uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d7 = 0;
	uint32_t a6 = 0, ignored = 0;

	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + 0x87u);
	io_write32(a0 + 0xC8u, 0x152ACu);
	io_write8(a0 + 0x40u, 1u);
	io_write32(a0 + 0x4Cu, 0x3820Au);
	io_write8(a0 + 0x6Cu, 0x28u);
	a6 = part_records_023f54_ADDRESS;
	func_013CDC(a0, p_d4, &ignored, &a6);
	*p_d6 = 0u;
	r46 = 0u;
	d7 = 0u;
	func_04715C(d3, d7, a0, p_d4, p_d5, p_d6, p_a5);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
}

void func_023F6C(void)
{
}

uint32_t func_023F6E(uint32_t d6, uint16_t d7, uint32_t a0)
{
	d6 = func_023F78(d6, d7, a0);
	io_write8(a0 + 0x102u, io_read8(a0 + 0x102u) | 4u);
	return d6;
}

uint32_t func_023F78(uint32_t d6, uint32_t d7, uint32_t a0)
{
	uint8_t d1 = 0;

	d7 = func_023FCA(d7, a0);
	d7 = func_014526(d7);
	d6 = (d6 & ~0xFFFFu) | ((uint16_t)d6 >> 8);
	if (((d7 + d6) & 0x10u) == 0u)
	{
		r41 = 2u;
		d1 = 2u;
		r46 = d6 & 0xFFu;
		func_023F96(d1, a0);
		return d6;
	}
	r41 = 3u;
	d1 = 3u;
	r46 = d6 & 0xFFu;
	func_023F96(d1, a0);
	return d6;
}

void func_023F96(uint8_t d1, uint32_t a0)
{
	uint8_t d7 = 0;

	io_write8(a0 + 0x2Au, d1);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
	io_write8(a0 + 0x60u, 0u);
	io_write16(a0 + 0x22u, 0u);
	io_write8(a0 + 0x73u, 0u);
	io_write8(a0 + 2u, io_read8(a0 + 2u) | 4u);
	io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) | 4u);
	d7 = 6u;
	func_00B18C(d7, 0u);
}

void func_023FC2(uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;

	func_01C4BE(a0, &d3, p_d4, p_d5, p_d6, p_a5);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

uint32_t func_023FCA(uint32_t d7, uint32_t a0)
{
	uint8_t d1 = 0;

	d1 = io_read8(a0 + 0x6Fu) & 0xFu;
	if (d1 == 3u || d1 == 5u || d1 == 4u)
		d7 = func_0145BA(d7, a0);
	r41 = d1;
	return d7;
}

void func_023FEC(uint16_t d7, uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023ff6, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_024024_ADDRESS:
		*p_d4 = func_024024(a0);
		break;
	case func_024096_ADDRESS:
		func_024096();
		break;
	case func_024098_ADDRESS:
		func_024098(a0);
		break;
	case func_0240A4_ADDRESS:
		func_0240A4(a0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	}
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_024008(uint16_t d7, uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024012, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_024034_ADDRESS:
		*p_d4 = func_024034(a0);
		break;
	case func_024096_ADDRESS:
		func_024096();
		break;
	case func_024098_ADDRESS:
		func_024098(a0);
		break;
	case func_0240A4_ADDRESS:
		func_0240A4(a0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	}
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

uint32_t func_024024(uint32_t a0)
{
	uint32_t a6 = 0;

	a6 = part_records_024076_ADDRESS;
	io_write32(a0 + 0xC8u, 0x15338u);
	return func_024046(a0, a6);
}

uint32_t func_024034(uint32_t a0)
{
	uint32_t a6 = 0;

	a6 = part_records_024086_ADDRESS;
	io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) + 2u);
	io_write32(a0 + 0xC8u, 0x152ACu);
	return func_024046(a0, a6);
}

uint32_t func_024046(uint32_t a0, uint32_t a6)
{
	uint32_t d4 = 0, ignored = 0;

	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 0x40u, 1u);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + 3u);
	io_write32(a0 + 0x4Cu, 0x3820Au);
	io_write8(a0 + 0x6Cu, 0x28u);
	io_write8(a0 + 6u, 1u);
	io_write8(a0 + 0x86u, 1u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_024096(void)
{
}

void func_024098(uint32_t a0)
{
	uint8_t d1 = 0;

	func_023FCA(0u, a0);
	r41 = 6u;
	d1 = 6u;
	func_023F96(d1, a0);
}

void func_0240A4(uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;

	func_01C4BE(a0, &d3, p_d4, p_d5, p_d6, p_a5);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

uint32_t func_0240AC(uint32_t d4, uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		return func_0240E8(a0);
	case 4:
		func_024126();
		return d4;
	}
	unreachable();
}

uint32_t func_0240C0(uint32_t d4, uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		return func_0240F0(a0);
	case 4:
		func_024126();
		return d4;
	}
	unreachable();
}

uint32_t func_0240D4(uint32_t d4, uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		return func_0240F8(a0);
	case 4:
		func_024126();
		return d4;
	}
	unreachable();
}

uint32_t func_0240E8(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write8(a0 + 0x43u, 0u);
	io_write32(a0 + 0x4Cu, 0x3820Au);
	a6 = part_records_02411e_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

uint32_t func_0240F0(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write8(a0 + 0x43u, 1u);
	io_write32(a0 + 0x4Cu, 0x3820Au);
	a6 = part_records_02411e_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

uint32_t func_0240F8(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write8(a0 + 0x43u, 2u);
	io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) + 1u);
	io_write32(a0 + 0x4Cu, 0x3820Au);
	a6 = part_records_02411e_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_024126(void)
{
}

void unreached_024128(uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_024178(a0);
		return;
	case 4:
		func_0241B8();
		return;
	}
}

void unreached_02413c(uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_024180(a0);
		return;
	case 4:
		func_0241B8();
		return;
	}
}

uint32_t func_024150(uint32_t d4, uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		return func_024188(a0);
	case 4:
		func_0241B8();
		return d4;
	}
	unreachable();
}

uint32_t func_024164(uint32_t d4, uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		return func_024190(a0);
	case 4:
		func_0241B8();
		return d4;
	}
	unreachable();
}

void func_024178(uint32_t a0)
{
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0;

	mem_write8(a0 + 0x35u, 0u);
	mem_write32(a0 + 0x4Cu, 0x3820Au);
	a6 = type_minus_33_parts_ADDRESS;
	func_013CDC(a0, &ignored, &ignored_2, &a6);
	mem_write8(a0 + 0x31u, mem_read8(a0 + 0x31u) + 1u);
}

void func_024180(uint32_t a0)
{
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0;

	mem_write8(a0 + 0x35u, 1u);
	mem_write32(a0 + 0x4Cu, 0x3820Au);
	a6 = type_minus_33_parts_ADDRESS;
	func_013CDC(a0, &ignored, &ignored_2, &a6);
	mem_write8(a0 + 0x31u, mem_read8(a0 + 0x31u) + 1u);
}

uint32_t func_024188(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write8(a0 + 0x35u, 2u);
	io_write32(a0 + 0x4Cu, 0x3820Au);
	a6 = type_minus_33_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

uint32_t func_024190(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write8(a0 + 0x35u, 3u);
	io_write32(a0 + 0x4Cu, 0x3820Au);
	a6 = type_minus_33_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_0241B8(void)
{
}

void func_0241BA(uint32_t a0)
{
	io_write8(a0 + 0x32u, 4u);
	io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
}

void func_0241C6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint8_t d7 = 0;
	uint32_t a6 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x32u);
	io_write8(a0 + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	a6 = mem_read32(mem_read32(r50) + (uint16_t)((uint32_t)io_read8(a0 + 0x43u) << 2));
	*p_d6 = palettes_00fff0_ADDRESS;
	d7 = 0x20u;
	r45 = 0u;
	r50 += 4u;
	func_0242F2(d7, a0, p_d0, p_d1, p_d2, p_d3, p_d5, p_d6, p_a5, &a6);
	io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
}

void func_0242B4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t a6 = 0, d0 = 0;

	d0 = io_read8(a0 + 0x35u);
	d0 = (uint16_t)(d0 << 2);
	a6 = mem_read32(mem_read32(r50) + d0);
	r50 += 4u;
	func_0242D4(a0, a6, &d0, p_d1, p_d2, p_d3, p_d5, p_d6, p_a5);
	io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
	*p_d0 = d0;
}

void func_0242CA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t a6 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x32u);
	io_write8(a0 + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	a6 = io_read32(a0 + 0x40u);
	func_0242D4(a0, a6, p_d0, p_d1, p_d2, p_d3, p_d5, p_d6, p_a5);
}

void func_0242D4(uint32_t a0, uint32_t a6, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d0 = *p_d0;
	uint8_t d7 = 0;

	d0 = (d0 & ~0xFFFFu) | mem_read16(a6);
	io_write16(a0 + 0x32u, d0);
	a6 += 2u;
	if ((uint8_t)d0 == 0xFFu)
	{
		io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
		r40 = d0 & 0xFF00u;
	}
	else
	{
		*p_d6 = (uint16_t)(int8_t)mem_read8(a6);
		a6++;
		d7 = (uint8_t)(uint16_t)(int8_t)mem_read8(a6);
		a6++;
		r45 = (r45 & ~0xFFFFu) | mem_read16(a6);
		a6 += 2u;
		func_0242F2(d7, a0, &d0, p_d1, p_d2, p_d3, p_d5, p_d6, p_a5, &a6);
		io_write32(a0 + 0x40u, a6);
	}
	*p_d0 = d0;
}

void func_0242F2(uint8_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t saved_r50 = 0;

	saved_r50 = r50;
	*p_d6 = (uint16_t)(*p_d6 + io_read16(a0 + 0x50u));
	d7 += io_read16(a0 + 0x54u);
	*p_d5 = r45 & 0xFFu;
	func_00C37A(d7, p_d0, p_d1, p_d2, p_d3, p_d5, p_d6, p_a5, p_a6);
	r50 = saved_r50;
}

void func_02430A(uint32_t a0)
{
	if (unk_104318 == 0u && unk_1060AD != 0u)
		io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
}

void func_024320(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint32_t a6 = 0, d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0;
	uint8_t t1 = 0;

	a6 = mem_read32(r50);
	stack = r50 + 4u;
	func_013D4C(a0, a6, &ignored, &d3, p_d4, p_d5, p_d6, &ignored_2, &ignored_3, p_a5, &extend);
	d0 = r40 & 0xFFu;
	r50 = stack;
	t1 = d0 & 0xFu;
	d0 = t1;
	if (t1 != 0u)
		io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
	*p_d0 = d0;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_024354(uint32_t a0)
{
	uint16_t d7 = 0;
	uint32_t t1 = 0;

	d7 = mem_read16(r50);
	r50 += 2u;
	if ((io_read8(a0 + 0x39u + (int16_t)d7) & 0x10u) != 0u)
		io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
	t1 = a0 + 0x39u + (int16_t)d7;
	io_write8(t1, io_read8(t1) & 0xEFu);
	io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
}

void func_02436E(uint32_t a0)
{
	uint8_t t1 = 0;

	if (io_read8(a0 + 0x74u) == 0u)
	{
		io_write8(a0 + 0x74u, TABLE8(rank_pairs_01593c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return;
	}
	t1 = io_read8(a0 + 0x74u);
	io_write8(a0 + 0x74u, t1 - 1u);
	if (t1 == 1u)
		io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
}

void func_024398(uint32_t a0)
{
	uint16_t d7 = 0;
	uint32_t t1 = 0;

	d7 = mem_read16(r50);
	r50 += 2u;
	if ((io_read8(a0 + 0x39u + (int16_t)d7) & 2u) != 0u)
	{
		io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
		t1 = a0 + 0x39u + (int16_t)d7;
		io_write8(t1, io_read8(t1) & 0xECu);
		unk_105804 |= 1u;
	}
	else if ((io_read8(a0 + 0x39u + (int16_t)d7) & 1u) != 0u)
	{
		io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
		io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
		t1 = a0 + 0x39u + (int16_t)d7;
		io_write8(t1, io_read8(t1) & 0xECu);
		unk_105804 |= 1u;
		return;
	}
}

uint32_t func_0243C2(uint32_t a0)
{
	uint8_t d0 = 0;
	uint16_t d7 = 0;
	uint32_t a2 = 0, count = 0;
	uint16_t t1 = 0;

	a2 = r50 + 1u;
	d0 = mem_read8(r50);
	count = mem_read8(a2);
	count = (uint8_t)(count - 1u);
	a2++;
	do
	{
		d7 = mem_read16(a2);
		io_write8(a0 + 0x27u + (int16_t)d7, d0);
		io_write8(a0 + 0x28u + (int16_t)d7, d0);
		io_write8(a0 + 0x26u + (int16_t)d7, d0);
		t1 = count - 1u;
		count = t1;
		a2 += 2u;
	} while (t1 != 0xFFFFu);
	io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
	r41 = count;
	r50 = a2;
	return count;
}

void func_0243E2(uint16_t d7, uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t jump_target = 0;

	func_02461C(a0);
	jump_target = TABLE32(state_handlers_0243f0, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_024422_ADDRESS:
		func_024422(a0, p_d4, p_d6);
		break;
	case func_0244B8_ADDRESS:
		func_0244B8();
		break;
	case func_0244BA_ADDRESS:
		func_0244BA(a0);
		break;
	case func_0244EE_ADDRESS:
		func_0244EE(a0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	}
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_024402(uint16_t d7, uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t jump_target = 0;

	func_02461C(a0);
	jump_target = TABLE32(state_handlers_024410, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_024466_ADDRESS:
		func_024466(a0, p_d4, p_d6);
		break;
	case func_0244B8_ADDRESS:
		func_0244B8();
		break;
	case func_0244CC_ADDRESS:
		func_0244CC(a0);
		break;
	case func_0244EE_ADDRESS:
		func_0244EE(a0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	}
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_024422(uint32_t a0, uint32_t *p_count, uint32_t *p_count_2)
{
	uint32_t a6 = 0, count = 0, ignored = 0;

	io_write32(a0 + 0x148u, 0x152ACu);
	io_write32(a0 + 0x4Cu, 0x3820Au);
	io_write8(a0 + 0x6Cu, 0x28u);
	a6 = part_records_02444e_ADDRESS;
	func_013CDC(a0, p_count, &ignored, &a6);
	count = func_0247C6(count, a0);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count & 0xFFFFu);
}

void func_024466(uint32_t a0, uint32_t *p_count, uint32_t *p_count_2)
{
	uint32_t a6 = 0, count = 0, ignored = 0;

	io_write32(a0 + 0x148u, 0x15338u);
	io_write32(a0 + 0x4Cu, 0x3820Au);
	a6 = type_minus_27_parts_ADDRESS;
	func_013CDC(a0, p_count, &ignored, &a6);
	io_write8(a0 + 6u, 1u);
	io_write8(a0 + 0x86u, 1u);
	io_write8(a0 + 0x106u, 1u);
	count = func_04719A(count, a0);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count & 0xFFFFu);
}

void func_0244B8(void)
{
}

void func_0244BA(uint32_t a0)
{
	uint8_t d7 = 0;

	func_023FCA(0u, a0);
	io_write8(a0 + 0x2Au, 4u);
	io_write8(a0 + 2u, io_read8(a0 + 2u) & ~4u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
	io_write8(a0 + 0x60u, 0u);
	io_write16(a0 + 0x22u, 0u);
	io_write8(a0 + 0x73u, 0u);
	d7 = 6u;
	func_00B18C(d7, 0u);
}

void func_0244CC(uint32_t a0)
{
	uint8_t d7 = 0;

	io_write8(a0 + 0x2Au, 7u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
	io_write8(a0 + 0x60u, 0u);
	io_write16(a0 + 0x22u, 0u);
	io_write8(a0 + 0x73u, 0u);
	d7 = 6u;
	func_00B18C(d7, 0u);
}

void func_0244EE(uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;

	func_01C4BE(a0, &d3, p_d4, p_d5, p_d6, p_a5);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_0244F6(uint16_t d7, uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024500, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_024512_ADDRESS:
		*p_d4 = func_024512(a0);
		break;
	case func_02456C_ADDRESS:
		func_02456C();
		break;
	case func_02456E_ADDRESS:
		func_02456E(a0);
		break;
	case func_024594_ADDRESS:
		func_024594(a0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	}
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

uint32_t func_024512(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x148u, 0x152ACu);
	if (unk_10430B == 0u && unk_104300 == 0u)
		io_write32(a0 + 0x148u, 0x15354u);
	io_write32(a0 + 0x4Cu, 0x3820Au);
	io_write8(a0 + 0x6Cu, 0x28u);
	a6 = type_minus_8_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_02456C(void)
{
}

void func_02456E(uint32_t a0)
{
	uint8_t d7 = 0;

	func_023FCA(0u, a0);
	io_write8(a0 + 0x2Au, 5u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
	io_write8(a0 + 0x60u, 0u);
	io_write16(a0 + 0x22u, 0u);
	io_write8(a0 + 0x73u, 0u);
	d7 = 6u;
	func_00B18C(d7, 0u);
}

void func_024594(uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;

	func_01C4BE(a0, &d3, p_d4, p_d5, p_d6, p_a5);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_02459C(uint16_t d7, uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0245a6, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_0245B8_ADDRESS:
		*p_d4 = func_0245B8(a0);
		break;
	case func_0245F0_ADDRESS:
		func_0245F0();
		break;
	case func_0245F2_ADDRESS:
		func_0245F2(a0);
		break;
	case func_024614_ADDRESS:
		func_024614(a0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	}
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

uint32_t func_0245B8(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x3820Au);
	io_write8(a0 + 0x6Cu, 0x29u);
	a6 = type_minus_70_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_0245F0(void)
{
}

void func_0245F2(uint32_t a0)
{
	uint8_t d7 = 0;

	io_write8(a0 + 0x2Au, 8u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
	io_write8(a0 + 0x60u, 0u);
	io_write16(a0 + 0x22u, 0u);
	io_write8(a0 + 0x73u, 0u);
	d7 = 6u;
	func_00B18C(d7, 0u);
}

void func_024614(uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;

	func_01C4BE(a0, &d3, p_d4, p_d5, p_d6, p_a5);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_02461C(uint32_t a0)
{
	uint32_t a1 = 0;

	r49 = a0;
	a1 = r49;
	func_024624(a0, a1);
}

void func_024620(uint32_t a0)
{
	uint32_t a1 = 0;

	r49 = a0 + 0x80u;
	a1 = r49;
	func_024624(a0, a1);
}

void func_024624(uint32_t a0, uint32_t a1)
{
	uint16_t d1 = 0;

	if ((io_read8(a0 + 2u) & 0x20u) != 0u)
	{
		io_write16(a1 + 8u, io_read16(a1 + 8u) + unk_104116);
		d1 = (uint16_t)(0u - unk_104114);
		io_write16(a1 + 0xCu, io_read16(a1 + 0xCu) + d1);
		r41 = d1;
		return;
	}
	io_write16(a1 + 8u, io_read16(a1 + 8u) + unk_104112);
	d1 = (uint16_t)(0u - unk_104110);
	io_write16(a1 + 0xCu, io_read16(a1 + 0xCu) + d1);
	r41 = d1;
}

void func_02465C(uint32_t a0)
{
	uint16_t d7 = 0;

	d7 = mem_read16(r50);
	r50 += 2u;
	if ((io_read8(a0 + 0x16u + (int16_t)d7) & 4u) != 0u)
	{
		io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
		io_write8(a0 + 0x74u, 0xCu);
		io_write8(a0 + 0x73u, 0u);
	}
}

void func_024676(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint16_t d5 = 0, d6 = 0, d7 = 0;
	uint16_t t1 = 0;

	d6 = io_read16(a0 + 0xC0u);
	d7 = io_read16(a0 + 0xC2u);
	t1 = io_read16(a0 + 0x50u);
	d5 = (uint16_t)(t1 - d6);
	if (d6 <= t1 && d5 < (uint16_t)(d7 - d6 + 1u))
	{
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
	}
	r45 = d5 & 0xFFu;
	r46 = d6 & 0xFFu;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
}

uint32_t func_0246A0(uint32_t d6, uint32_t d7, uint32_t a0)
{
	uint16_t d7_2 = 0;

	d7 = func_014526(d7);
	d7 = ((uint16_t)d7 >> 1) & 0xEu;
	d6 = (d6 & ~0xFFFFu) | data_0246c8[d7 / 2u];
	d7_2 = rom_0246CA[d7 / 2u];
	io_write16(a0 + 0xC0u, d6);
	io_write16(a0 + 0xC2u, d7_2);
	io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
	r46 = d6 & 0xFFu;
	return d6;
}

void func_0246E8(uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint16_t d0 = 0, d7 = 0;
	uint32_t a2 = 0;
	uint8_t t1 = 0;

	a2 = r50 + 2u;
	d7 = mem_read16(r50);
	d0 = mem_read16(a2);
	r40 = (r40 & ~0xFFFFu) | d0;
	a2 += 2u;
	if (io_read8(a0 + 0x73u) == 0u)
	{
		d7 = (uint16_t)((uint32_t)unk_104310 << 1);
		io_write8(a0 + 0x72u, mem_read8(mem_read32(a2) + d7));
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		a2 += 4u;
	}
	func_02471A((uint8_t)d0, d7, a0, p_d3, p_d4, &d5, &d6);
	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
		io_write16(a0 + 0x72u, 0u);
	}
	r50 = a2;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02471A(uint8_t d0, uint32_t d7, uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t zero = 0;
	uint8_t d0_2 = 0;
	uint32_t a4 = 0, a6 = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, saved_r40 = 0;
	uint8_t t1 = 0;

	saved_r40 = r40;
	t1 = io_read8(a0 + 0x74u);
	io_write8(a0 + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		a4 = a0 + (int16_t)d7;
		stack = d0;
		func_0145F6(a0, a4, &ignored, p_d3, p_d4, &d5, &d6, &d7);
		io_write8(a0 + 0x74u, io_read8(a0 + 0x74u) + 1u);
		func_014696(a4, &ignored_2, &a6, &zero);
		d0_2 = (uint8_t)stack;
		if (zero == 0u)
		{
			stack = d0_2;
			func_01477E(a0, a4, a6, &d5, &d6, &ignored_2);
			io_write8(a4 + 0x26u, io_read8(a4 + 0x28u));
			io_write8(a0 + 0x13u, stack);
			io_write8(a0 + 0x16u, 0u);
			io_write8(a0 + 0x74u, 8u);
		}
	}
	r40 = saved_r40;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

uint32_t func_0247C6(uint32_t count, uint32_t a0)
{
	uint8_t d7 = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	count = (count & ~0xFFu) | io_read8(a0 + 0x21u);
	count = (count & ~0xFFFFu) | (uint16_t)(int8_t)count;
	count = (count & ~0xFFFFu) | (uint16_t)(count - 1u);
	a6 = a0;
	do
	{
		d7 = io_read8(a6 + 0x19u) & 0x9Fu;
		if (unk_104300 != 2u)
			d7 |= 0x20u;
		else
			d7 |= 0x40u;
		io_write8(a6 + 0x19u, d7);
		a6 += 0x80u;
		t1 = count - 1u;
		count = (count & ~0xFFFFu) | t1;
	} while (t1 != 0xFFFFu);
	r46 = count & 0xFFu;
	return count;
}

void stream_handler_0247fa(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint32_t a6 = 0, ignored = 0;

	a6 = child_script_024810_ADDRESS;
	func_013D4C(a0, a6, &ignored, &d3, p_d4, p_d5, p_d6, p_a3, p_a4, p_a5, &extend);
	*p_d0 = r40 & 0xFFu;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_024818(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024822, 0x4u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_024834_ADDRESS:
		func_024834(a0, p_d4, p_d5, p_d6);
		break;
	case func_024878_ADDRESS:
		func_024878(d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_0248E0_ADDRESS:
		func_0248E0(a0);
		break;
	}
}

void func_024834(uint32_t a0, uint32_t *p_count, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;
	uint32_t a6 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x3D4AAu);
	a6 = type_minus_71_parts_ADDRESS;
	func_013CDC(a0, p_count, &ignored, &a6);
	func_0248FE(a0, &d5, p_d6);
	r46 = (r46 & ~0xFFu) | (*p_d6 & 0xFFu);
	io_write16(a0 + 0x78u, (*p_d6 & ~0xFFu) | (r46 & 0xFFu));
	io_write8(a0 + 0x13u, 6u);
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0x86u, 0x40u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_024878(uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d7_3 = 0;
	uint16_t d7 = 0;
	uint32_t d7_2 = 0;

	*p_d6 = 0u;
	r46 = 0u;
	d7 = 0xFFF8u;
	func_04715C(d3, d7, a0, p_d4, p_d5, p_d6, p_a5);
	func_01CAE4(a0);
	if ((int16_t)io_read16(a0 + 0x7Cu) < 0)
	{
		*p_d6 = 0u;
		r46 = 0u;
		d7_2 = 0xFFF8u;
		func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7_2, p_a5, &carry, &extend);
		r44 = *p_d4 & 0xFFFFu;
		if (carry)
		{
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - 8u);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
			io_write8(a0 + 3u, io_read8(a0 + 3u) | 0x30u);
			d7_3 = 3u;
			func_00B18C(d7_3, 0u);
			io_write32(a0 + 0x4Cu, 0x305FAu);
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
	}
}

void func_0248E0(uint32_t a0)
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

void func_0248FE(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint16_t d5 = (uint16_t)*p_d5;
	uint32_t carry = 0;
	uint16_t d7_2 = 0;
	uint32_t d6 = 0, d7 = 0, ignored = 0;
	uint16_t t3 = 0;
	uint32_t t1 = 0, t2 = 0;

	func_01E898(&ignored, &d7, &carry);
	if (carry == 0u)
	{
		d7 = func_014526(d7);
		d6 = (uint16_t)d7;
		io_write16(a0 + 0x7Cu, ((d7 & 7u) + 1u) << 7);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
		d6 = d6 >> 8;
		d6 = d6 & 7u;
		d6 = (uint16_t)(d6 << 6);
		d6 = (uint16_t)(d6 + 0x100u);
		d6 = (uint16_t)(0u - d6);
	}
	else
	{
		io_write32(a0 + 0x40u, r49);
		io_write8(a0 + 0xC0u, 0u);
		t1 = io_read32(a0 + 0x50u);
		t2 = io_read32(r49 + 0x50u);
		d6 = t2 - t1;
		if (t2 < t1)
		{
			d6 = 0u - d6;
			io_write8(a0 + 0xC0u, 1u);
		}
		d7_2 = 0x200u;
		d6 = d6 >> 8;
		d6 = 0x33u == 0u ? d6 : d6 / 0x33u;
		r46 = d6;
		if (0x33u == 0u)
			func_001ED4();
		d6 = d6 & ~0x3Fu;
		t3 = d6;
		d5 = (uint16_t)(t3 - 0x600u);
		if (t3 >= 0x600u)
		{
			d5 &= 0x1C0u;
			d7_2 += d5;
			d6 = (d6 & ~0xFFFFu) | 0x600u;
		}
		io_write16(a0 + 0x7Cu, d7_2);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
		if (io_read8(a0 + 0xC0u) != 0u)
			d6 = (d6 & ~0xFFFFu) | (uint16_t)(0u - d6);
		r45 = d5 & 0xFFu;
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
	*p_d6 = d6;
}

uint32_t func_02497E(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(handlers_024988, 0x4u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_02499A_ADDRESS:
		return func_02499A(a0);
	case func_0249BC_ADDRESS:
		func_0249BC();
		return d4;
	case func_0249BE_ADDRESS:
		func_0249BE();
		return d4;
	}
	unreachable();
}

uint32_t func_02499A(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x38F64u);
	a6 = type_minus_3_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_0249BC(void)
{
}

void func_0249BE(void)
{
}

void func_0249C0(void)
{
}
