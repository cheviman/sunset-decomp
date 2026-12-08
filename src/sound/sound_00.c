/**
 *    Name:        sound_00.c
 *    Description: the sound program's functions, part 00 (in the order of their Z80 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the Z80 sound program decompiled into C by
 *    tools/decompile_sound.py, with the names of sound_symbols.txt.
 */
#include "sound.h"

/* The reset: answers 0 on both ports to the 68000, keeps the board's first command, keeps the self
   test's failures in A' (83: bits 0 and 1 set), adds up the program's 60 KB (a sum of EA4E clears bit 1)
   and tests the RAM with four patterns (all read back clears bit 0); bits 0, 1 and 7 of it go to the
   68000's port FA02, then sound_main. */
void BOARD_ORIGINAL(sound_reset)(void)
{
	uint8_t a = 0, b = 0;
	uint16_t de = 0, hl = 0, ignored16 = 0, ignored16_2 = 0;
	uint8_t t1 = 0;

	z80_block(52);
	interrupts_off();
	z80_write8(PCM_FA02, 0u);
	z80_write8(PCM_FA03, 0u);
	z80_block(81);
	unk_F698 = z80_read8(PCM_FA00);
	a_alt = 0x83u;
	z80_write8(PCM_FA02, 0u);
	de = 0u;
	hl = 0u;
	b = 0u;
	for (;;)
	{
		z80_block(46);
		hl += ((uint32_t)b << 8) | z80_read8(de);
		de++;
		if (de >> 8 == 0xF0u)
			break;
		z80_cycles(5);
	}
	z80_block(21);
	if (hl >> 8 == 0xEAu)
	{
		z80_block(21);
		if ((uint8_t)hl == 0x4Eu)
		{
			z80_block(16);
			a_alt = a_alt & ~2u;
		}
	}
	z80_block(7);
	b = 0u;
	do
	{
		z80_block(10);
		hl = FM_0;
		do
		{
			z80_block(28);
			z80_write8(hl, b);
			if (z80_read8(hl) != b)
			{
				z80_block(38);
				a = a_alt & 0x83u;
				z80_write8(PCM_FA02, a);
				a_alt = a;
				sound_main(&ignored16, &ignored16_2);
				return;
			}
			z80_block(27);
			hl++;
		} while (hl >> 8 != 0xF8u);
		z80_block(25);
		t1 = b;
		b = t1 + 0x55u;
	} while (t1 <= (uint8_t)(t1 + 0x55u));
	z80_block(16);
	a_alt = a_alt & ~1u;
	z80_block(38);
	a = a_alt & 0x83u;
	z80_write8(PCM_FA02, a);
	a_alt = a;
	sound_main(&ignored16, &ignored16_2);
}

/* The 68000's command (IRQ, taken only in the main loop's two windows with interrupts on): points the
   YM2151's registers in HL' and DE', keeps the command (FA00) in command and handles it (sound_command). */
void sound_interrupt(void)
{
	uint8_t a = 0;
	uint16_t bc = 0, ignored16 = 0, ignored16_2 = 0, ix = 0;

	z80_block(42);
	interrupts_off();
	z80_block(50);
	bc_alt = bc;
	de_alt = FM_F800;
	hl_alt = 0xF801u;
	a = z80_read8(PCM_FA00);
	unk_F685 = a;
	sound_command(a, &ignored16, &ignored16_2, &ix);
}

/* The K053260's NMI, armed by a write to FC00: the voices' keys (F687) to the chip's register FA28. */
void sound_nmi(void)
{
	z80_block(68);
	z80_write8(PCM_FA28, unk_F687);
}

/* Sets the stack, clears the RAM, sets the YM2151's timers up, stops every channel (stop_everything),
   clears the K053260's voices and starts it; then the main loop. */
void BOARD_ORIGINAL(sound_main)(uint16_t *p_bc, uint16_t *p_de)
{
	uint8_t a = 0, bc = 0, c = 0, count = 0;
	uint16_t bc_2 = 0, de = 0, hl = 0;

	z80_block(121);
	CHANNEL(FM_0)->unk_00 = 0u;
	move_block(FM_0, 0xF001u, 0x7FFu, 1u);
	de = FM_F800;
	hl = 0xF801u;
	a = 0x14u;
	bc = 0x28u;
	sound_113D(bc, de, hl, a);
	z80_block(31);
	a = 0x12u;
	bc = 0xF2u;
	sound_113D(bc, de, hl, a);
	z80_block(31);
	a = 0x14u;
	bc = 0x2Au;
	sound_113D(bc, de, hl, a);
	z80_block(17);
	stop_everything(&bc_2, &de);
	c = (uint8_t)bc_2;
	z80_block(17);
	hl = 0xFA08u;
	count = 0x27u;
	for (;;)
	{
		z80_block(36);
		z80_write8(hl, 0u);
		hl++;
		count--;
		if (count == 0u)
			break;
		z80_cycles(5);
	}
	z80_block(7);
	count = 0xFFu;
	for (;;)
	{
		z80_block(12);
		count--;
		if (count == 0u)
			break;
		z80_cycles(5);
	}
	z80_block(30);
	z80_write8(PCM_FA2F, 6u);
	bc_2 = ((uint32_t)count << 8) | c;
	*p_bc = bc_2;
	*p_de = de;
}

void stop_everything(uint16_t *p_bc, uint16_t *p_de)
{
	uint8_t a = 0, b = 0, bc = 0, c = 0;
	uint16_t bc_2 = 0, de = 0, hl = 0;

	z80_block(31);
	b = 0u;
	if (CHANNEL(PCM_3)->unk_01 == 0u)
		z80_cycles(5);
	else
	{
		z80_block(28);
		if ((CHANNEL(PCM_3)->unk_02 & 1u) == 0u)
			z80_cycles(5);
		else
		{
			z80_block(27);
			if (CHANNEL(PCM_3)->unk_01 != 1u)
				z80_cycles(5);
			else
			{
				z80_block(7);
				b = 8u;
			}
		}
	}
	z80_block(24);
	a = CHANNEL(PCM_2)->unk_01;
	if (a == 0u)
		z80_cycles(5);
	else
	{
		z80_block(14);
		if (a != 0x39u)
			z80_cycles(5);
		else
		{
			z80_block(15);
			b |= 4u;
		}
	}
	z80_block(453);
	a = b;
	z80_write8(PCM_FA28, a);
	unk_F687 = a;
	unk_F68F = 0u;
	unk_F690 = 0u;
	unk_F691 = 0u;
	unk_F692 = 0u;
	unk_F680 = 0u;
	unk_F681 = 0u;
	unk_F682 = 0u;
	unk_F699 = 0u;
	unk_F694 = 0u;
	unk_F693 = 0u;
	unk_F696 = 0u;
	unk_F697 = 0u;
	unk_F695 = 0u;
	unk_F680 = 0u;
	unk_F684 = 0u;
	unk_F69A = 0u;
	hl = 0u;
	CHANNEL(FM_0)->unk_00 = 0u;
	CHANNEL(FM_0)->unk_01 = 0u;
	CHANNEL(FM_1)->unk_00 = 0u;
	CHANNEL(FM_1)->unk_01 = 0u;
	CHANNEL(FM_2)->unk_00 = 0u;
	CHANNEL(FM_2)->unk_01 = 0u;
	CHANNEL(FM_3)->unk_00 = 0u;
	CHANNEL(FM_3)->unk_01 = 0u;
	CHANNEL(FM_4)->unk_00 = 0u;
	CHANNEL(FM_4)->unk_01 = 0u;
	CHANNEL(FM_5)->unk_00 = 0u;
	CHANNEL(FM_5)->unk_01 = 0u;
	CHANNEL(FM_6)->unk_00 = 0u;
	CHANNEL(FM_6)->unk_01 = 0u;
	CHANNEL(FM_7)->unk_00 = 0u;
	CHANNEL(FM_7)->unk_01 = 0u;
	CHANNEL(PCM_0)->unk_00 = 0u;
	CHANNEL(PCM_0)->unk_01 = 0u;
	CHANNEL(PCM_1)->unk_00 = 0u;
	CHANNEL(PCM_1)->unk_01 = 0u;
	CHANNEL(PCM_2)->unk_00 = 0u;
	CHANNEL(PCM_2)->unk_01 = 0u;
	if (CHANNEL(PCM_0)->unk_01 == 0x93u)
	{
		z80_cycles(5);
		z80_block(16);
		AS16(CHANNEL(PCM_3)->unk_00) = hl;
	}
	else
	{
		z80_block(24);
		if (CHANNEL(PCM_3)->unk_01 == 0u)
		{
			z80_cycles(5);
			z80_block(16);
			AS16(CHANNEL(PCM_3)->unk_00) = hl;
		}
		else
		{
			z80_block(28);
			if ((CHANNEL(PCM_3)->unk_02 & 1u) != 0u)
				z80_cycles(5);
			else
			{
				z80_block(16);
				AS16(CHANNEL(PCM_3)->unk_00) = hl;
			}
		}
	}
	z80_block(64);
	AS16(CHANNEL(PCM_SOUND_CHANNEL)->unk_00) = hl;
	c = (uint8_t)hl;
	de = FM_F800;
	hl = 0xF801u;
	a = 8u;
	bc = c;
	sound_1186(bc, de, hl, a);
	z80_block(21);
	c++;
	bc = c;
	sound_1186(bc, de, hl, a);
	z80_block(21);
	c++;
	bc = c;
	sound_1186(bc, de, hl, a);
	z80_block(21);
	c++;
	bc = c;
	sound_1186(bc, de, hl, a);
	z80_block(21);
	c++;
	bc = c;
	sound_1186(bc, de, hl, a);
	z80_block(21);
	c++;
	bc = c;
	sound_1186(bc, de, hl, a);
	z80_block(21);
	c++;
	bc = c;
	sound_1186(bc, de, hl, a);
	z80_block(21);
	bc = (uint8_t)(c + 1u);
	sound_1186(bc, de, hl, a);
	z80_block(37);
	a = CHANNEL(FM_0)->unk_08;
	bc_2 = 0xDF00u;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_0)->unk_09;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_0)->unk_0A;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_0)->unk_0B;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_1)->unk_08;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_1)->unk_09;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_1)->unk_0A;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_1)->unk_0B;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_2)->unk_08;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_2)->unk_09;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_2)->unk_0A;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_2)->unk_0B;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_3)->unk_08;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_3)->unk_09;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_3)->unk_0A;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_3)->unk_0B;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_4)->unk_08;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_4)->unk_09;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_4)->unk_0A;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_4)->unk_0B;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_5)->unk_08;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_5)->unk_09;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_5)->unk_0A;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_5)->unk_0B;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_6)->unk_08;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_6)->unk_09;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_6)->unk_0A;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_6)->unk_0B;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_7)->unk_08;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_7)->unk_09;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_7)->unk_0A;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_7)->unk_0B;
	sound_1210(de, hl, &bc_2, &a);
	b = (uint8_t)(bc_2 >> 8);
	z80_block(31);
	a = 0x38u;
	c = 0u;
	bc = 0u;
	sound_1186(bc, de, hl, a);
	z80_block(21);
	a++;
	bc = c;
	sound_1186(bc, de, hl, a);
	z80_block(21);
	a++;
	bc = c;
	sound_1186(bc, de, hl, a);
	z80_block(21);
	a++;
	bc = c;
	sound_1186(bc, de, hl, a);
	z80_block(21);
	a++;
	bc = c;
	sound_1186(bc, de, hl, a);
	z80_block(21);
	a++;
	bc = c;
	sound_1186(bc, de, hl, a);
	z80_block(21);
	a++;
	bc = c;
	sound_1186(bc, de, hl, a);
	z80_block(21);
	a++;
	bc = c;
	sound_1186(bc, de, hl, a);
	z80_block(10);
	bc_2 = ((uint32_t)b << 8) | c;
	*p_bc = bc_2;
	*p_de = de;
}

uint16_t sound_045E(void)
{
	uint8_t a = 0, b = 0, bc = 0, c = 0;
	uint16_t bc_2 = 0, de = 0, hl = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	z80_block(31);
	b = 0u;
	if (CHANNEL(PCM_3)->unk_01 == 0u)
		z80_cycles(5);
	else
	{
		z80_block(28);
		if ((CHANNEL(PCM_3)->unk_02 & 1u) == 0u)
			z80_cycles(5);
		else
		{
			z80_block(11);
			b = 8u;
		}
	}
	z80_block(24);
	if (CHANNEL(PCM_2)->unk_01 == 0u)
		z80_cycles(5);
	else
	{
		z80_block(28);
		if ((CHANNEL(PCM_2)->unk_02 & 1u) == 0u)
			z80_cycles(5);
		else
		{
			z80_block(8);
			b |= 4u;
		}
	}
	z80_block(393);
	a = b;
	z80_write8(PCM_FA28, a);
	unk_F687 = a;
	CHANNEL(FM_0)->unk_02 = 0u;
	unk_F68F = 0u;
	unk_F690 = 0u;
	unk_F691 = 0u;
	unk_F692 = 0u;
	unk_F680 = 0u;
	unk_F681 = 0u;
	unk_F682 = 0u;
	unk_F699 = 0u;
	unk_F694 = 0u;
	unk_F693 = 0u;
	unk_F696 = 0u;
	unk_F697 = 0u;
	unk_F695 = 0u;
	unk_F680 = 0u;
	unk_F684 = 0u;
	hl = 0u;
	CHANNEL(FM_0)->unk_00 = 0u;
	CHANNEL(FM_0)->unk_01 = 0u;
	CHANNEL(FM_1)->unk_00 = 0u;
	CHANNEL(FM_1)->unk_01 = 0u;
	CHANNEL(FM_2)->unk_00 = 0u;
	CHANNEL(FM_2)->unk_01 = 0u;
	CHANNEL(FM_3)->unk_00 = 0u;
	CHANNEL(FM_3)->unk_01 = 0u;
	CHANNEL(FM_4)->unk_00 = 0u;
	CHANNEL(FM_4)->unk_01 = 0u;
	CHANNEL(FM_5)->unk_00 = 0u;
	CHANNEL(FM_5)->unk_01 = 0u;
	if (CHANNEL(FM_6)->unk_01 == 0x25u)
		z80_cycles(5);
	else
	{
		z80_block(43);
		AS16(CHANNEL(FM_6)->unk_00) = hl;
		if (CHANNEL(FM_7)->unk_01 == 0x25u)
			z80_cycles(5);
		else
		{
			z80_block(16);
			AS16(CHANNEL(FM_7)->unk_00) = hl;
		}
	}
	z80_block(72);
	AS16(CHANNEL(PCM_0)->unk_00) = hl;
	AS16(CHANNEL(PCM_1)->unk_00) = hl;
	AS16(CHANNEL(PCM_SOUND_CHANNEL)->unk_00) = hl;
	if (CHANNEL(PCM_2)->unk_01 == 0u)
	{
		z80_cycles(5);
		z80_block(16);
		AS16(CHANNEL(PCM_2)->unk_00) = hl;
	}
	else
	{
		z80_block(28);
		if ((CHANNEL(PCM_2)->unk_02 & 1u) != 0u)
			z80_cycles(5);
		else
		{
			z80_block(16);
			AS16(CHANNEL(PCM_2)->unk_00) = hl;
		}
	}
	z80_block(24);
	if (CHANNEL(PCM_3)->unk_01 == 0u)
	{
		z80_cycles(5);
		z80_block(16);
		AS16(CHANNEL(PCM_3)->unk_00) = hl;
	}
	else
	{
		z80_block(28);
		if ((CHANNEL(PCM_3)->unk_02 & 1u) != 0u)
			z80_cycles(5);
		else
		{
			z80_block(16);
			AS16(CHANNEL(PCM_3)->unk_00) = hl;
		}
	}
	z80_block(48);
	c = (uint8_t)hl;
	de = FM_F800;
	hl = 0xF801u;
	a = 8u;
	bc = c;
	sound_1186(bc, de, hl, a);
	z80_block(21);
	c++;
	bc = c;
	sound_1186(bc, de, hl, a);
	z80_block(21);
	c++;
	bc = c;
	sound_1186(bc, de, hl, a);
	z80_block(21);
	c++;
	bc = c;
	sound_1186(bc, de, hl, a);
	z80_block(21);
	c++;
	bc = c;
	sound_1186(bc, de, hl, a);
	z80_block(21);
	c++;
	bc = c;
	sound_1186(bc, de, hl, a);
	z80_block(31);
	a_alt = a;
	a = CHANNEL(FM_6)->unk_01;
	if (a == 0x25u)
		z80_cycles(5);
	else
	{
		z80_block(25);
		t1 = a;
		a = a_alt;
		a_alt = t1;
		c++;
		bc = c;
		sound_1186(bc, de, hl, a);
		z80_block(31);
		a_alt = a;
		a = CHANNEL(FM_7)->unk_01;
		if (a == 0x25u)
			z80_cycles(5);
		else
		{
			z80_block(25);
			t2 = a;
			a = a_alt;
			a_alt = t2;
			bc = (uint8_t)(c + 1u);
			sound_1186(bc, de, hl, a);
		}
	}
	z80_block(37);
	a = CHANNEL(FM_0)->unk_08;
	bc_2 = 0xDF00u;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_0)->unk_09;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_0)->unk_0A;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_0)->unk_0B;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_1)->unk_08;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_1)->unk_09;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_1)->unk_0A;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_1)->unk_0B;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_2)->unk_08;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_2)->unk_09;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_2)->unk_0A;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_2)->unk_0B;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_3)->unk_08;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_3)->unk_09;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_3)->unk_0A;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_3)->unk_0B;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_4)->unk_08;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_4)->unk_09;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_4)->unk_0A;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_4)->unk_0B;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_5)->unk_08;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_5)->unk_09;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_5)->unk_0A;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_5)->unk_0B;
	sound_1210(de, hl, &bc_2, &a);
	z80_block(31);
	a_alt = a;
	a = CHANNEL(FM_6)->unk_01;
	if (a == 0x25u)
		z80_cycles(5);
	else
	{
		z80_block(34);
		a_alt = a;
		a = CHANNEL(FM_6)->unk_08;
		sound_1210(de, hl, &bc_2, &a);
		z80_block(30);
		a = CHANNEL(FM_6)->unk_09;
		sound_1210(de, hl, &bc_2, &a);
		z80_block(30);
		a = CHANNEL(FM_6)->unk_0A;
		sound_1210(de, hl, &bc_2, &a);
		z80_block(30);
		a = CHANNEL(FM_6)->unk_0B;
		sound_1210(de, hl, &bc_2, &a);
		z80_block(31);
		a_alt = a;
		a = CHANNEL(FM_7)->unk_01;
		if (a == 0x25u)
			z80_cycles(5);
		else
		{
			z80_block(34);
			a_alt = a;
			a = CHANNEL(FM_7)->unk_08;
			sound_1210(de, hl, &bc_2, &a);
			z80_block(30);
			a = CHANNEL(FM_7)->unk_09;
			sound_1210(de, hl, &bc_2, &a);
			z80_block(30);
			a = CHANNEL(FM_7)->unk_0A;
			sound_1210(de, hl, &bc_2, &a);
			z80_block(30);
			a = CHANNEL(FM_7)->unk_0B;
			sound_1210(de, hl, &bc_2, &a);
		}
	}
	z80_block(31);
	a = 0x38u;
	c = 0u;
	bc = 0u;
	sound_1186(bc, de, hl, a);
	z80_block(21);
	a++;
	bc = c;
	sound_1186(bc, de, hl, a);
	z80_block(21);
	a++;
	bc = c;
	sound_1186(bc, de, hl, a);
	z80_block(21);
	a++;
	bc = c;
	sound_1186(bc, de, hl, a);
	z80_block(21);
	a++;
	bc = c;
	sound_1186(bc, de, hl, a);
	z80_block(21);
	a++;
	bc = c;
	sound_1186(bc, de, hl, a);
	z80_block(29);
	a_alt = a;
	a = CHANNEL(FM_6)->unk_01;
	if (a == 0x25u)
	{
		z80_cycles(6);
		return de;
	}
	z80_block(25);
	t3 = a;
	a = a_alt;
	a_alt = t3;
	a++;
	bc = c;
	sound_1186(bc, de, hl, a);
	z80_block(21);
	a++;
	bc = c;
	sound_1186(bc, de, hl, a);
	z80_block(29);
	a_alt = a;
	a = CHANNEL(FM_7)->unk_01;
	if (a == 0x25u)
	{
		z80_cycles(6);
		return de;
	}
	z80_block(25);
	t4 = a;
	a = a_alt;
	a_alt = t4;
	a++;
	bc = c;
	sound_1186(bc, de, hl, a);
	z80_block(10);
	return de;
}

/* A pass of the main loop: an NMI armed if a write to FC00 is due, two windows with interrupts on for
   the 68000's command, waits for the YM2151's timer B and starts it again; the counter at F694 (every 32
   or 16 passes F696 and F697 one more, and 045E from 2F on), the tempo divider (F681, which sets F699 on
   its last pass) and the counter at F68D (up to 3A); runs the 8 YM2151 records (F000, F080 ... F380),
   the 4 K053260 ones (F400 ... F580) and the PCM sound record at F600; and moves the random bytes'
   pointer. */
void sound_main_loop(void)
{
	uint8_t a = 0;
	uint16_t channel = 0, channel_2 = 0, de = 0, hl = 0, ix = 0, iy = 0;
	uint8_t t1 = 0, t2 = 0;

	z80_block(24);
	a = unk_F69C;
	if (a == 0u)
		z80_cycles(5);
	else
	{
		z80_block(17);
		interrupts_on();
		z80_write8(NMI_ARM_FC00, a);
		z80_block(24);
		interrupts_off();
	}
	z80_block(8);
	interrupts_on();
	z80_block(64);
	interrupts_off();
	unk_F69C = 0u;
	a = z80_read8(PCM_FA00);
	if (a != 0xFAu)
		z80_cycles(5);
	else
	{
		z80_block(17);
		a = 0u;
		unk_F68E = 0u;
	}
	z80_block(14);
	if (a != 0xFBu)
		z80_cycles(5);
	else
	{
		z80_block(13);
		unk_F68E = a;
	}
	z80_block(30);
	hl = 0xF801u;
	z80_write8(FM_F800, 0x14u);
	do
	{
		z80_block(22);
	} while (((z80_read8(hl) >> 1) & 1u) == 0u);
	z80_block(34);
	z80_write8(hl, 0x2Au);
	a = unk_F694;
	if (a == 0u)
		z80_cycles(5);
	else
	{
		z80_block(24);
		t1 = a;
		unk_F694 = t1 - 1u;
		if (t1 != 1u)
			z80_cycles(5);
		else
		{
			z80_block(24);
			if (unk_F69A != 0u)
			{
				z80_cycles(5);
				z80_block(20);
				unk_F694 = 0x10u;
			}
			else
			{
				z80_block(32);
				unk_F694 = 0x20u;
			}
			z80_block(74);
			unk_F696++;
			a = unk_F697 + 1u;
			unk_F697 = a;
			if (a < 0x2Fu)
				z80_cycles(5);
			else
			{
				z80_block(17);
				de = sound_045E();
			}
		}
	}
	z80_block(24);
	if (unk_F681 == 0u)
		z80_cycles(5);
	else
	{
		z80_block(54);
		unk_F699 = 0u;
		t2 = unk_F682;
		unk_F682 = t2 - 1u;
		if (t2 != 1u)
			z80_cycles(5);
		else
		{
			z80_block(46);
			unk_F699 = 0xFFu;
			unk_F682 = unk_F681;
		}
	}
	z80_block(24);
	a = unk_F68D;
	if (a == 0u)
		z80_cycles(5);
	else
	{
		z80_block(31);
		a++;
		unk_F68D = a;
		if (a != 0x3Au)
			z80_cycles(5);
		else
		{
			z80_block(17);
			unk_F68D = 0u;
		}
	}
	z80_block(45);
	a = 0u;
	channel_2 = FM_0;
	channel = 0xF001u;
	de = sound_127D(de, channel, channel_2, a);
	z80_block(48);
	a = 1u;
	channel_2 = FM_1;
	channel = 0xF081u;
	de = sound_127D(de, channel, channel_2, a);
	z80_block(48);
	a = 2u;
	channel_2 = FM_2;
	channel = 0xF101u;
	de = sound_127D(de, channel, channel_2, a);
	z80_block(48);
	a = 3u;
	channel_2 = FM_3;
	channel = 0xF181u;
	de = sound_127D(de, channel, channel_2, a);
	z80_block(48);
	a = 4u;
	channel_2 = FM_4;
	channel = 0xF201u;
	de = sound_127D(de, channel, channel_2, a);
	z80_block(48);
	a = 5u;
	channel_2 = FM_5;
	channel = 0xF281u;
	de = sound_127D(de, channel, channel_2, a);
	z80_block(48);
	a = 6u;
	channel_2 = FM_6;
	channel = unk_F301_ADDRESS;
	de = sound_127D(de, channel, channel_2, a);
	z80_block(48);
	a = 7u;
	channel_2 = FM_7;
	channel = unk_F381_ADDRESS;
	de = sound_127D(de, channel, channel_2, a);
	z80_block(81);
	unk_F683 = 0u;
	unk_F684 = 0x11u;
	channel_2 = PCM_0;
	channel = 0xF401u;
	iy = 0xFA08u;
	de = sound_40BB(de, channel, channel_2, iy);
	z80_block(81);
	unk_F683 = 1u;
	unk_F684 = 0x22u;
	channel_2 = PCM_1;
	channel = 0xF481u;
	iy = 0xFA10u;
	de = sound_40BB(de, channel, channel_2, iy);
	z80_block(81);
	unk_F683 = 2u;
	unk_F684 = 0x44u;
	channel_2 = PCM_2;
	iy = 0xFA18u;
	channel = 0xF501u;
	de = sound_40BB(de, channel, channel_2, iy);
	z80_block(81);
	unk_F683 = 3u;
	unk_F684 = 0x88u;
	channel_2 = PCM_3;
	iy = 0xFA20u;
	channel = unk_F581_ADDRESS;
	de = sound_40BB(de, channel, channel_2, iy);
	z80_block(81);
	unk_F683 = 2u;
	unk_F684 = 0x88u;
	channel = unk_F601_ADDRESS;
	iy = 0xFA20u;
	ix = PCM_SOUND_CHANNEL;
	sound_4D1E(de, channel, ix, iy);
	z80_block(77);
	hl = unk_F68B + 1u;
	unk_F68B = hl;
	if (hl != 0xB3Cu)
		return;
	z80_block(36);
	unk_F68B = random_bytes_ADDRESS;
}

void sound_command(uint8_t a, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_ix)
{
	uint16_t bc = (uint16_t)*p_bc;
	uint16_t de = (uint16_t)*p_de;
	uint16_t ix = (uint16_t)*p_ix;
	uint8_t a_2 = 0, b = 0, bc_3 = 0, c = 0, count = 0;
	uint16_t bc_2 = 0, channel = 0, channel_2 = 0, de_2 = 0, hl = 0, ignored16 = 0;
	uint16_t saved_hl = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0;
	uint32_t jump_target = 0;

	b = (uint8_t)(bc >> 8);
	z80_block(33);
	c = a;
	a_alt = a;
	a_2 = c;
	de &= 0xFFu;
	if (a_2 == 0u)
		stop_everything(&bc_2, &de);
	else
	{
		z80_block(10);
		if ((int8_t)a_2 >= 0)
		{
			z80_block(12);
			if (a_2 >= 0x72u)
			{
				z80_cycles(6);
				bc_2 = ((uint32_t)b << 8) | c;
			}
			else
			{
				z80_block(175);
				b = (uint8_t)(de >> 8);
				hl = 0x594Au + (uint8_t)(((uint32_t)a_2 << 1) | (a_2 >> 7));
				de = SOUND_ROM16(hl);
				a_2 = z80_read8(de) & 0xFu;
				hl = command_kinds_ADDRESS + (((uint32_t)b << 8) | (uint8_t)(((uint32_t)a_2 << 1) | (a_2 >> 7)));
				a_2 = z80_read8(de) & ~0xFu;
				a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
				a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
				a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
				b = (a_2 >> 1) | ((uint32_t)a_2 << 7);
				de++;
				a_2 = z80_read8(de);
				c = a_2;
				jump_target = SOUND_ROM16(hl);
				switch (jump_target)
				{
				case 0x000E43u:
					z80_block(36);
					channel = PCM_3;
					ix = PCM_3;
					if (a_2 < CHANNEL(PCM_3)->unk_00)
					{
						z80_cycles(6);
						bc_2 = ((uint32_t)b << 8) | c;
					}
					else
					{
						z80_block(10);
						bc_2 = ((uint32_t)b << 8) | c;
						sound_10CF(bc_2, channel, &de, &ix);
					}
					break;
				case 0x000E4Fu:
					z80_block(34);
					channel = PCM_2;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_10CF(bc_2, channel, &de, &ix);
					break;
				case 0x000E59u:
					z80_block(31);
					a_alt = a_2;
					a_2 = unk_F685;
					if (a_2 == 0x39u)
					{
						z80_cycles(5);
						z80_block(20);
						channel = PCM_3;
						bc_2 = ((uint32_t)b << 8) | c;
						sound_10CF(bc_2, channel, &de, &ix);
					}
					else
					{
						z80_block(24);
						channel = 0xF501u;
						if (a_2 == CHANNEL(PCM_2)->unk_01)
						{
							z80_cycles(5);
							z80_block(20);
							a_alt = a_2;
							channel--;
							bc_2 = ((uint32_t)b << 8) | c;
							sound_10CF(bc_2, channel, &de, &ix);
						}
						else
						{
							z80_block(24);
							channel = unk_F581_ADDRESS;
							if (a_2 == CHANNEL(PCM_3)->unk_01)
							{
								z80_cycles(5);
								z80_block(20);
								a_alt = a_2;
								channel--;
								bc_2 = ((uint32_t)b << 8) | c;
								sound_10CF(bc_2, channel, &de, &ix);
							}
							else
							{
								z80_block(18);
								a_2 = 0u;
								if (0u == CHANNEL(channel - 0x1u)->unk_01)
								{
									z80_cycles(5);
									z80_block(20);
									a_alt = a_2;
									channel--;
									bc_2 = ((uint32_t)b << 8) | c;
									sound_10CF(bc_2, channel, &de, &ix);
								}
								else
								{
									z80_block(24);
									channel = 0xF501u;
									if (a_2 == CHANNEL(PCM_2)->unk_01)
									{
										z80_cycles(5);
										z80_block(20);
										a_alt = a_2;
										channel--;
										bc_2 = ((uint32_t)b << 8) | c;
										sound_10CF(bc_2, channel, &de, &ix);
									}
									else
									{
										z80_block(37);
										a_2 = CHANNEL(channel - 0x1u)->unk_00;
										channel = PCM_3;
										if (CHANNEL(PCM_3)->unk_00 <= a_2)
											z80_cycles(5);
										else
										{
											z80_block(10);
											channel = PCM_2;
										}
										z80_block(16);
										t1 = a_2;
										a_2 = a_alt;
										a_alt = t1;
										if (a_2 < CHANNEL(channel)->unk_00)
										{
											z80_cycles(6);
											bc_2 = ((uint32_t)b << 8) | c;
										}
										else
										{
											z80_block(10);
											bc_2 = ((uint32_t)b << 8) | c;
											sound_10CF(bc_2, channel, &de, &ix);
										}
									}
								}
							}
						}
					}
					break;
				case 0x000E93u:
					z80_block(22);
					if (a_2 < CHANNEL(PCM_3)->unk_00)
					{
						z80_cycles(6);
						bc_2 = ((uint32_t)b << 8) | c;
						break;
					}
					z80_block(22);
					channel = PCM_SOUND_CHANNEL;
					if (a_2 < CHANNEL(PCM_SOUND_CHANNEL)->unk_00)
					{
						z80_cycles(6);
						bc_2 = ((uint32_t)b << 8) | c;
						break;
					}
					z80_block(17);
					bc_2 = ((uint32_t)b << 8) | c;
					sound_10CF(bc_2, channel, &de, &ignored16);
					z80_block(20);
					channel = PCM_3;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_10CF(bc_2, channel, &de, &ix);
					break;
				case 0x000EA6u:
					z80_block(41);
					a_alt = a_2;
					a_2 = unk_F685;
					channel = unk_F301_ADDRESS;
					if (a_2 == CHANNEL(FM_6)->unk_01)
					{
						z80_cycles(5);
						z80_block(20);
						a_alt = a_2;
						channel--;
						bc_2 = ((uint32_t)b << 8) | c;
						sound_103E(channel, &bc_2, &de, &ix);
					}
					else
					{
						z80_block(24);
						channel = unk_F381_ADDRESS;
						if (a_2 == CHANNEL(FM_7)->unk_01)
						{
							z80_cycles(5);
							z80_block(20);
							a_alt = a_2;
							channel--;
							bc_2 = ((uint32_t)b << 8) | c;
							sound_103E(channel, &bc_2, &de, &ix);
						}
						else
						{
							z80_block(18);
							a_2 = 0u;
							if (0u == CHANNEL(channel - 0x1u)->unk_01)
							{
								z80_cycles(5);
								z80_block(20);
								a_alt = a_2;
								channel--;
								bc_2 = ((uint32_t)b << 8) | c;
								sound_103E(channel, &bc_2, &de, &ix);
							}
							else
							{
								z80_block(24);
								channel = unk_F301_ADDRESS;
								if (a_2 == CHANNEL(FM_6)->unk_01)
								{
									z80_cycles(5);
									z80_block(20);
									a_alt = a_2;
									channel--;
									bc_2 = ((uint32_t)b << 8) | c;
									sound_103E(channel, &bc_2, &de, &ix);
								}
								else
								{
									z80_block(37);
									a_2 = CHANNEL(channel - 0x1u)->unk_00;
									channel = FM_7;
									if (CHANNEL(FM_7)->unk_00 <= a_2)
										z80_cycles(5);
									else
									{
										z80_block(10);
										channel = FM_6;
									}
									z80_block(16);
									t2 = a_2;
									a_2 = a_alt;
									a_alt = t2;
									if (a_2 < CHANNEL(channel)->unk_00)
									{
										z80_cycles(6);
										bc_2 = ((uint32_t)b << 8) | c;
									}
									else
									{
										z80_block(10);
										bc_2 = ((uint32_t)b << 8) | c;
										sound_103E(channel, &bc_2, &de, &ix);
									}
								}
							}
						}
					}
					break;
				case 0x000ED6u:
					z80_block(27);
					channel = FM_6;
					if (a_2 < CHANNEL(FM_6)->unk_00)
					{
						z80_block(22);
						channel = FM_7;
						if (a_2 < CHANNEL(FM_7)->unk_00)
						{
							z80_cycles(6);
							bc_2 = ((uint32_t)b << 8) | c;
							break;
						}
					}
					z80_block(27);
					a_2 = CHANNEL(PCM_3)->unk_00;
					if (a_2 != c)
					{
						z80_block(5);
						if (c <= a_2)
						{
							z80_cycles(6);
							bc_2 = ((uint32_t)b << 8) | c;
							break;
						}
					}
					z80_block(17);
					bc_2 = ((uint32_t)b << 8) | c;
					sound_103E(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(20);
					channel = PCM_3;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_10CF(bc_2, channel, &de, &ix);
					break;
				case 0x000EF3u:
					z80_block(27);
					hl = PCM_3;
					if (a_2 < CHANNEL(PCM_3)->unk_00)
					{
						z80_block(22);
						hl = PCM_SOUND_CHANNEL;
						if (a_2 < CHANNEL(PCM_SOUND_CHANNEL)->unk_00)
						{
							z80_cycles(6);
							bc_2 = ((uint32_t)b << 8) | c;
							break;
						}
					}
					z80_block(38);
					saved_hl = hl;
					channel = FM_6;
					if (a_2 < CHANNEL(FM_6)->unk_00)
					{
						z80_block(22);
						channel = FM_7;
						if (a_2 < CHANNEL(FM_7)->unk_00)
						{
							z80_cycles(6);
							sound_invalid_jump(saved_hl);
							bc_2 = ((uint32_t)b << 8) | c;
							break;
						}
					}
					z80_block(17);
					bc_2 = ((uint32_t)b << 8) | c;
					sound_103E(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(20);
					channel = saved_hl;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_10CF(bc_2, channel, &de, &ix);
					break;
				case 0x000F13u:
					z80_block(22);
					if (a_2 < CHANNEL(PCM_3)->unk_00)
					{
						z80_cycles(6);
						bc_2 = ((uint32_t)b << 8) | c;
						break;
					}
					z80_block(22);
					if (a_2 < CHANNEL(PCM_SOUND_CHANNEL)->unk_00)
					{
						z80_cycles(6);
						bc_2 = ((uint32_t)b << 8) | c;
						break;
					}
					z80_block(27);
					channel = FM_6;
					if (a_2 < CHANNEL(FM_6)->unk_00)
					{
						z80_block(22);
						channel = FM_7;
						if (a_2 < CHANNEL(FM_7)->unk_00)
						{
							z80_cycles(6);
							bc_2 = ((uint32_t)b << 8) | c;
							break;
						}
					}
					z80_block(17);
					bc_2 = ((uint32_t)b << 8) | c;
					sound_103E(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = PCM_SOUND_CHANNEL;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_10CF(bc_2, channel, &de, &ignored16);
					z80_block(20);
					channel = PCM_3;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_10CF(bc_2, channel, &de, &ix);
					break;
				case 0x000F38u:
					z80_block(24);
					if (CHANNEL(FM_7)->unk_00 <= a_2)
					{
						z80_cycles(5);
						z80_block(24);
						channel = FM_6;
						if (a_2 < CHANNEL(FM_6)->unk_00)
						{
							z80_block(20);
							channel = FM_7;
							bc_2 = ((uint32_t)b << 8) | c;
							sound_103E(channel, &bc_2, &de, &ix);
							break;
						}
						z80_cycles(5);
						z80_block(17);
						bc_2 = ((uint32_t)b << 8) | c;
						sound_103E(channel, &bc_2, &de, &ix);
						b = (uint8_t)(bc_2 >> 8);
						c = (uint8_t)bc_2;
						z80_block(20);
						channel = FM_7;
						bc_2 = ((uint32_t)b << 8) | c;
						sound_103E(channel, &bc_2, &de, &ix);
					}
					else
					{
						z80_block(22);
						channel = FM_6;
						if (a_2 < CHANNEL(FM_6)->unk_00)
						{
							z80_cycles(6);
							bc_2 = ((uint32_t)b << 8) | c;
						}
						else
						{
							z80_block(10);
							bc_2 = ((uint32_t)b << 8) | c;
							sound_103E(channel, &bc_2, &de, &ix);
						}
					}
					break;
				case 0x000F5Bu:
					z80_block(22);
					if (a_2 < CHANNEL(PCM_3)->unk_00)
					{
						z80_cycles(6);
						bc_2 = ((uint32_t)b << 8) | c;
						break;
					}
					z80_block(22);
					if (a_2 < CHANNEL(FM_7)->unk_00)
					{
						z80_cycles(6);
						bc_2 = ((uint32_t)b << 8) | c;
						break;
					}
					z80_block(22);
					channel = FM_6;
					if (a_2 < CHANNEL(FM_6)->unk_00)
					{
						z80_cycles(6);
						bc_2 = ((uint32_t)b << 8) | c;
						break;
					}
					z80_block(17);
					bc_2 = ((uint32_t)b << 8) | c;
					sound_103E(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = FM_7;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_103E(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(20);
					channel = PCM_3;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_10CF(bc_2, channel, &de, &ix);
					break;
				case 0x000F79u:
					z80_block(27);
					hl = PCM_3;
					if (a_2 < CHANNEL(PCM_3)->unk_00)
					{
						z80_block(22);
						hl = PCM_SOUND_CHANNEL;
						if (a_2 < CHANNEL(PCM_SOUND_CHANNEL)->unk_00)
						{
							z80_cycles(6);
							bc_2 = ((uint32_t)b << 8) | c;
							break;
						}
					}
					z80_block(33);
					saved_hl = hl;
					if (a_2 < CHANNEL(FM_7)->unk_00)
					{
						z80_cycles(6);
						sound_invalid_jump(saved_hl);
						bc_2 = ((uint32_t)b << 8) | c;
						break;
					}
					z80_block(22);
					channel = FM_6;
					if (a_2 < CHANNEL(FM_6)->unk_00)
					{
						z80_cycles(6);
						sound_invalid_jump(saved_hl);
						bc_2 = ((uint32_t)b << 8) | c;
						break;
					}
					z80_block(17);
					bc_2 = ((uint32_t)b << 8) | c;
					sound_103E(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = FM_7;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_103E(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(20);
					channel = saved_hl;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_10CF(bc_2, channel, &de, &ix);
					break;
				case 0x000F9Du:
					z80_block(22);
					if (a_2 < CHANNEL(PCM_3)->unk_00)
					{
						z80_cycles(6);
						bc_2 = ((uint32_t)b << 8) | c;
						break;
					}
					z80_block(22);
					if (a_2 < CHANNEL(PCM_SOUND_CHANNEL)->unk_00)
					{
						z80_cycles(6);
						bc_2 = ((uint32_t)b << 8) | c;
						break;
					}
					z80_block(22);
					if (a_2 < CHANNEL(FM_7)->unk_00)
					{
						z80_cycles(6);
						bc_2 = ((uint32_t)b << 8) | c;
						break;
					}
					z80_block(22);
					channel = FM_6;
					if (a_2 < CHANNEL(FM_6)->unk_00)
					{
						z80_cycles(6);
						bc_2 = ((uint32_t)b << 8) | c;
						break;
					}
					z80_block(17);
					bc_2 = ((uint32_t)b << 8) | c;
					sound_103E(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = FM_7;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_103E(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = PCM_SOUND_CHANNEL;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_10CF(bc_2, channel, &de, &ignored16);
					z80_block(20);
					channel = PCM_3;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_10CF(bc_2, channel, &de, &ix);
					break;
				case 0x000FC6u:
					z80_block(27);
					channel = FM_0;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_103E(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = FM_1;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_103E(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = FM_2;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_103E(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = FM_3;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_103E(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = FM_4;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_103E(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = FM_5;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_103E(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = FM_6;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_103E(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = FM_7;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_103E(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
				case 0x000FF6u:
					z80_block(27);
					channel = PCM_0;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_10CF(bc_2, channel, &de, &ignored16);
					z80_block(27);
					channel = PCM_1;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_10CF(bc_2, channel, &de, &ignored16);
					z80_block(27);
					channel = PCM_2;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_10CF(bc_2, channel, &de, &ignored16);
					z80_block(20);
					channel = PCM_3;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_10CF(bc_2, channel, &de, &ix);
					break;
				case 0x00100Eu:
					z80_block(27);
					channel = FM_0;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_103E(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = FM_1;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_103E(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = FM_2;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_103E(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = FM_3;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_103E(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = FM_4;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_103E(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = FM_5;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_103E(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = FM_6;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_103E(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(20);
					channel = FM_7;
					bc_2 = ((uint32_t)b << 8) | c;
					sound_103E(channel, &bc_2, &de, &ix);
					break;
				}
			}
		}
		else
		{
			z80_block(14);
			if (a_2 != 0xFAu)
			{
				z80_cycles(5);
				z80_block(14);
				if (a_2 != 0xFBu)
				{
					z80_cycles(5);
					z80_block(17);
					if (a_2 == 0xFCu)
					{
						z80_block(118);
						z80_write8(PCM_FA03, 0u);
						a_alt = 0x84u;
						z80_write8(PCM_FA2F, 1u);
						hl = 0u;
						z80_write8(PCM_FA0C, 0u);
						z80_write8(PCM_FA0D, 0u);
						z80_write8(PCM_FA0E, 0u);
						count = 0u;
						c = 0u;
						de_2 = 0u;
						for (;;)
						{
							z80_block(30);
							if (z80_read8(PCM_FA00) == 0xFFu)
							{
								sound_main(&bc_2, &de);
								break;
							}
							for (;;)
							{
								z80_block(36);
								de_2 = z80_read8(PCM_FA2E);
								hl += de_2;
								count--;
								if (count == 0u)
									break;
								z80_cycles(5);
							}
							z80_block(11);
							t3 = c;
							c = t3 - 1u;
							if (t3 != 1u)
							{
								z80_cycles(5);
								continue;
							}
							z80_block(20);
							z80_write8(PCM_FA0E, 1u);
							for (;;)
							{
								z80_block(30);
								if (z80_read8(PCM_FA00) == 0xFFu)
								{
									sound_main(&bc_2, &de);
									break;
								}
								for (;;)
								{
									z80_block(36);
									de_2 = z80_read8(PCM_FA2E);
									hl += de_2;
									count--;
									if (count == 0u)
										break;
									z80_cycles(5);
								}
								z80_block(11);
								t4 = c;
								c = t4 - 1u;
								if (t4 != 1u)
								{
									z80_cycles(5);
									continue;
								}
								z80_block(20);
								z80_write8(PCM_FA0E, 2u);
								for (;;)
								{
									z80_block(30);
									if (z80_read8(PCM_FA00) == 0xFFu)
									{
										sound_main(&bc_2, &de);
										break;
									}
									for (;;)
									{
										z80_block(36);
										de_2 = z80_read8(PCM_FA2E);
										hl += de_2;
										count--;
										if (count == 0u)
											break;
										z80_cycles(5);
									}
									z80_block(11);
									t5 = c;
									c = t5 - 1u;
									if (t5 != 1u)
									{
										z80_cycles(5);
										continue;
									}
									z80_block(20);
									z80_write8(PCM_FA0E, 3u);
									for (;;)
									{
										z80_block(30);
										if (z80_read8(PCM_FA00) == 0xFFu)
										{
											sound_main(&bc_2, &de);
											break;
										}
										for (;;)
										{
											z80_block(36);
											de_2 = z80_read8(PCM_FA2E);
											hl += de_2;
											count--;
											if (count == 0u)
												break;
											z80_cycles(5);
										}
										z80_block(11);
										t6 = c;
										c = t6 - 1u;
										if (t6 != 1u)
										{
											z80_cycles(5);
											continue;
										}
										z80_block(20);
										z80_write8(PCM_FA0E, 4u);
										for (;;)
										{
											z80_block(30);
											if (z80_read8(PCM_FA00) == 0xFFu)
											{
												sound_main(&bc_2, &de);
												break;
											}
											for (;;)
											{
												z80_block(36);
												de_2 = z80_read8(PCM_FA2E);
												hl += de_2;
												count--;
												if (count == 0u)
													break;
												z80_cycles(5);
											}
											z80_block(11);
											t7 = c;
											c = t7 - 1u;
											if (t7 != 1u)
											{
												z80_cycles(5);
												continue;
											}
											z80_block(20);
											z80_write8(PCM_FA0E, 5u);
											for (;;)
											{
												z80_block(30);
												if (z80_read8(PCM_FA00) == 0xFFu)
												{
													sound_main(&bc_2, &de);
													break;
												}
												for (;;)
												{
													z80_block(36);
													de_2 = z80_read8(PCM_FA2E);
													hl += de_2;
													count--;
													if (count == 0u)
														break;
													z80_cycles(5);
												}
												z80_block(11);
												t8 = c;
												c = t8 - 1u;
												if (t8 != 1u)
												{
													z80_cycles(5);
													continue;
												}
												z80_block(20);
												z80_write8(PCM_FA0E, 6u);
												for (;;)
												{
													z80_block(30);
													if (z80_read8(PCM_FA00) == 0xFFu)
													{
														sound_main(&bc_2, &de);
														break;
													}
													for (;;)
													{
														z80_block(36);
														de_2 = z80_read8(PCM_FA2E);
														hl += de_2;
														count--;
														if (count == 0u)
															break;
														z80_cycles(5);
													}
													z80_block(11);
													t9 = c;
													c = t9 - 1u;
													if (t9 != 1u)
													{
														z80_cycles(5);
														continue;
													}
													z80_block(20);
													z80_write8(PCM_FA0E, 7u);
													for (;;)
													{
														z80_block(30);
														if (z80_read8(PCM_FA00) == 0xFFu)
														{
															sound_main(&bc_2, &de);
															break;
														}
														for (;;)
														{
															z80_block(36);
															de_2 = z80_read8(PCM_FA2E);
															hl += de_2;
															count--;
															if (count == 0u)
																break;
															z80_cycles(5);
														}
														z80_block(11);
														t10 = c;
														c = t10 - 1u;
														if (t10 != 1u)
														{
															z80_cycles(5);
															continue;
														}
														z80_block(20);
														z80_write8(PCM_FA0E, 8u);
														for (;;)
														{
															z80_block(30);
															if (z80_read8(PCM_FA00) == 0xFFu)
															{
																sound_main(&bc_2, &de);
																break;
															}
															for (;;)
															{
																z80_block(36);
																de_2 = z80_read8(PCM_FA2E);
																hl += de_2;
																count--;
																if (count == 0u)
																	break;
																z80_cycles(5);
															}
															z80_block(11);
															t11 = c;
															c = t11 - 1u;
															if (t11 != 1u)
															{
																z80_cycles(5);
																continue;
															}
															z80_block(20);
															z80_write8(PCM_FA0E, 9u);
															for (;;)
															{
																z80_block(30);
																if (z80_read8(PCM_FA00) == 0xFFu)
																{
																	sound_main(&bc_2, &de);
																	break;
																}
																for (;;)
																{
																	z80_block(36);
																	de_2 = z80_read8(PCM_FA2E);
																	hl += de_2;
																	count--;
																	if (count == 0u)
																		break;
																	z80_cycles(5);
																}
																z80_block(11);
																t12 = c;
																c = t12 - 1u;
																if (t12 != 1u)
																{
																	z80_cycles(5);
																	continue;
																}
																z80_block(20);
																z80_write8(PCM_FA0E, 0xAu);
																for (;;)
																{
																	z80_block(30);
																	if (z80_read8(PCM_FA00) == 0xFFu)
																	{
																		sound_main(&bc_2, &de);
																		break;
																	}
																	for (;;)
																	{
																		z80_block(36);
																		de_2 = z80_read8(PCM_FA2E);
																		hl += de_2;
																		count--;
																		if (count == 0u)
																			break;
																		z80_cycles(5);
																	}
																	z80_block(11);
																	t13 = c;
																	c = t13 - 1u;
																	if (t13 != 1u)
																	{
																		z80_cycles(5);
																		continue;
																	}
																	z80_block(20);
																	z80_write8(PCM_FA0E, 0xBu);
																	for (;;)
																	{
																		z80_block(30);
																		if (z80_read8(PCM_FA00) == 0xFFu)
																		{
																			sound_main(&bc_2, &de);
																			break;
																		}
																		for (;;)
																		{
																			z80_block(36);
																			de_2 = z80_read8(PCM_FA2E);
																			hl += de_2;
																			count--;
																			if (count == 0u)
																				break;
																			z80_cycles(5);
																		}
																		z80_block(11);
																		t14 = c;
																		c = t14 - 1u;
																		if (t14 != 1u)
																		{
																			z80_cycles(5);
																			continue;
																		}
																		z80_block(20);
																		z80_write8(PCM_FA0E, 0xCu);
																		for (;;)
																		{
																			z80_block(30);
																			if (z80_read8(PCM_FA00) == 0xFFu)
																			{
																				sound_main(&bc_2, &de);
																				break;
																			}
																			for (;;)
																			{
																				z80_block(36);
																				de_2 = z80_read8(PCM_FA2E);
																				hl += de_2;
																				count--;
																				if (count == 0u)
																					break;
																				z80_cycles(5);
																			}
																			z80_block(11);
																			t15 = c;
																			c = t15 - 1u;
																			if (t15 != 1u)
																			{
																				z80_cycles(5);
																				continue;
																			}
																			z80_block(20);
																			z80_write8(PCM_FA0E, 0xDu);
																			for (;;)
																			{
																				z80_block(30);
																				if (z80_read8(PCM_FA00) == 0xFFu)
																				{
																					sound_main(&bc_2, &de);
																					break;
																				}
																				for (;;)
																				{
																					z80_block(36);
																					de_2 = z80_read8(PCM_FA2E);
																					hl += de_2;
																					count--;
																					if (count == 0u)
																						break;
																					z80_cycles(5);
																				}
																				z80_block(11);
																				t16 = c;
																				c = t16 - 1u;
																				if (t16 != 1u)
																				{
																					z80_cycles(5);
																					continue;
																				}
																				z80_block(20);
																				z80_write8(PCM_FA0E, 0xEu);
																				for (;;)
																				{
																					z80_block(30);
																					if (z80_read8(PCM_FA00) == 0xFFu)
																					{
																						sound_main(&bc_2, &de);
																						break;
																					}
																					for (;;)
																					{
																						z80_block(36);
																						de_2 = z80_read8(PCM_FA2E);
																						hl += de_2;
																						count--;
																						if (count == 0u)
																							break;
																						z80_cycles(5);
																					}
																					z80_block(11);
																					t17 = c;
																					c = t17 - 1u;
																					if (t17 != 1u)
																					{
																						z80_cycles(5);
																						continue;
																					}
																					z80_block(20);
																					z80_write8(PCM_FA0E, 0xFu);
																					for (;;)
																					{
																						z80_block(30);
																						if (z80_read8(PCM_FA00) == 0xFFu)
																						{
																							sound_main(&bc_2, &de);
																							break;
																						}
																						for (;;)
																						{
																							z80_block(36);
																							de_2 = z80_read8(PCM_FA2E);
																							hl += de_2;
																							count--;
																							if (count == 0u)
																								break;
																							z80_cycles(5);
																						}
																						z80_block(11);
																						t18 = c;
																						c = t18 - 1u;
																						if (t18 != 1u)
																						{
																							z80_cycles(5);
																							continue;
																						}
																						z80_block(38);
																						z80_write8(PCM_FA2F, 2u);
																						if (hl >> 8 != 0xB9u)
																							z80_cycles(5);
																						else
																						{
																							z80_block(18);
																							if ((uint8_t)hl != 0x9Au)
																								z80_cycles(5);
																							else
																							{
																								z80_block(16);
																								a_alt = a_alt & ~4u;
																							}
																						}
																						z80_block(21);
																						a_2 = a_alt;
																						z80_write8(PCM_FA03, a_2);
																						a_alt = a_2;
																						sound_main(&bc_2, &de);
																						break;
																					}
																					break;
																				}
																				break;
																			}
																			break;
																		}
																		break;
																	}
																	break;
																}
																break;
															}
															break;
														}
														break;
													}
													break;
												}
												break;
											}
											break;
										}
										break;
									}
									break;
								}
								break;
							}
							break;
						}
					}
					else
					{
						z80_block(17);
						if (a_2 == 0xFDu)
						{
							z80_block(50);
							unk_F694 = 0x1Au;
							unk_F69A = 1u;
							bc_2 = ((uint32_t)b << 8) | c;
						}
						else
						{
							z80_block(17);
							if (a_2 == 0xFEu)
							{
								z80_block(47);
								unk_F694 = 0x2Cu;
								unk_F69A = 0u;
								bc_2 = ((uint32_t)b << 8) | c;
							}
							else
							{
								z80_block(17);
								if (a_2 == 0xF9u)
								{
									z80_block(506);
									z80_write8(PCM_FA28, 0u);
									unk_F687 = 0u;
									unk_F68F = 0u;
									unk_F690 = 0u;
									unk_F691 = 0u;
									unk_F692 = 0u;
									unk_F680 = 0u;
									unk_F681 = 0u;
									unk_F682 = 0u;
									unk_F699 = 0u;
									unk_F694 = 0u;
									unk_F693 = 0u;
									unk_F696 = 0u;
									unk_F697 = 0u;
									unk_F695 = 0u;
									unk_F680 = 0u;
									unk_F684 = 0u;
									unk_F69A = 0u;
									CHANNEL(FM_0)->unk_00 = 0u;
									CHANNEL(FM_0)->unk_01 = 0u;
									CHANNEL(FM_1)->unk_00 = 0u;
									CHANNEL(FM_1)->unk_01 = 0u;
									CHANNEL(FM_2)->unk_00 = 0u;
									CHANNEL(FM_2)->unk_01 = 0u;
									CHANNEL(FM_3)->unk_00 = 0u;
									CHANNEL(FM_3)->unk_01 = 0u;
									CHANNEL(FM_4)->unk_00 = 0u;
									CHANNEL(FM_4)->unk_01 = 0u;
									CHANNEL(FM_5)->unk_00 = 0u;
									CHANNEL(FM_5)->unk_01 = 0u;
									CHANNEL(FM_6)->unk_00 = 0u;
									CHANNEL(FM_6)->unk_01 = 0u;
									CHANNEL(FM_7)->unk_00 = 0u;
									CHANNEL(FM_7)->unk_01 = 0u;
									CHANNEL(PCM_0)->unk_00 = 0u;
									CHANNEL(PCM_0)->unk_01 = 0u;
									CHANNEL(PCM_1)->unk_00 = 0u;
									CHANNEL(PCM_1)->unk_01 = 0u;
									CHANNEL(PCM_2)->unk_00 = 0u;
									CHANNEL(PCM_2)->unk_01 = 0u;
									CHANNEL(PCM_3)->unk_00 = 0u;
									CHANNEL(PCM_3)->unk_01 = 0u;
									CHANNEL(PCM_SOUND_CHANNEL)->unk_00 = 0u;
									CHANNEL(PCM_SOUND_CHANNEL)->unk_01 = 0u;
									c = 0u;
									de = FM_F800;
									hl = 0xF801u;
									a_2 = 8u;
									bc_3 = 0u;
									sound_1186(bc_3, de, hl, a_2);
									z80_block(21);
									c++;
									bc_3 = c;
									sound_1186(bc_3, de, hl, a_2);
									z80_block(21);
									c++;
									bc_3 = c;
									sound_1186(bc_3, de, hl, a_2);
									z80_block(21);
									c++;
									bc_3 = c;
									sound_1186(bc_3, de, hl, a_2);
									z80_block(21);
									c++;
									bc_3 = c;
									sound_1186(bc_3, de, hl, a_2);
									z80_block(21);
									c++;
									bc_3 = c;
									sound_1186(bc_3, de, hl, a_2);
									z80_block(21);
									c++;
									bc_3 = c;
									sound_1186(bc_3, de, hl, a_2);
									z80_block(21);
									bc_3 = (uint8_t)(c + 1u);
									sound_1186(bc_3, de, hl, a_2);
									z80_block(37);
									a_2 = CHANNEL(FM_0)->unk_08;
									bc_2 = 0xDF00u;
									sound_1210(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_0)->unk_09;
									sound_1210(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_0)->unk_0A;
									sound_1210(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_0)->unk_0B;
									sound_1210(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_1)->unk_08;
									sound_1210(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_1)->unk_09;
									sound_1210(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_1)->unk_0A;
									sound_1210(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_1)->unk_0B;
									sound_1210(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_2)->unk_08;
									sound_1210(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_2)->unk_09;
									sound_1210(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_2)->unk_0A;
									sound_1210(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_2)->unk_0B;
									sound_1210(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_3)->unk_08;
									sound_1210(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_3)->unk_09;
									sound_1210(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_3)->unk_0A;
									sound_1210(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_3)->unk_0B;
									sound_1210(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_4)->unk_08;
									sound_1210(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_4)->unk_09;
									sound_1210(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_4)->unk_0A;
									sound_1210(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_4)->unk_0B;
									sound_1210(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_5)->unk_08;
									sound_1210(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_5)->unk_09;
									sound_1210(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_5)->unk_0A;
									sound_1210(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_5)->unk_0B;
									sound_1210(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_6)->unk_08;
									sound_1210(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_6)->unk_09;
									sound_1210(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_6)->unk_0A;
									sound_1210(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_6)->unk_0B;
									sound_1210(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_7)->unk_08;
									sound_1210(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_7)->unk_09;
									sound_1210(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_7)->unk_0A;
									sound_1210(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_7)->unk_0B;
									sound_1210(de, hl, &bc_2, &a_2);
									b = (uint8_t)(bc_2 >> 8);
									z80_block(31);
									a_2 = 0x38u;
									c = 0u;
									bc_3 = 0u;
									sound_1186(bc_3, de, hl, a_2);
									z80_block(21);
									a_2++;
									bc_3 = c;
									sound_1186(bc_3, de, hl, a_2);
									z80_block(21);
									a_2++;
									bc_3 = c;
									sound_1186(bc_3, de, hl, a_2);
									z80_block(21);
									a_2++;
									bc_3 = c;
									sound_1186(bc_3, de, hl, a_2);
									z80_block(21);
									a_2++;
									bc_3 = c;
									sound_1186(bc_3, de, hl, a_2);
									z80_block(21);
									a_2++;
									bc_3 = c;
									sound_1186(bc_3, de, hl, a_2);
									z80_block(21);
									a_2++;
									bc_3 = c;
									sound_1186(bc_3, de, hl, a_2);
									z80_block(21);
									a_2++;
									bc_3 = c;
									sound_1186(bc_3, de, hl, a_2);
									z80_block(10);
									bc_2 = ((uint32_t)b << 8) | c;
								}
								else
								{
									z80_block(12);
									if (a_2 >= 0x99u)
									{
										z80_cycles(6);
										bc_2 = ((uint32_t)b << 8) | c;
									}
									else
									{
										z80_block(299);
										a_2 &= 0x7Fu;
										hl = 0x5735u + (uint8_t)(((uint32_t)a_2 << 1) | (a_2 >> 7));
										de = SOUND_ROM16(hl);
										unk_F68F = 0u;
										unk_F690 = 0u;
										unk_F691 = 0u;
										unk_F692 = 0u;
										unk_F680 = 0u;
										unk_F699 = 0u;
										unk_F694 = 0u;
										unk_F693 = 0u;
										unk_F696 = 0u;
										unk_F697 = 0u;
										unk_F695 = 0u;
										unk_F680 = 0u;
										unk_F684 = 0u;
										unk_F69A = 0u;
										unk_F681 = 0x16u;
										unk_F682 = 0x16u;
										a_2 = z80_read8(de);
										if (a_2 != 0u)
										{
											z80_block(17);
											if (a_2 != 1u)
											{
												z80_block(17);
												if (a_2 != 2u)
												{
													z80_block(17);
													if (a_2 != 3u)
													{
														z80_block(10);
														bc_2 = ((uint32_t)b << 8) | c;
													}
													else
													{
														z80_block(34);
														hl = 0xF001u;
														bc_2 = c;
														sound_0D36(hl, &bc_2, &de);
														c = (uint8_t)bc_2;
														z80_block(34);
														hl = 0xF081u;
														bc_2 = 0x100u | c;
														sound_0D36(hl, &bc_2, &de);
														c = (uint8_t)bc_2;
														z80_block(34);
														hl = 0xF101u;
														bc_2 = 0x200u | c;
														sound_0D36(hl, &bc_2, &de);
														c = (uint8_t)bc_2;
														z80_block(34);
														hl = 0xF181u;
														bc_2 = 0x300u | c;
														sound_0D36(hl, &bc_2, &de);
														c = (uint8_t)bc_2;
														z80_block(34);
														hl = 0xF201u;
														bc_2 = 0x400u | c;
														sound_0D36(hl, &bc_2, &de);
														c = (uint8_t)bc_2;
														z80_block(34);
														hl = 0xF281u;
														bc_2 = 0x500u | c;
														sound_0D36(hl, &bc_2, &de);
														c = (uint8_t)bc_2;
														z80_block(34);
														hl = unk_F301_ADDRESS;
														bc_2 = 0x600u | c;
														sound_0D36(hl, &bc_2, &de);
														c = (uint8_t)bc_2;
														z80_block(34);
														hl = unk_F381_ADDRESS;
														bc_2 = 0x700u | c;
														sound_0D36(hl, &bc_2, &de);
														c = (uint8_t)bc_2;
														z80_block(34);
														channel = 0xF401u;
														de = sound_0DBA((uint8_t)bc_2, de, channel, ix);
														z80_block(34);
														channel = 0xF481u;
														de = sound_0DBA((uint8_t)bc_2, de, channel, ix);
														z80_block(34);
														channel = 0xF501u;
														de = sound_0DBA((uint8_t)bc_2, de, channel, ix);
														z80_block(27);
														channel = unk_F581_ADDRESS;
														bc_2 = 0x300u | c;
														de = sound_0DBA((uint8_t)bc_2, de, channel, ix);
													}
												}
												else
												{
													z80_block(34);
													hl = 0xF001u;
													bc_2 = c;
													sound_0D36(hl, &bc_2, &de);
													c = (uint8_t)bc_2;
													z80_block(34);
													hl = 0xF081u;
													bc_2 = 0x100u | c;
													sound_0D36(hl, &bc_2, &de);
													c = (uint8_t)bc_2;
													z80_block(34);
													hl = 0xF101u;
													bc_2 = 0x200u | c;
													sound_0D36(hl, &bc_2, &de);
													c = (uint8_t)bc_2;
													z80_block(34);
													hl = 0xF181u;
													bc_2 = 0x300u | c;
													sound_0D36(hl, &bc_2, &de);
													c = (uint8_t)bc_2;
													z80_block(34);
													hl = 0xF201u;
													bc_2 = 0x400u | c;
													sound_0D36(hl, &bc_2, &de);
													c = (uint8_t)bc_2;
													z80_block(34);
													hl = 0xF281u;
													bc_2 = 0x500u | c;
													sound_0D36(hl, &bc_2, &de);
													c = (uint8_t)bc_2;
													z80_block(34);
													hl = unk_F301_ADDRESS;
													bc_2 = 0x600u | c;
													sound_0D36(hl, &bc_2, &de);
													c = (uint8_t)bc_2;
													z80_block(34);
													hl = unk_F381_ADDRESS;
													bc_2 = 0x700u | c;
													sound_0D36(hl, &bc_2, &de);
													c = (uint8_t)bc_2;
													z80_block(34);
													channel = 0xF401u;
													de = sound_0DBA((uint8_t)bc_2, de, channel, ix);
													z80_block(34);
													channel = 0xF481u;
													de = sound_0DBA((uint8_t)bc_2, de, channel, ix);
													z80_block(27);
													channel = 0xF501u;
													bc_2 = 0x200u | c;
													de = sound_0DBA((uint8_t)bc_2, de, channel, ix);
												}
											}
											else
											{
												z80_block(34);
												hl = 0xF001u;
												bc_2 = c;
												sound_0D36(hl, &bc_2, &de);
												c = (uint8_t)bc_2;
												z80_block(34);
												hl = 0xF081u;
												bc_2 = 0x100u | c;
												sound_0D36(hl, &bc_2, &de);
												c = (uint8_t)bc_2;
												z80_block(34);
												hl = 0xF101u;
												bc_2 = 0x200u | c;
												sound_0D36(hl, &bc_2, &de);
												c = (uint8_t)bc_2;
												z80_block(34);
												hl = 0xF181u;
												bc_2 = 0x300u | c;
												sound_0D36(hl, &bc_2, &de);
												c = (uint8_t)bc_2;
												z80_block(34);
												hl = 0xF201u;
												bc_2 = 0x400u | c;
												sound_0D36(hl, &bc_2, &de);
												c = (uint8_t)bc_2;
												z80_block(34);
												hl = 0xF281u;
												bc_2 = 0x500u | c;
												sound_0D36(hl, &bc_2, &de);
												c = (uint8_t)bc_2;
												z80_block(34);
												hl = unk_F301_ADDRESS;
												bc_2 = 0x600u | c;
												sound_0D36(hl, &bc_2, &de);
												c = (uint8_t)bc_2;
												z80_block(34);
												channel = 0xF401u;
												de = sound_0DBA((uint8_t)bc_2, de, channel, ix);
												z80_block(34);
												channel = 0xF481u;
												de = sound_0DBA((uint8_t)bc_2, de, channel, ix);
												z80_block(27);
												channel = 0xF501u;
												bc_2 = 0x200u | c;
												de = sound_0DBA((uint8_t)bc_2, de, channel, ix);
											}
										}
										else
										{
											z80_block(34);
											hl = 0xF001u;
											bc_2 = c;
											sound_0D36(hl, &bc_2, &de);
											c = (uint8_t)bc_2;
											z80_block(34);
											hl = 0xF081u;
											bc_2 = 0x100u | c;
											sound_0D36(hl, &bc_2, &de);
											c = (uint8_t)bc_2;
											z80_block(34);
											hl = 0xF101u;
											bc_2 = 0x200u | c;
											sound_0D36(hl, &bc_2, &de);
											c = (uint8_t)bc_2;
											z80_block(34);
											hl = 0xF181u;
											bc_2 = 0x300u | c;
											sound_0D36(hl, &bc_2, &de);
											c = (uint8_t)bc_2;
											z80_block(34);
											hl = 0xF201u;
											bc_2 = 0x400u | c;
											sound_0D36(hl, &bc_2, &de);
											c = (uint8_t)bc_2;
											z80_block(34);
											hl = 0xF281u;
											bc_2 = 0x500u | c;
											sound_0D36(hl, &bc_2, &de);
											c = (uint8_t)bc_2;
											z80_block(48);
											channel_2 = PCM_0;
											channel = 0xF401u;
											de = sound_0DBA((uint8_t)bc_2, de, channel, channel_2);
											z80_block(41);
											ix = PCM_1;
											channel = 0xF481u;
											bc_2 = 0x100u | c;
											de = sound_0DBA((uint8_t)bc_2, de, channel, ix);
										}
									}
								}
							}
						}
					}
				}
				else
				{
					z80_block(23);
					unk_F68E = a_2;
					bc_2 = ((uint32_t)b << 8) | c;
				}
			}
			else
			{
				z80_block(27);
				unk_F68E = 0u;
				bc_2 = ((uint32_t)b << 8) | c;
			}
		}
	}
	*p_bc = bc_2;
	*p_de = de;
	*p_ix = ix;
}

void sound_0D36(uint16_t hl, uint16_t *p_bc, uint16_t *p_de)
{
	uint16_t bc = (uint16_t)*p_bc;
	uint16_t de = (uint16_t)*p_de;
	uint8_t a = 0;
	uint16_t bc_2 = 0, de_2 = 0, hl_2 = 0;
	uint16_t saved_bc = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0;

	z80_block(39);
	a = 0x38u + (bc >> 8);
	t1 = bc;
	bc_2 = bc_alt;
	bc_alt = t1;
	t2 = de;
	de_2 = de_alt;
	de_alt = t2;
	t3 = hl;
	hl_2 = hl_alt;
	hl_alt = t3;
	bc_2 &= ~0xFFu;
	sound_1186((uint8_t)bc_2, de_2, hl_2, a);
	z80_block(40);
	t4 = bc_2;
	bc_2 = bc_alt;
	t5 = de_2;
	t6 = hl_2;
	t7 = bc_2;
	bc_alt = t7;
	t8 = de_alt;
	de_2 = t5;
	de_alt = t8;
	t9 = hl_alt;
	hl_2 = t6;
	hl_alt = t9;
	bc_2 = t4 | (bc_2 >> 8);
	a = 8u;
	sound_1186((uint8_t)bc_2, de_2, hl_2, a);
	z80_block(185);
	t10 = bc_2;
	bc_2 = bc_alt;
	bc_alt = t10;
	t11 = de_2;
	de_2 = de_alt;
	de_alt = t11;
	t12 = hl_2;
	hl_2 = hl_alt;
	hl_alt = t12;
	z80_write8(hl_2, (uint8_t)bc_2);
	hl_2++;
	z80_write8(hl_2, 0u);
	hl_2++;
	z80_write8(hl_2, 0u);
	hl_2++;
	z80_write8(hl_2, 1u);
	hl_2++;
	z80_write8(hl_2, 0u);
	saved_bc = bc_2;
	t13 = de_2;
	de_2 = hl_2;
	hl_2 = t13 + 1u;
	bc_2 = z80_read8(hl_2);
	hl_2++;
	bc_2 = (bc_2 | ((uint32_t)z80_read8(hl_2) << 8)) - 1u;
	t14 = de_2;
	de_2 = hl_2;
	hl_2 = t14 + 1u;
	z80_write8(hl_2, (uint8_t)bc_2);
	hl_2++;
	z80_write8(hl_2, bc_2 >> 8);
	bc_2 = saved_bc;
	a = 0xE0u + (bc_2 >> 8);
	sound_11F9(&bc_2, &de_2, &hl_2, &a);
	z80_block(24);
	a += 0x10u;
	sound_11F9(&bc_2, &de_2, &hl_2, &a);
	z80_block(24);
	a -= 8u;
	sound_11F9(&bc_2, &de_2, &hl_2, &a);
	z80_block(24);
	a += 0x10u;
	sound_11F9(&bc_2, &de_2, &hl_2, &a);
	z80_block(410);
	hl_2 = IN_PAGE(hl_2, (uint8_t)(0xCu + hl_2));
	z80_write8(hl_2, 0u);
	hl_2++;
	z80_write8(hl_2, 0u);
	hl_2++;
	z80_write8(hl_2, 0u);
	hl_2++;
	z80_write8(hl_2, 0u);
	hl_2 += 3u;
	z80_write8(hl_2, 0u);
	hl_2++;
	z80_write8(hl_2, 0u);
	hl_2 = IN_PAGE(hl_2, (uint8_t)(hl_2 + 1u));
	z80_write8(hl_2, 0u);
	hl_2 = IN_PAGE(hl_2, (uint8_t)(hl_2 + 1u));
	z80_write8(hl_2, 0u);
	hl_2++;
	z80_write8(hl_2, 0u);
	hl_2++;
	z80_write8(hl_2, 0u);
	hl_2 += 3u;
	z80_write8(hl_2, 0u);
	hl_2++;
	z80_write8(hl_2, 0u);
	hl_2++;
	z80_write8(hl_2, 0u);
	hl_2 = IN_PAGE(hl_2, (uint8_t)(6u + hl_2));
	z80_write8(hl_2, 1u);
	for (uint32_t repeat = 0; repeat < 12u; repeat++)
	{
		hl_2++;
		z80_write8(hl_2, 0u);
	}
	z80_write8((uint16_t)(hl_2 + 1u), 0u);
	*p_bc = bc_2;
	*p_de = de_2;
}

uint16_t sound_0DBA(uint8_t bc, uint16_t de, uint16_t channel, uint16_t channel_2)
{
	uint8_t c = 0;
	uint16_t de_2 = 0, hl = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0;

	z80_block(601);
	CHANNEL(channel - 0x1u)->unk_01 = bc;
	channel++;
	CHANNEL(channel - 0x2u)->unk_02 = 0u;
	channel++;
	CHANNEL(channel - 0x3u)->unk_03 = 0u;
	channel++;
	CHANNEL(channel - 0x4u)->unk_04 = 1u;
	channel++;
	CHANNEL(channel - 0x5u)->unk_05 = 0u;
	t1 = de;
	de_2 = channel;
	hl = t1 + 1u;
	c = z80_read8(hl);
	hl++;
	t2 = (((uint32_t)z80_read8(hl) << 8) | c) - 1u;
	t3 = de_2;
	de_2 = hl;
	channel = t3 + 1u;
	CHANNEL(channel - 0x6u)->unk_06 = t2;
	channel++;
	CHANNEL(channel - 0x7u)->unk_07 = t2 >> 8;
	channel = IN_PAGE(channel, (uint8_t)(0x12u + channel));
	z80_write8(channel, 0u);
	channel++;
	z80_write8(channel, 0u);
	channel++;
	z80_write8(channel, 0u);
	channel++;
	z80_write8(channel, 0u);
	channel += 3u;
	z80_write8(channel, 0u);
	channel = IN_PAGE(channel, (uint8_t)(channel + 1u));
	z80_write8(channel, 0u);
	channel = IN_PAGE(channel, (uint8_t)(channel + 1u));
	z80_write8(channel, channel >> 8);
	channel++;
	z80_write8(channel, 0u);
	channel++;
	z80_write8(channel, 0u);
	channel++;
	z80_write8(channel, 0u);
	channel += 4u;
	z80_write8(channel, 0u);
	channel++;
	z80_write8(channel, 0u);
	channel++;
	z80_write8(channel, 0u);
	channel++;
	z80_write8(channel, 0u);
	channel++;
	z80_write8(channel, 0u);
	channel = IN_PAGE(channel, (uint8_t)(0xDu + channel));
	for (uint32_t repeat = 0; repeat < 10u; repeat++)
	{
		z80_write8(channel, 0u);
		channel++;
	}
	z80_write8(channel, 1u);
	channel++;
	z80_write8(channel, 0u);
	z80_write8((uint16_t)(channel + 1u), 0u);
	CHANNEL(channel_2)->unk_69 = 0u;
	return de_2;
}

void sound_103E(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_ix)
{
	uint16_t bc = (uint16_t)*p_bc;
	uint16_t de = (uint16_t)*p_de;
	uint16_t ix = (uint16_t)*p_ix;
	uint32_t carry = 0;
	uint8_t a = 0;
	uint16_t bc_2 = 0, de_2 = 0, hl = 0;
	uint16_t saved_bc = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0;

	z80_block(58);
	carry = (uint8_t)channel >> 7;
	a = ((((uint32_t)(channel >> 8) << 1) | carry) & 7u) + 0x38u;
	t1 = bc;
	bc_2 = bc_alt;
	bc_alt = t1;
	t2 = de;
	de_2 = de_alt;
	de_alt = t2;
	t3 = channel;
	hl = hl_alt;
	hl_alt = t3;
	bc_2 &= ~0xFFu;
	sound_1186((uint8_t)bc_2, de_2, hl, a);
	z80_block(686);
	t4 = bc_2;
	bc_2 = bc_alt;
	bc_alt = t4;
	t5 = de_2;
	de_2 = de_alt;
	de_alt = t5;
	t6 = hl;
	hl = hl_alt;
	hl_alt = t6;
	z80_write8(hl, (uint8_t)bc_2);
	hl++;
	a = unk_F685;
	z80_write8(hl, a);
	a_alt = a;
	hl++;
	z80_write8(hl, 1u);
	hl++;
	z80_write8(hl, bc_2 >> 8);
	hl += 2u;
	z80_write8(hl, 1u);
	saved_bc = bc_2;
	t7 = de_2;
	de_2 = hl;
	hl = t7 + 1u;
	bc_2 = z80_read8(hl);
	hl++;
	bc_2 = (bc_2 | ((uint32_t)z80_read8(hl) << 8)) - 1u;
	t8 = de_2;
	de_2 = hl;
	hl = t8 + 1u;
	z80_write8(hl, (uint8_t)bc_2);
	hl++;
	z80_write8(hl, bc_2 >> 8);
	bc_2 = saved_bc;
	hl = IN_PAGE(hl, (uint8_t)(0xFu + hl));
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl += 3u;
	for (uint32_t repeat = 0; repeat < 9u; repeat++)
	{
		z80_write8(hl, 0u);
		hl++;
	}
	z80_write8(hl, 0u);
	hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
	z80_write8(hl, 0u);
	hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
	z80_write8(hl, 0u);
	hl += 3u;
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl = IN_PAGE(hl, (uint8_t)(6u + hl));
	z80_write8(hl, 1u);
	for (uint32_t repeat = 0; repeat < 10u; repeat++)
	{
		hl++;
		z80_write8(hl, 0u);
	}
	z80_write8((uint16_t)(hl + 1u), 0u);
	if (unk_F685 != 0x3Cu)
		z80_cycles(6);
	else
	{
		z80_block(54);
		a = 0x64u;
		unk_F685 = 0x64u;
		t9 = bc_2;
		bc_2 = bc_alt;
		bc_alt = t9;
		de_2 = de_alt;
		de_alt = FM_F800;
		hl_alt = 0xF801u;
		sound_command(a, &bc_2, &de_2, &ix);
	}
	*p_bc = bc_2;
	*p_de = de_2;
	*p_ix = ix;
}

void sound_10CF(uint16_t bc, uint16_t channel, uint16_t *p_de, uint16_t *p_channel_2)
{
	uint16_t de = (uint16_t)*p_de;
	uint8_t a = 0;
	uint16_t channel_3 = 0;
	uint16_t saved_channel = 0;
	uint8_t t1 = 0;

	z80_block(65);
	saved_channel = channel;
	channel_3 = saved_channel;
	CHANNEL(channel)->unk_00 = (uint8_t)bc;
	channel++;
	a = unk_F685;
	if (a != 0x10u)
	{
		z80_cycles(5);
		z80_block(14);
		if (a != 0x1Fu)
			z80_cycles(5);
		else
		{
			z80_block(12);
			if (a == CHANNEL(channel - 0x1u)->unk_01)
			{
				z80_cycles(6);
				*p_channel_2 = channel_3;
				return;
			}
		}
	}
	else
	{
		z80_block(12);
		if (a == CHANNEL(channel - 0x1u)->unk_01)
		{
			z80_cycles(6);
			*p_channel_2 = channel_3;
			return;
		}
		z80_block(12);
	}
	z80_block(14);
	if (a != 0x14u)
		z80_cycles(5);
	else
	{
		z80_block(26);
		a_alt = a;
		a = unk_F68D;
		if (a != 0u)
		{
			z80_cycles(6);
			*p_channel_2 = channel_3;
			return;
		}
		z80_block(21);
		a++;
		unk_F68D = a;
		t1 = a;
		a = a_alt;
		a_alt = t1;
	}
	z80_block(14);
	if (a != 6u)
		z80_cycles(5);
	else
	{
		z80_block(12);
		if (a == CHANNEL(channel - 0x1u)->unk_01)
		{
			z80_cycles(6);
			*p_channel_2 = channel_3;
			return;
		}
	}
	z80_block(14);
	if (a != 0x3Fu)
		z80_cycles(5);
	else
	{
		z80_block(12);
		if (a == CHANNEL(channel - 0x1u)->unk_01)
		{
			z80_cycles(6);
			*p_channel_2 = channel_3;
			return;
		}
	}
	z80_block(14);
	if (a != 0x52u)
		z80_cycles(5);
	else
	{
		z80_block(12);
		if (a == CHANNEL(channel - 0x1u)->unk_01)
		{
			z80_cycles(6);
			*p_channel_2 = channel_3;
			return;
		}
	}
	z80_block(129);
	CHANNEL(channel - 0x1u)->unk_01 = a;
	channel++;
	CHANNEL(channel - 0x2u)->unk_02 = 1u;
	channel++;
	CHANNEL(channel - 0x3u)->unk_03 = bc >> 8;
	channel += 3u;
	de++;
	CHANNEL(channel - 0x6u)->unk_06 = z80_read8(de);
	de++;
	CHANNEL(channel - 0x6u)->unk_07 = z80_read8(de);
	CHANNEL(channel_3)->unk_69 = 0u;
	*p_de = de;
	*p_channel_2 = channel_3;
}

void unreached_113b(uint8_t bc, uint16_t de, uint16_t hl, uint8_t a)
{
	z80_block(7);
	a += 0xFu;
	sound_113D(bc, de, hl, a);
}

void sound_113D(uint8_t bc, uint16_t de, uint16_t hl, uint8_t a)
{
	z80_block(22);
	if (z80_read8(hl) >> 7 != 0u)
	{
		sound_1186(bc, de, hl, a);
		return;
	}
	z80_block(24);
	z80_write8(de, a);
	sound_1168();
	z80_block(17);
	sound_1168();
	z80_block(17);
	sound_1168();
	z80_block(17);
	sound_1168();
	z80_block(17);
	sound_1168();
	do
	{
		z80_block(22);
	} while (z80_read8(hl) >> 7 != 0u);
	z80_block(24);
	z80_write8(hl, bc);
	sound_1168();
	z80_block(17);
	sound_1168();
	z80_block(17);
	sound_1168();
	z80_block(17);
	sound_1168();
	z80_block(17);
	sound_1168();
	z80_block(10);
}

void sound_1168(void)
{
	z80_block(50);
}

void sound_1173(uint16_t bc, uint16_t hl, uint16_t *p_de, uint8_t *p_a)
{
	uint16_t de = (uint16_t)*p_de;
	uint8_t a = (uint8_t)*p_a;
	uint8_t a_2 = 0;
	uint8_t t1 = 0;

	z80_block(6);
	de++;
	do
	{
		z80_block(22);
	} while (z80_read8(hl) >> 7 != 0u);
	z80_block(25);
	z80_write8(bc, a);
	a_alt = a;
	a_2 = z80_read8(de) | 0xFu;
	do
	{
		z80_block(22);
	} while (z80_read8(hl) >> 7 != 0u);
	z80_block(21);
	z80_write8(hl, a_2);
	t1 = a_2;
	a_2 = a_alt;
	a_alt = t1;
	*p_de = de;
	*p_a = a_2;
}

void sound_1186(uint8_t bc, uint16_t de, uint16_t hl, uint8_t a)
{
	do
	{
		z80_block(22);
	} while (z80_read8(hl) >> 7 != 0u);
	z80_block(7);
	z80_write8(de, a);
	do
	{
		z80_block(22);
	} while (z80_read8(hl) >> 7 != 0u);
	z80_block(17);
	z80_write8(hl, bc);
}

uint16_t sound_1193(uint16_t bc, uint16_t hl, uint8_t a)
{
	z80_block(6);
	hl++;
	do
	{
		z80_block(22);
	} while (z80_read8(hl) >> 7 != 0u);
	z80_block(19);
	hl--;
	z80_write8(hl, bc >> 8);
	hl++;
	do
	{
		z80_block(22);
	} while (z80_read8(hl) >> 7 != 0u);
	z80_block(23);
	z80_write8(hl, a);
	hl--;
	return hl;
}

void sound_11A4(uint16_t de, uint16_t hl, uint16_t *p_bc, uint8_t *p_a)
{
	uint8_t bc = (uint8_t)*p_bc;
	uint8_t a = (uint8_t)*p_a;
	uint8_t a_2 = 0, c = 0;
	uint16_t bc_2 = 0;
	uint8_t t1 = 0;

	z80_block(23);
	a_alt = a;
	a_2 = bc | 0xFu;
	c = a_2;
	t1 = a_2;
	a_2 = a_alt;
	a_alt = t1;
	do
	{
		z80_block(22);
	} while (z80_read8(hl) >> 7 != 0u);
	z80_block(7);
	z80_write8(de, a_2);
	do
	{
		z80_block(22);
	} while (z80_read8(hl) >> 7 != 0u);
	z80_block(17);
	z80_write8(hl, c);
	bc_2 = c;
	*p_bc = (*p_bc & 0xFF00u) | bc_2;
	*p_a = a_2;
}

void sound_11B7(uint16_t de, uint16_t hl, uint16_t *p_bc, uint8_t *p_a)
{
	uint16_t bc = (uint16_t)*p_bc;
	uint8_t a = (uint8_t)*p_a;

	z80_block(6);
	bc++;
	a = sound_11B8(bc, de, hl, a);
	*p_bc = bc;
	*p_a = a;
}

uint8_t sound_11B8(uint16_t bc, uint16_t de, uint16_t hl, uint8_t a)
{
	uint8_t a_2 = 0;
	uint8_t t1 = 0;

	do
	{
		z80_block(22);
	} while (z80_read8(hl) >> 7 != 0u);
	z80_block(18);
	z80_write8(de, a);
	a_alt = a;
	a_2 = z80_read8(bc);
	do
	{
		z80_block(22);
	} while (z80_read8(hl) >> 7 != 0u);
	z80_block(21);
	z80_write8(hl, a_2);
	t1 = a_2;
	a_2 = a_alt;
	a_alt = t1;
	return a_2;
}

void unreached_11c8(uint16_t bc, uint16_t de, uint16_t hl, uint8_t a)
{
	z80_block(6);
	bc++;
	sound_11C9(bc, de, hl, a);
}

uint8_t sound_11C9(uint16_t bc, uint16_t de, uint16_t hl, uint8_t a)
{
	uint8_t a_2 = 0, c = 0;
	uint8_t t1 = 0;

	do
	{
		c = (uint8_t)bc;
		z80_block(22);
	} while (z80_read8(hl) >> 7 != 0u);
	z80_block(57);
	z80_write8(de, a);
	a_alt = a;
	c = z80_read8(IN_PAGE(bc, c));
	if (unk_F68E != 0u)
		z80_cycles(5);
	else
	{
		z80_block(15);
		c |= 0xC0u;
	}
	z80_block(14);
	a_2 = c;
	do
	{
		z80_block(22);
	} while (z80_read8(hl) >> 7 != 0u);
	z80_block(21);
	z80_write8(hl, a_2);
	t1 = a_2;
	a_2 = a_alt;
	a_alt = t1;
	return a_2;
}

void sound_11E7(uint16_t de, uint16_t hl, uint16_t *p_bc, uint8_t *p_a)
{
	uint16_t bc = (uint16_t)*p_bc;
	uint8_t a = (uint8_t)*p_a;
	uint8_t a_2 = 0;

	z80_block(6);
	bc++;
	do
	{
		z80_block(22);
	} while (z80_read8(hl) >> 7 != 0u);
	z80_block(24);
	z80_write8(de, a);
	a_alt = a;
	a_2 = z80_read8(bc);
	bc++;
	do
	{
		z80_block(22);
	} while (z80_read8(hl) >> 7 != 0u);
	z80_block(24);
	z80_write8(hl, a_2);
	a_2 = z80_read8(bc);
	*p_bc = bc;
	*p_a = a_2;
}

void sound_11F9(uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a)
{
	uint16_t bc = (uint16_t)*p_bc;
	uint16_t de = (uint16_t)*p_de;
	uint16_t hl = (uint16_t)*p_hl;
	uint8_t a = (uint8_t)*p_a;
	uint8_t a_2 = 0;
	uint16_t bc_2 = 0, de_2 = 0, hl_2 = 0;
	uint8_t t10 = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t11 = 0, t12 = 0, t13 = 0;

	z80_block(10);
	t1 = bc;
	bc_2 = bc_alt;
	bc_alt = t1;
	t2 = de;
	de_2 = de_alt;
	de_alt = t2;
	t3 = hl + 1u;
	hl_2 = hl_alt;
	hl_alt = t3;
	do
	{
		z80_block(22);
	} while (z80_read8(hl_2) >> 7 != 0u);
	z80_block(33);
	z80_write8(de_2, a);
	a_alt = a;
	t4 = bc_2;
	t5 = de_2;
	t6 = hl_2;
	hl_2 = hl_alt;
	a_2 = z80_read8(hl_2) | 0xFu;
	t7 = bc_alt;
	bc_2 = t4;
	bc_alt = t7;
	t8 = de_alt;
	de_2 = t5;
	de_alt = t8;
	t9 = hl_2;
	hl_2 = t6;
	hl_alt = t9;
	do
	{
		z80_block(22);
	} while (z80_read8(hl_2) >> 7 != 0u);
	z80_block(25);
	z80_write8(hl_2, a_2);
	t10 = a_2;
	a_2 = a_alt;
	a_alt = t10;
	t11 = bc_2;
	bc_2 = bc_alt;
	bc_alt = t11;
	t12 = de_2;
	de_2 = de_alt;
	de_alt = t12;
	t13 = hl_2;
	hl_2 = hl_alt;
	hl_alt = t13;
	*p_bc = bc_2;
	*p_de = de_2;
	*p_hl = hl_2;
	*p_a = a_2;
}

void sound_1210(uint16_t de, uint16_t hl, uint16_t *p_bc, uint8_t *p_a)
{
	uint16_t bc = (uint16_t)*p_bc;
	uint8_t a = (uint8_t)*p_a;
	uint8_t a_2 = 0, b = 0;
	uint16_t bc_2 = 0;
	uint8_t t1 = 0;

	z80_block(12);
	b = (bc >> 8) + 1u;
	a_alt = a;
	a_2 = b;
	do
	{
		z80_block(22);
	} while (z80_read8(hl) >> 7 != 0u);
	z80_block(18);
	z80_write8(de, a_2);
	t1 = a_2;
	a_2 = a_alt;
	a_alt = t1;
	a_2 |= 0xFu;
	do
	{
		z80_block(22);
	} while (z80_read8(hl) >> 7 != 0u);
	z80_block(17);
	z80_write8(hl, a_2);
	bc_2 = (uint32_t)b << 8;
	*p_bc = (*p_bc & 0xFFu) | bc_2;
	*p_a = a_2;
}

uint8_t sound_1223(uint16_t bc, uint16_t hl, uint8_t a)
{
	uint8_t a_2 = 0;
	uint8_t t1 = 0;

	do
	{
		z80_block(22);
	} while (z80_read8(hl) >> 7 != 0u);
	z80_block(11);
	z80_write8(bc, a);
	t1 = a;
	a_2 = a_alt;
	a_alt = t1;
	do
	{
		z80_block(22);
	} while (z80_read8(hl) >> 7 != 0u);
	z80_block(17);
	z80_write8(hl, a_2);
	return a_2;
}

void sound_1231(uint8_t bc, uint16_t hl, uint16_t *p_de, uint8_t *p_a)
{
	uint16_t de = (uint16_t)*p_de;
	uint8_t a = (uint8_t)*p_a;
	uint8_t a_2 = 0;

	z80_block(6);
	de++;
	do
	{
		z80_block(22);
	} while (z80_read8(hl) >> 7 != 0u);
	z80_block(46);
	z80_write8(FM_F800, a);
	a_alt = a;
	a_2 = z80_read8(de) + bc;
	if (a_2 >> 7)
	{
		z80_block(7);
		a_2 = 0x7Fu;
	}
	do
	{
		z80_block(22);
	} while (z80_read8(hl) >> 7 != 0u);
	z80_block(17);
	z80_write8(hl, a_2);
	*p_de = de;
	*p_a = a_2;
}

void sound_124B(uint16_t hl, uint16_t *p_bc, uint16_t *p_de, uint8_t *p_a)
{
	uint16_t bc = (uint16_t)*p_bc;
	uint16_t de = (uint16_t)*p_de;
	uint8_t a = (uint8_t)*p_a;
	uint32_t carry = 0;
	uint8_t a_2 = 0, b = 0;
	uint16_t bc_2 = 0;

	b = (uint8_t)(bc >> 8);
	z80_block(6);
	de++;
	do
	{
		z80_block(22);
	} while (z80_read8(hl) >> 7 != 0u);
	z80_block(42);
	z80_write8(FM_F800, a);
	a_alt = a;
	a_2 = z80_read8(de);
	carry = b & 1u;
	b = b >> 1;
	if (carry)
	{
		z80_block(22);
		a_2 += bc;
		if (a_2 >> 7)
		{
			z80_block(7);
			a_2 = 0x7Fu;
		}
	}
	do
	{
		z80_block(22);
	} while (z80_read8(hl) >> 7 != 0u);
	z80_block(17);
	z80_write8(hl, a_2);
	bc_2 = (uint32_t)b << 8;
	*p_bc = (*p_bc & 0xFFu) | bc_2;
	*p_de = de;
	*p_a = a_2;
}

uint16_t sound_126A(uint16_t bc, uint16_t hl, uint8_t a)
{
	uint32_t carry = 0;
	uint8_t b = 0;
	uint16_t bc_2 = 0;

	do
	{
		b = (uint8_t)(bc >> 8);
		z80_block(22);
	} while (z80_read8(hl) >> 7 != 0u);
	z80_block(26);
	z80_write8(FM_F800, a);
	carry = b & 1u;
	b = b >> 1;
	if (carry == 0u)
	{
		z80_cycles(6);
		bc_2 = (bc & 0xFFu) | ((uint32_t)b << 8);
		return bc_2;
	}
	do
	{
		z80_block(22);
	} while (z80_read8(hl) >> 7 != 0u);
	z80_block(20);
	z80_write8(hl, 0x7Fu);
	bc_2 = (bc & 0xFFu) | ((uint32_t)b << 8);
	return bc_2;
}

uint16_t sound_127D(uint16_t de, uint16_t channel, uint16_t channel_2, uint8_t a)
{
	bool L_001CA4 = false, L_001CCB = false, L_0020A9 = false, L_002296 = false;
	uint32_t zero = 0, carry = 0, zero_alt = 0, carry_alt = 0;
	uint8_t a_2 = 0, b = 0, bc_2 = 0, c = 0, count = 0, de_3 = 0;
	uint16_t bc = 0, de_2 = 0, hl = 0;
	uint8_t saved_a = 0;
	uint16_t stack = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t23 = 0, t24 = 0, t34 = 0, t35 = 0, t36 = 0, t37 = 0, t38 = 0, t39 = 0, t42 = 0, t43 = 0, t44 = 0, t48 = 0, t51 = 0, t56 = 0, t67 = 0, t68 = 0;
	uint16_t t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t21 = 0, t22 = 0, t25 = 0, t26 = 0, t27 = 0, t28 = 0, t29 = 0, t30 = 0, t31 = 0, t32 = 0, t33 = 0, t40 = 0, t41 = 0, t45 = 0, t46 = 0, t47 = 0, t49 = 0, t50 = 0, t52 = 0, t53 = 0, t54 = 0, t55 = 0, t57 = 0, t58 = 0, t59 = 0, t60 = 0, t61 = 0, t62 = 0, t63 = 0, t64 = 0, t65 = 0, t66 = 0;

	z80_block(29);
	unk_F683 = a;
	if (CHANNEL(channel - 0x1u)->unk_01 == 0u)
	{
		z80_cycles(6);
		return de;
	}
	z80_block(28);
	channel++;
	for (;;)
	{
		if (L_002296 || (CHANNEL(channel - 0x2u)->unk_02 & 1u) != 0u)
		{
			if (!L_002296)
			{
				z80_block(60);
				c = CHANNEL(channel - 0x2u)->unk_02;
				channel++;
				b = CHANNEL(channel - 0x3u)->unk_03;
				channel++;
				a_2 = CHANNEL(channel - 0x4u)->unk_04;
				channel++;
				t1 = CHANNEL(channel - 0x5u)->unk_05;
				CHANNEL(channel - 0x5u)->unk_05 = t1 - 1u;
				if (t1 != 1u)
				{
					z80_block(13);
					if (c >> 7 != 0u)
					{
						z80_cycles(6);
						return de;
					}
					z80_block(18);
					if ((c >> 5) & 1u)
					{
						z80_block(33);
						t2 = CHANNEL(channel_2)->unk_00;
						a_2 = t2 - b;
						if (b <= t2)
						{
							z80_block(19);
							CHANNEL(channel_2)->unk_00 = a_2;
						}
					}
					z80_block(33);
					a_2 = CHANNEL(channel_2)->unk_4F;
					if (a_2 != 0u)
					{
						z80_block(33);
						t3 = CHANNEL(channel_2)->unk_15;
						CHANNEL(channel_2)->unk_15 = t3 - 1u;
						if (t3 == 1u)
						{
							z80_block(56);
							CHANNEL(channel_2)->unk_15++;
							t4 = CHANNEL(channel_2)->unk_10;
							CHANNEL(channel_2)->unk_10 = t4 - 1u;
							if (t4 == 1u)
							{
								z80_block(62);
								CHANNEL(channel_2)->unk_10 = a_2;
								a_2 = CHANNEL(channel_2)->unk_0C + 0x11u;
								if (a_2 >= 0x88u)
								{
									z80_block(7);
									a_2 = 0x77u;
								}
								z80_block(118);
								CHANNEL(channel_2)->unk_0C = a_2;
								b = a_2;
								c = a_2 & 0x70u;
								a_2 = (((b >> 1) | ((uint32_t)b << 7)) & 3u) | c;
								t5 = ((uint32_t)b << 8) | c;
								b = (uint8_t)(bc_alt >> 8);
								bc_alt = t5;
								de_alt = de;
								hl_alt = channel;
								hl = 0xF801u;
								de_2 = FM_F800;
								c = a_2;
								a_2 = unk_F683 + 0x38u;
								bc_2 = c;
								sound_1186(bc_2, de_2, hl, a_2);
								z80_block(4);
								bc_alt = ((uint32_t)b << 8) | c;
								de_alt = de_2;
								t6 = hl;
								channel = hl_alt;
								hl_alt = t6;
							}
						}
					}
					z80_block(62);
					channel = IN_PAGE(channel, (uint8_t)(0x15u + channel));
					de_2 = z80_read8(channel);
					channel++;
					de_2 |= (uint32_t)z80_read8(channel) << 8;
					channel++;
					if (z80_read8(channel) != 0u)
					{
						z80_cycles(7);
						sound_1E7F(channel_2, &de_2, &channel);
					}
					z80_block(72);
					channel++;
					c = z80_read8(channel);
					channel++;
					b = z80_read8(channel);
					t7 = de_2;
					t8 = channel;
					de_2 = t7 + (((uint32_t)b << 8) | c);
					hl = t8 + 1u;
					if (z80_read8(hl) != 0u)
					{
						z80_cycles(7);
						bc = ((uint32_t)b << 8) | c;
						sound_1EC5(bc, channel_2, &de_2, &hl);
					}
					z80_block(72);
					hl++;
					c = z80_read8(hl);
					hl++;
					t9 = de_2;
					t10 = hl;
					de_2 = t9 + (((uint32_t)z80_read8(hl) << 8) | c);
					hl = t10 + 1u;
					a_2 = z80_read8(hl);
					if (a_2 != 0u)
					{
						z80_cycles(7);
						sound_1E9F(channel_2, a_2, &de_2, &hl);
					}
					z80_block(72);
					hl++;
					c = z80_read8(hl);
					hl++;
					b = z80_read8(hl);
					t11 = de_2;
					t12 = hl;
					de_2 = t11 + (((uint32_t)b << 8) | c);
					hl = t12 + 1u;
					a_2 = z80_read8(hl);
					if (a_2 != 0u)
					{
						z80_cycles(7);
						bc = ((uint32_t)b << 8) | c;
						sound_1F5C(channel_2, a_2, &bc, &de_2, &hl);
						b = (uint8_t)(bc >> 8);
						c = (uint8_t)bc;
					}
					z80_block(63);
					hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
					z80_write8(hl, (uint8_t)de_2);
					hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
					z80_write8(hl, de_2 >> 8);
					stack = de_2;
					bc_alt = ((uint32_t)b << 8) | c;
					de_alt = de_2;
					hl_alt = hl + 2u;
					hl = stack;
					a_2 = (uint8_t)(hl >> 8);
					for (;;)
					{
						z80_block(17);
						if (a_2 < 0x18u)
							break;
						z80_block(17);
						a_2 -= 0x18u;
					}
					z80_block(168);
					hl = (hl & 0xFFu) | ((uint32_t)a_2 << 8);
					AS16(CHANNEL(channel_2)->unk_28) = hl;
					hl = hl * 2u * 2u;
					a_2 = unk_F683 + 0x28u;
					b = (uint8_t)hl;
					de_2 = FM_F800;
					c = key_codes[hl >> 8];
					hl = 0xF801u;
					bc_2 = c;
					sound_1186(bc_2, de_2, hl, a_2);
					z80_block(28);
					c = b;
					a_2 += 8u;
					bc_2 = c;
					sound_1186(bc_2, de_2, hl, a_2);
					z80_block(14);
					a_2 = 0u;
					bc = ((uint32_t)b << 8) | c;
					sound_2477(channel_2, a_2, &bc, &de_2, &hl);
					return de_2;
				}
				z80_block(59);
				CHANNEL(channel - 0x5u)->unk_05 = a_2;
				channel++;
				de_2 = CHANNEL(channel - 0x6u)->unk_06;
				channel++;
				de_2 |= (uint32_t)CHANNEL(channel - 0x7u)->unk_07 << 8;
				stack = channel;
			}
			for (;;)
			{
				do
				{
					if (!L_002296 && !L_002296 && !L_002296 && ((c >> 1) & 1u) != 0u)
					{
						z80_cycles(5);
						z80_block(6);
						de_2++;
					}
					else
					{
						if (!L_002296)
						{
							if (!L_002296)
							{
								if (!L_002296)
								{
									z80_block(33);
									CHANNEL(channel_2)->unk_02 |= 0x20u;
								}
							}
						}
						if (L_002296 || L_002296 || L_002296 || ((c >> 1) & 1u) == 0u)
						{
							L_002296 = false;
							z80_block(78);
							bc_alt = ((uint32_t)b << 8) | c;
							de_alt = de_2 + 1u;
							hl_alt = channel;
							a_2 = unk_F683;
							b = a_2;
							de_2 = FM_F800;
							hl = 0xF801u;
							a_2 += 0x38u;
							bc_2 = 0u;
							sound_1186(bc_2, de_2, hl, a_2);
							z80_block(28);
							a_2 = 8u;
							bc_2 = b;
							sound_1186(bc_2, de_2, hl, a_2);
							z80_block(47);
							a_2 = b - 0x20u;
							bc = CHANNEL(channel_2)->unk_40;
							sound_11A4(de_2, hl, &bc, &a_2);
							z80_block(43);
							a_2 += 0x10u;
							bc = CHANNEL(channel_2)->unk_41;
							sound_11A4(de_2, hl, &bc, &a_2);
							z80_block(43);
							a_2 -= 8u;
							bc = CHANNEL(channel_2)->unk_42;
							sound_11A4(de_2, hl, &bc, &a_2);
							z80_block(43);
							a_2 += 0x10u;
							bc = CHANNEL(channel_2)->unk_43;
							sound_11A4(de_2, hl, &bc, &a_2);
							c = (uint8_t)bc;
							z80_block(22);
							bc_alt = ((uint32_t)b << 8) | c;
							t13 = de_2;
							de_2 = de_alt;
							de_alt = t13;
							hl_alt = hl;
						}
						else
						{
							z80_block(6);
							de_2++;
						}
					}
					for (;;)
					{
						z80_block(24);
						a_2 = z80_read8(de_2);
						if (a_2 == 0xDFu)
						{
							z80_block(30);
							if (((CHANNEL(channel_2)->unk_02 >> 6) & 1u) != 0u)
							{
								z80_block(33);
								CHANNEL(channel_2)->unk_02 &= 0xBFu;
								z80_block(6);
								de_2++;
								continue;
							}
							z80_block(33);
							CHANNEL(channel_2)->unk_02 |= 0x40u;
							z80_block(6);
							de_2++;
							continue;
						}
						z80_block(30);
						L_001CCB = ((CHANNEL(channel_2)->unk_02 >> 6) & 1u) != 0u;
						if (L_001CCB)
							break;
						z80_block(17);
						L_001CA4 = a_2 < 0xD0u;
						if (L_001CA4)
							break;
						z80_block(71);
						a_2 += 0x30u;
						c = ((uint32_t)a_2 << 1) | (a_2 >> 7);
						b = 0u;
						hl = track_commands_ADDRESS + c;
						channel = SOUND_ROM16(hl);
						switch (channel)
						{
						case 0x001FC9u:
							z80_block(73);
							c = SOUND_ROM8(volume_steps_ADDRESS + (((uint32_t)b << 8) | (z80_read8(de_2) & 0xFu)));
							count = CHANNEL(channel_2)->unk_34 + 1u;
							a_2 = 0u;
							for (;;)
							{
								z80_block(12);
								a_2 += c;
								count--;
								if (count == 0u)
									break;
								z80_cycles(5);
							}
							z80_block(52);
							CHANNEL(channel_2)->unk_2E = a_2;
							CHANNEL(channel_2)->unk_02 |= 8u;
							z80_block(6);
							de_2++;
							continue;
						case 0x001FE4u:
							z80_block(30);
							de_2++;
							a_2 = z80_read8(de_2);
							if (a_2 < 0x13u)
							{
								z80_block(29);
								CHANNEL(channel_2)->unk_34 = a_2;
							}
							else
							{
								z80_block(7);
								a_2 = 0x12u;
								z80_block(29);
								CHANNEL(channel_2)->unk_34 = a_2;
							}
							z80_block(6);
							de_2++;
							continue;
						case 0x001FF3u:
							z80_block(108);
							de_2++;
							a_2 = z80_read8(de_2);
							a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
							a_alt = (((a_2 >> 1) | ((uint32_t)a_2 << 7)) & 0xC0u) | CHANNEL(channel_2)->unk_2F;
							hl = 0xF801u;
							a_2 = unk_F683 + 0x20u;
							bc = FM_F800;
							sound_1223(bc, hl, a_2);
							z80_block(10);
							z80_block(6);
							de_2++;
							continue;
						case 0x00200Eu:
							z80_block(158);
							CHANNEL(stack - 0x7u)->unk_07 = de_2 >> 8;
							CHANNEL(channel_2)->unk_02 |= 0x80u;
							CHANNEL(channel_2)->unk_06 = (uint8_t)de_2;
							CHANNEL(channel_2)->unk_05 = CHANNEL(channel_2)->unk_04;
							de_2 = FM_F800;
							hl = 0xF801u;
							c = unk_F683;
							a_2 = 8u;
							bc_2 = c;
							sound_1186(bc_2, de_2, hl, a_2);
							z80_block(47);
							a_2 = c - 0x20u;
							bc = CHANNEL(channel_2)->unk_40;
							sound_11A4(de_2, hl, &bc, &a_2);
							z80_block(43);
							a_2 += 0x10u;
							bc = CHANNEL(channel_2)->unk_41;
							sound_11A4(de_2, hl, &bc, &a_2);
							z80_block(43);
							a_2 -= 8u;
							bc = CHANNEL(channel_2)->unk_42;
							sound_11A4(de_2, hl, &bc, &a_2);
							z80_block(36);
							a_2 += 0x10u;
							bc = CHANNEL(channel_2)->unk_43;
							sound_11A4(de_2, hl, &bc, &a_2);
							return de_2;
						case 0x00204Du:
							z80_block(30);
							if (((CHANNEL(channel_2)->unk_02 >> 6) & 1u) != 0u)
							{
								z80_block(33);
								CHANNEL(channel_2)->unk_02 &= 0xBFu;
								z80_block(6);
								de_2++;
								continue;
							}
							z80_block(33);
							CHANNEL(channel_2)->unk_02 |= 0x40u;
							z80_block(6);
							de_2++;
							continue;
						case 0x002062u:
							z80_block(126);
							de_2++;
							a_2 = z80_read8(de_2) & 0x10u;
							a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
							a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
							CHANNEL(channel_2)->unk_02 = (a_2 >> 1) | ((uint32_t)a_2 << 7) | 1u;
							de_2++;
							a_2 = z80_read8(de_2);
							CHANNEL(channel_2)->unk_04 = a_2;
							CHANNEL(channel_2)->unk_05 = a_2;
							bc = ((uint32_t)b << 8) | c;
							sound_2523(channel_2, &bc, &de_2, &channel);
							z80_block(65);
							de_2++;
							CHANNEL(channel_2)->unk_2C = z80_read8(de_2);
							CHANNEL(channel_2)->unk_02 |= 0x20u;
							z80_block(6);
							de_2++;
							continue;
						case 0x002085u:
							z80_block(68);
							de_2++;
							a_2 = z80_read8(de_2) & 0x10u;
							a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
							a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
							CHANNEL(channel_2)->unk_02 = (a_2 >> 1) | ((uint32_t)a_2 << 7) | 1u;
							z80_block(6);
							de_2++;
							continue;
						case 0x002094u:
							z80_block(61);
							de_2++;
							a_2 = z80_read8(de_2);
							CHANNEL(channel_2)->unk_04 = a_2;
							CHANNEL(channel_2)->unk_05 = a_2;
							z80_block(6);
							de_2++;
							continue;
						case 0x00209Fu:
							z80_block(17);
							bc = ((uint32_t)b << 8) | c;
							sound_2523(channel_2, &bc, &de_2, &channel);
							b = (uint8_t)(bc >> 8);
							c = (uint8_t)bc;
							z80_block(30);
							if (((CHANNEL(channel_2)->unk_02 >> 1) & 1u) == 0u)
							{
								z80_block(6);
								de_2++;
								continue;
							}
							L_0020A9 = true;
							break;
						case 0x0020ACu:
							z80_block(65);
							de_2++;
							CHANNEL(channel_2)->unk_2C = z80_read8(de_2);
							CHANNEL(channel_2)->unk_02 |= 8u;
							z80_block(6);
							de_2++;
							continue;
						case 0x0020B8u:
							z80_block(46);
							de_2++;
							a_2 = z80_read8(de_2);
							CHANNEL(channel_2)->unk_1F = a_2;
							if (a_2 == 0u)
							{
								z80_block(6);
								de_2++;
								continue;
							}
							z80_block(185);
							hl = fm_shapes_ADDRESS + (((uint32_t)b << 8) | (uint8_t)(((uint32_t)a_2 << 1) | (a_2 >> 7)));
							b = SOUND_ROM8(hl + 1u);
							CHANNEL(channel_2)->unk_45 = SOUND_ROM8(hl);
							CHANNEL(channel_2)->unk_46 = b;
							de_2++;
							a_2 = z80_read8(de_2) & ~0xFu;
							a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
							a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
							CHANNEL(channel_2)->unk_12 = ((a_2 >> 1) | ((uint32_t)a_2 << 7)) + 1u;
							CHANNEL(channel_2)->unk_47 = z80_read8(de_2) & 0xFu;
							z80_block(6);
							de_2++;
							continue;
						case 0x0020E4u:
							z80_block(46);
							de_2++;
							a_2 = z80_read8(de_2);
							CHANNEL(channel_2)->unk_22 = a_2;
							if (a_2 == 0u)
							{
								z80_block(48);
								AS8(CHANNEL(channel_2)->unk_23) = a_2;
								AT8(CHANNEL(channel_2)->unk_23, 1) = a_2;
								z80_block(6);
								de_2++;
								continue;
							}
							z80_block(138);
							de_2++;
							AT8(CHANNEL(channel_2)->unk_48, 1) = z80_read8(de_2);
							de_2++;
							AS8(CHANNEL(channel_2)->unk_48) = z80_read8(de_2);
							de_2++;
							CHANNEL(channel_2)->unk_4B = z80_read8(de_2);
							de_2++;
							CHANNEL(channel_2)->unk_4A = z80_read8(de_2);
							z80_block(6);
							de_2++;
							continue;
						case 0x00210Du:
							z80_block(50);
							de_2++;
							a_2 = z80_read8(de_2);
							CHANNEL(channel_2)->unk_1C = a_2;
							if (a_2 == 0u)
							{
								z80_block(48);
								AS8(CHANNEL(channel_2)->unk_1D) = 0u;
								AT8(CHANNEL(channel_2)->unk_1D, 1) = 0u;
							}
							else
							{
								z80_block(73);
								de_2++;
								zero = (z80_read8(de_2) & 0x80u) == 0u;
								carry = 0u;
								zero_alt = zero;
								carry_alt = carry;
								b = z80_read8(de_2) & 0x7Fu;
								de_2++;
								a_2 = z80_read8(de_2);
								c = a_2;
								a_alt = a_2;
								zero = zero_alt;
								carry = carry_alt;
								if (zero)
								{
									z80_block(38);
									CHANNEL(channel_2)->unk_4C = c;
									CHANNEL(channel_2)->unk_4D = b;
									z80_block(48);
									AS8(CHANNEL(channel_2)->unk_1D) = 0u;
									AT8(CHANNEL(channel_2)->unk_1D, 1) = 0u;
								}
								else
								{
									z80_block(33);
									hl = 0u - (((uint32_t)b << 8) | c) - carry;
									c = (uint8_t)hl;
									b = (uint8_t)(hl >> 8);
									z80_block(38);
									CHANNEL(channel_2)->unk_4C = c;
									CHANNEL(channel_2)->unk_4D = b;
									z80_block(48);
									AS8(CHANNEL(channel_2)->unk_1D) = 0u;
									AT8(CHANNEL(channel_2)->unk_1D, 1) = 0u;
								}
							}
							z80_block(6);
							de_2++;
							continue;
						case 0x00213Fu:
							z80_block(46);
							de_2++;
							a_2 = z80_read8(de_2);
							CHANNEL(channel_2)->unk_4E = a_2;
							if (a_2 == 0u)
							{
								z80_block(48);
								CHANNEL(channel_2)->unk_2A = a_2;
								CHANNEL(channel_2)->unk_2B = b;
							}
							else
							{
								z80_block(61);
								CHANNEL(channel_2)->unk_3F = a_2;
								de_2++;
								a_2 = z80_read8(de_2);
								c = a_2;
								a_2 &= 0x7Fu;
								if (c >> 7 != 0u)
								{
									z80_block(48);
									CHANNEL(channel_2)->unk_2A = a_2;
									CHANNEL(channel_2)->unk_2B = b;
								}
								else
								{
									z80_block(8);
									a_2 = 0u - a_2;
									z80_block(48);
									CHANNEL(channel_2)->unk_2A = a_2;
									CHANNEL(channel_2)->unk_2B = b;
								}
							}
							z80_block(6);
							de_2++;
							continue;
						case 0x002160u:
							z80_block(47);
							hl = FM_F800;
							b = 0x18u;
							de_2++;
							a_2 = z80_read8(de_2);
							bc = (bc & 0xFFu) | 0x1800u;
							hl = sound_1193(bc, hl, a_2);
							z80_block(41);
							b++;
							de_2++;
							a_2 = z80_read8(de_2) | 0x80u;
							bc = (bc & 0xFFu) | ((uint32_t)b << 8);
							hl = sound_1193(bc, hl, a_2);
							z80_block(37);
							de_2++;
							a_2 = z80_read8(de_2) & 0x7Fu;
							bc = (bc & 0xFFu) | ((uint32_t)b << 8);
							hl = sound_1193(bc, hl, a_2);
							z80_block(44);
							de_2++;
							a_2 = z80_read8(de_2) & 3u;
							bc = (bc & 0xFFu) | 0x1B00u;
							sound_1193(bc, hl, a_2);
							z80_block(36);
							t14 = z80_read8(de_2) & ~0xFu;
							a_2 = (t14 >> 1) | ((uint32_t)t14 << 7);
							a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
							a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
							if (t14 != 0u)
							{
								z80_block(19);
								CHANNEL(channel_2)->unk_4F = a_2;
								z80_block(42);
								de_2++;
								CHANNEL(channel_2)->unk_14 = z80_read8(de_2);
							}
							else
							{
								z80_block(4);
								a_2++;
								z80_block(19);
								CHANNEL(channel_2)->unk_4F = a_2;
								z80_block(42);
								de_2++;
								CHANNEL(channel_2)->unk_14 = z80_read8(de_2);
							}
							z80_block(6);
							de_2++;
							continue;
						case 0x00218Fu:
							z80_block(42);
							de_2++;
							CHANNEL(channel_2)->unk_14 = z80_read8(de_2);
							z80_block(6);
							de_2++;
							continue;
						case 0x002197u:
							z80_block(42);
							de_2++;
							CHANNEL(channel_2)->unk_25 = z80_read8(de_2);
							z80_block(6);
							de_2++;
							continue;
						case 0x00219Fu:
							z80_block(42);
							de_2++;
							a_2 = z80_read8(de_2);
							c = a_2;
							a_2 &= 0x7Fu;
							if (c >> 7 == 0u)
							{
								z80_block(48);
								CHANNEL(channel_2)->unk_16 = a_2;
								CHANNEL(channel_2)->unk_17 = b;
							}
							else
							{
								z80_block(12);
								a_2 = 0u - a_2;
								b--;
								z80_block(48);
								CHANNEL(channel_2)->unk_16 = a_2;
								CHANNEL(channel_2)->unk_17 = b;
							}
							z80_block(6);
							de_2++;
							continue;
						case 0x0021B5u:
							z80_block(33);
							if (CHANNEL(channel_2)->unk_3E != 0u)
							{
								z80_block(33);
								t15 = CHANNEL(channel_2)->unk_3E;
								CHANNEL(channel_2)->unk_3E = t15 - 1u;
								if (t15 == 1u)
								{
									z80_block(109);
									CHANNEL(channel_2)->unk_2D = 0u;
									CHANNEL(channel_2)->unk_18 = 0u;
									CHANNEL(channel_2)->unk_19 = 0u;
									CHANNEL(channel_2)->unk_3E = 0u;
									CHANNEL(channel_2)->unk_02 |= 8u;
									z80_block(6);
									de_2++;
									continue;
								}
								z80_block(158);
								hl = (CHANNEL(channel_2)->unk_18 | ((uint32_t)CHANNEL(channel_2)->unk_19 << 8u)) + CHANNEL(channel_2)->unk_52;
								AS16(CHANNEL(channel_2)->unk_18) = hl;
								t16 = CHANNEL(channel_2)->unk_50;
								CHANNEL(channel_2)->unk_50 = t16 - 1u;
								if (t16 != 1u)
								{
									z80_block(48);
									de_2 = ((CHANNEL(channel_2)->unk_54 >> 8u) | ((uint32_t)CHANNEL(channel_2)->unk_56 << 8u));
								}
								else
								{
									z80_block(118);
									CHANNEL(channel_2)->unk_02 |= 8u;
									CHANNEL(channel_2)->unk_50 = CHANNEL(channel_2)->unk_51;
									CHANNEL(channel_2)->unk_2D += (uint8_t)CHANNEL(channel_2)->unk_54;
									z80_block(48);
									de_2 = ((CHANNEL(channel_2)->unk_54 >> 8u) | ((uint32_t)CHANNEL(channel_2)->unk_56 << 8u));
								}
								z80_block(6);
								de_2++;
								continue;
							}
							z80_block(74);
							de_2++;
							CHANNEL(channel_2)->unk_3E = z80_read8(de_2);
							de_2++;
							a_2 = z80_read8(de_2);
							c = a_2;
							a_2 &= 0x7Fu;
							if (c >> 7)
							{
								z80_block(12);
								a_2 = 0u - a_2;
								b--;
							}
							z80_block(80);
							AS8(CHANNEL(channel_2)->unk_52) = a_2;
							AT8(CHANNEL(channel_2)->unk_52, 1) = b;
							de_2++;
							a_2 = z80_read8(de_2);
							c = a_2;
							a_2 &= 0xFu;
							if (c >> 7 == 0u)
							{
								z80_block(8);
								a_2 = 0u - a_2;
							}
							z80_block(57);
							AS8(CHANNEL(channel_2)->unk_54) = a_2;
							a_2 = c & 0x70u;
							a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
							a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
							a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
							a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
							if (a_2 != 0u)
								z80_cycles(5);
							else
							{
								z80_block(4);
								a_2++;
							}
							z80_block(143);
							CHANNEL(channel_2)->unk_51 = a_2;
							CHANNEL(channel_2)->unk_50 = a_2;
							AT16(CHANNEL(channel_2)->unk_54, 1) = de_2;
							CHANNEL(channel_2)->unk_2D = 0u;
							CHANNEL(channel_2)->unk_18 = 0u;
							CHANNEL(channel_2)->unk_19 = 0u;
							z80_block(6);
							de_2++;
							continue;
						case 0x00225Bu:
							z80_block(46);
							de_2++;
							a_2 = z80_read8(de_2);
							CHANNEL(channel_2)->unk_1C = a_2;
							if (a_2 == 0u)
								z80_block(10);
							else
							{
								z80_block(58);
								CHANNEL(channel_2)->unk_0E = a_2;
								de_2++;
								a_2 = z80_read8(de_2);
								c = a_2;
								a_2 &= 0x7Fu;
								if (c >> 7 == 0u)
									z80_cycles(5);
								else
								{
									z80_block(12);
									a_2 = 0u - a_2 - 1u;
								}
								z80_block(66);
								AT8(CHANNEL(channel_2)->unk_1D, 1) = 0u;
								CHANNEL(channel_2)->unk_4D = a_2;
								de_2++;
								a_2 = z80_read8(de_2);
								if (c >> 7 == 0u)
								{
									z80_cycles(5);
									z80_block(38);
									AS8(CHANNEL(channel_2)->unk_1D) = 0u;
									CHANNEL(channel_2)->unk_4C = a_2;
									z80_block(10);
								}
								else
								{
									z80_block(19);
									a_2 = 0u - a_2;
									if (a_2 != 0u)
									{
										z80_cycles(5);
										z80_block(38);
										AS8(CHANNEL(channel_2)->unk_1D) = 0u;
										CHANNEL(channel_2)->unk_4C = a_2;
										z80_block(10);
									}
									else
									{
										z80_block(23);
										CHANNEL(channel_2)->unk_4D++;
										z80_block(38);
										AS8(CHANNEL(channel_2)->unk_1D) = 0u;
										CHANNEL(channel_2)->unk_4C = a_2;
										z80_block(10);
									}
								}
							}
							z80_block(6);
							de_2++;
							continue;
						case 0x002292u:
							break;
						case 0x002296u:
							L_002296 = true;
							break;
						case 0x0022D6u:
							z80_block(52);
							de_2++;
							a_alt = z80_read8(de_2);
							a_2 = z80_read8((uint16_t)(de_2 + 1u));
							de_2 = (uint32_t)a_2 << 8;
							t17 = a_2;
							a_2 = a_alt;
							a_alt = t17;
							de_2 |= a_2;
							continue;
						case 0x0022E1u:
							z80_block(54);
							de_2++;
							if (((uint8_t)CHANNEL(channel_2)->unk_35 | (uint8_t)(CHANNEL(channel_2)->unk_35 >> 8u)) != 0u)
							{
								z80_block(59);
								CHANNEL(channel_2)->unk_57++;
								if (z80_read8(de_2) == CHANNEL(channel_2)->unk_57)
								{
									z80_block(48);
									AS8(CHANNEL(channel_2)->unk_35) = b;
									AT8(CHANNEL(channel_2)->unk_35, 1) = b;
									z80_block(6);
									de_2++;
									continue;
								}
								z80_block(48);
								de_2 = CHANNEL(channel_2)->unk_35;
								continue;
							}
							z80_block(67);
							CHANNEL(channel_2)->unk_35 = de_2;
							CHANNEL(channel_2)->unk_57 = b;
							continue;
						case 0x002313u:
							z80_block(54);
							de_2++;
							if ((CHANNEL(channel_2)->unk_37 | CHANNEL(channel_2)->unk_38) != 0u)
							{
								z80_block(59);
								CHANNEL(channel_2)->unk_58++;
								if (z80_read8(de_2) == CHANNEL(channel_2)->unk_58)
								{
									z80_block(48);
									CHANNEL(channel_2)->unk_37 = b;
									CHANNEL(channel_2)->unk_38 = b;
									z80_block(6);
									de_2++;
									continue;
								}
								z80_block(48);
								de_2 = (CHANNEL(channel_2)->unk_37 | ((uint32_t)CHANNEL(channel_2)->unk_38 << 8u));
								continue;
							}
							z80_block(67);
							AS16(CHANNEL(channel_2)->unk_37) = de_2;
							CHANNEL(channel_2)->unk_58 = b;
							continue;
						case 0x002345u:
							z80_block(48);
							if ((CHANNEL(channel_2)->unk_39 | CHANNEL(channel_2)->unk_3A) != 0u)
							{
								z80_block(86);
								de_2 = (CHANNEL(channel_2)->unk_39 | ((uint32_t)CHANNEL(channel_2)->unk_3A << 8u));
								CHANNEL(channel_2)->unk_39 = b;
								CHANNEL(channel_2)->unk_3A = b;
								continue;
							}
							z80_block(96);
							de_2++;
							a_alt = z80_read8(de_2);
							de_2++;
							a_2 = z80_read8(de_2);
							de_2++;
							AS16(CHANNEL(channel_2)->unk_39) = de_2;
							de_2 = (uint32_t)a_2 << 8;
							t18 = a_2;
							a_2 = a_alt;
							a_alt = t18;
							de_2 |= a_2;
							continue;
						case 0x00236Fu:
							z80_block(48);
							if ((CHANNEL(channel_2)->unk_3B | CHANNEL(channel_2)->unk_3C) != 0u)
							{
								z80_block(86);
								de_2 = (CHANNEL(channel_2)->unk_3B | ((uint32_t)CHANNEL(channel_2)->unk_3C << 8u));
								CHANNEL(channel_2)->unk_3B = b;
								CHANNEL(channel_2)->unk_3C = b;
								continue;
							}
							z80_block(96);
							de_2++;
							a_alt = z80_read8(de_2);
							de_2++;
							a_2 = z80_read8(de_2);
							de_2++;
							AS16(CHANNEL(channel_2)->unk_3B) = de_2;
							de_2 = (uint32_t)a_2 << 8;
							t19 = a_2;
							a_2 = a_alt;
							a_alt = t19;
							de_2 |= a_2;
							continue;
						case 0x002399u:
							z80_block(59);
							a_2 = CHANNEL(channel_2)->unk_3D + 1u;
							CHANNEL(channel_2)->unk_3D = a_2;
							if (a_2 == 1u)
							{
								z80_block(48);
								AS16(CHANNEL(channel_2)->unk_59) = de_2;
								z80_block(6);
								de_2++;
								continue;
							}
							z80_block(18);
							if ((a_2 & 1u) == 0u)
							{
								z80_block(17);
								if (a_2 == 2u)
								{
									z80_block(6);
									de_2++;
									continue;
								}
								z80_block(48);
								de_2 = CHANNEL(channel_2)->unk_5B;
								continue;
							}
							z80_block(30);
							de_2++;
							if (z80_read8(de_2) != 0xFEu)
							{
								z80_block(86);
								CHANNEL(channel_2)->unk_5B = de_2;
								de_2 = (CHANNEL(channel_2)->unk_59 | ((uint32_t)CHANNEL(channel_2)->unk_5A << 8u));
							}
							else
							{
								z80_block(25);
								CHANNEL(channel_2)->unk_3D = 0xFFu;
								de_2++;
								z80_block(86);
								CHANNEL(channel_2)->unk_5B = de_2;
								de_2 = (CHANNEL(channel_2)->unk_59 | ((uint32_t)CHANNEL(channel_2)->unk_5A << 8u));
							}
							z80_block(6);
							de_2++;
							continue;
						case 0x0023DCu:
							z80_block(113);
							CHANNEL(channel_2)->unk_01 = b;
							CHANNEL(channel_2)->unk_00 = b;
							de_2 = FM_F800;
							hl = 0xF801u;
							a_2 = unk_F683;
							b = a_2;
							c = a_2;
							a_2 = 8u;
							bc_2 = c;
							sound_1186(bc_2, de_2, hl, a_2);
							z80_block(47);
							a_2 = b - 0x20u;
							bc = CHANNEL(channel_2)->unk_40;
							sound_11A4(de_2, hl, &bc, &a_2);
							z80_block(43);
							a_2 += 0x10u;
							bc = CHANNEL(channel_2)->unk_41;
							sound_11A4(de_2, hl, &bc, &a_2);
							z80_block(43);
							a_2 -= 8u;
							bc = CHANNEL(channel_2)->unk_42;
							sound_11A4(de_2, hl, &bc, &a_2);
							z80_block(36);
							a_2 += 0x10u;
							bc = CHANNEL(channel_2)->unk_43;
							sound_11A4(de_2, hl, &bc, &a_2);
							return de_2;
						case 0x002414u:
							z80_block(10);
							z80_block(6);
							de_2++;
							continue;
						}
						if (L_0020A9)
							break;
						if (L_002296)
							break;
						break;
					}
					if (L_001CCB)
						break;
					if (L_001CA4)
						break;
					if (L_0020A9)
						break;
				} while (L_002296);
				if (L_001CCB)
					break;
				if (L_001CA4)
					break;
				if (L_0020A9)
					break;
				z80_block(23);
				CHANNEL(channel_2)->unk_02 |= 0x20u;
				L_002296 = true;
			}
		}
		if (L_001CCB || L_001CA4 || !L_0020A9)
		{
			if (L_001CCB || !L_001CA4)
			{
				if (!L_001CCB)
				{
					z80_block(22);
					if (unk_F699 != 0u)
					{
						z80_cycles(6);
						return de;
					}
					z80_block(53);
					channel++;
					a_2 = CHANNEL(channel - 0x3u)->unk_03;
					channel++;
					c = CHANNEL(channel - 0x4u)->unk_04;
					channel++;
					b = CHANNEL(channel - 0x5u)->unk_05;
					if (a_2 != 0u)
					{
						z80_block(30);
						t20 = CHANNEL(channel_2)->unk_3B;
						CHANNEL(channel_2)->unk_3B = t20 - 1u;
						if (t20 != 1u)
							z80_cycles(5);
						else
						{
							z80_block(25);
							CHANNEL(channel_2)->unk_3B = a_2;
							t21 = (((uint32_t)b << 8) | c) + 1u;
							b = (uint8_t)(t21 >> 8);
							c = (uint8_t)t21;
						}
					}
					z80_block(50);
					t22 = (((uint32_t)b << 8) | c) - 1u;
					b = (uint8_t)(t22 >> 8);
					c = (uint8_t)t22;
					CHANNEL(channel - 0x5u)->unk_05 = b;
					CHANNEL(channel_2)->unk_04 = c;
					if ((c | b) != 0u)
					{
						z80_block(25);
						if (CHANNEL(channel_2)->unk_02 >> 7 != 0u)
						{
							z80_cycles(6);
							return de;
						}
						z80_block(33);
						a_2 = CHANNEL(channel_2)->unk_3A;
						if (a_2 != 0u)
						{
							z80_block(33);
							t23 = CHANNEL(channel_2)->unk_15;
							CHANNEL(channel_2)->unk_15 = t23 - 1u;
							if (t23 == 1u)
							{
								z80_block(56);
								CHANNEL(channel_2)->unk_15++;
								t24 = CHANNEL(channel_2)->unk_0F;
								CHANNEL(channel_2)->unk_0F = t24 - 1u;
								if (t24 == 1u)
								{
									z80_block(62);
									CHANNEL(channel_2)->unk_0F = a_2;
									a_2 = CHANNEL(channel_2)->unk_0E + 0x11u;
									if (a_2 >= 0x88u)
									{
										z80_block(7);
										a_2 = 0x77u;
									}
									z80_block(118);
									CHANNEL(channel_2)->unk_0E = a_2;
									b = a_2;
									c = a_2 & 0x70u;
									a_2 = (((b >> 1) | ((uint32_t)b << 7)) & 3u) | c;
									bc_alt = ((uint32_t)b << 8) | c;
									t25 = de;
									de_2 = de_alt;
									de_alt = t25;
									hl_alt = channel;
									hl = 0xF801u;
									b = 0xF8u;
									c = 0u;
									a_alt = a_2;
									a_2 = unk_F683 + 0x38u;
									bc = FM_F800;
									sound_1223(bc, hl, a_2);
									z80_block(4);
									bc_alt = ((uint32_t)b << 8) | c;
									t26 = de_2;
									de = de_alt;
									de_alt = t26;
									t27 = hl;
									channel = hl_alt;
									hl_alt = t27;
								}
							}
						}
						z80_block(56);
						c = CHANNEL(channel_2)->unk_4A;
						a_2 = CHANNEL(channel_2)->unk_4B;
						b = a_2;
						if ((a_2 | c) != 0u)
						{
							z80_block(62);
							t28 = (((uint32_t)b << 8) | c) - 1u;
							b = (uint8_t)(t28 >> 8);
							c = (uint8_t)t28;
							CHANNEL(channel_2)->unk_4A = c;
							CHANNEL(channel_2)->unk_4B = b;
							if ((b | c) == 0u)
							{
								z80_block(65);
								t29 = ((uint32_t)b << 8) | c;
								b = (uint8_t)(bc_alt >> 8);
								bc_alt = t29;
								de_alt = de;
								hl_alt = channel;
								c = unk_F683;
								a_2 = 8u;
								de_2 = FM_F800;
								hl = 0xF801u;
								bc_2 = c;
								sound_1186(bc_2, de_2, hl, a_2);
								z80_block(4);
								t30 = ((uint32_t)b << 8) | c;
								b = (uint8_t)(bc_alt >> 8);
								bc_alt = t30;
								de_alt = de_2;
								t31 = hl;
								channel = hl_alt;
								hl_alt = t31;
							}
						}
						z80_block(66);
						channel = IN_PAGE(channel, (uint8_t)(0x16u + channel));
						de_2 = z80_read8(channel);
						channel++;
						de_2 |= (uint32_t)z80_read8(channel) << 8;
						channel++;
						a_2 = z80_read8(channel);
						c = a_2;
						if (a_2 != 0u)
						{
							z80_cycles(7);
							sound_1521(channel_2, &bc, &de_2, &channel);
							b = (uint8_t)(bc >> 8);
							c = (uint8_t)bc;
						}
						z80_block(27);
						channel++;
						a_2 = z80_read8(channel);
						if (a_2 != 0u)
						{
							z80_cycles(7);
							bc = ((uint32_t)b << 8) | c;
							sound_15C0(channel_2, &bc, &de_2, &channel, &a_2);
							c = (uint8_t)bc;
						}
						z80_block(31);
						channel = IN_PAGE(channel, (uint8_t)(channel + 1u));
						z80_write8(channel, (uint8_t)de_2);
						channel = IN_PAGE(channel, (uint8_t)(channel + 1u));
						z80_write8(channel, de_2 >> 8);
						if ((a_2 | c) == 0u)
						{
							z80_cycles(6);
							return de_2;
						}
						z80_block(201);
						channel++;
						c = z80_read8(channel);
						channel++;
						t32 = de_2;
						t33 = channel;
						de_2 = t32 + (((uint32_t)z80_read8(channel) << 8) | c);
						hl = t33 + 1u;
						z80_write16(hl, de_2);
						hl = de_2 * 2u * 2u;
						a_2 = unk_F683 + 0x28u;
						b = (uint8_t)hl;
						de_2 = FM_F800;
						c = rom_161C[hl >> 8];
						hl = 0xF801u;
						bc_2 = c;
						sound_1186(bc_2, de_2, hl, a_2);
						z80_block(21);
						a_2 += 8u;
						bc_2 = b;
						sound_1186(bc_2, de_2, hl, a_2);
						return de_2;
					}
					z80_block(37);
					channel++;
					de_2 = CHANNEL(channel - 0x6u)->unk_06;
					channel++;
					de_2 |= (uint32_t)CHANNEL(channel - 0x7u)->unk_07 << 8;
					stack = channel;
					z80_block(6);
					de_2++;
					for (;;)
					{
						z80_block(24);
						a_2 = z80_read8(de_2);
						if (a_2 < 0xD0u)
						{
							z80_block(14);
							if ((a_2 & ~0xFu) != 0u)
								z80_cycles(5);
							else
							{
								z80_block(23);
								CHANNEL(channel_2)->unk_02 |= 0x80u;
							}
							z80_block(24);
							t34 = z80_read8(de_2) & 0xFu;
							a_2 = t34;
							if (t34 != 0u)
								break;
							z80_block(7);
							a_2 |= 0x10u;
							break;
						}
						z80_block(82);
						c = (a_2 + 0x30u) << 1;
						count = 0u;
						hl = track_commands_2_ADDRESS + c;
						hl = SOUND_ROM16(hl);
						a_2 = z80_read8(de_2);
						switch (hl)
						{
						case 0x00167Eu:
							z80_block(62);
							c = SOUND_ROM8(volume_steps_ADDRESS + (((uint32_t)count << 8) | (a_2 & 0xFu)));
							count = CHANNEL(channel_2)->unk_2D;
							a_2 = 0u;
							for (;;)
							{
								z80_block(12);
								a_2 += c;
								count--;
								if (count == 0u)
									break;
								z80_cycles(5);
							}
							z80_block(52);
							AS8(CHANNEL(channel_2)->unk_26) = a_2;
							CHANNEL(channel_2)->unk_02 |= 8u;
							z80_block(6);
							de_2++;
							continue;
						case 0x00169Fu:
							z80_block(30);
							de_2++;
							a_2 = z80_read8(de_2);
							if (a_2 < 0x13u)
							{
								z80_block(29);
								CHANNEL(channel_2)->unk_2D = a_2;
							}
							else
							{
								z80_block(7);
								a_2 = 0x12u;
								z80_block(29);
								CHANNEL(channel_2)->unk_2D = a_2;
							}
							z80_block(6);
							de_2++;
							continue;
						case 0x0016AEu:
							for (;;)
							{
								z80_block(31);
								de_2++;
								count++;
								a_2 = z80_read8(de_2);
								if (a_2 != 0xD9u)
									break;
								z80_cycles(5);
							}
							z80_block(14);
							t35 = a_2 & 0xFu;
							a_2 = t35;
							if (t35 != 0u)
								z80_cycles(5);
							else
							{
								z80_block(7);
								a_2 = 0x10u;
							}
							for (;;)
							{
								z80_block(15);
								a_2 += 0x10u;
								count--;
								if (count == 0u)
									break;
								z80_cycles(5);
							}
							z80_block(10);
							break;
						case 0x0016C2u:
							z80_block(75);
							de_2++;
							a_2 = z80_read8(de_2);
							a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
							a_alt = (((a_2 >> 1) | ((uint32_t)a_2 << 7)) & 0xC0u) | CHANNEL(channel_2)->unk_28;
							if (unk_F68E != 0u)
								z80_cycles(5);
							else
							{
								z80_block(15);
								a_alt = a_alt | 0xC0u;
							}
							z80_block(57);
							hl = 0xF801u;
							a_2 = unk_F683 + 0x20u;
							bc = FM_F800;
							sound_1223(bc, hl, a_2);
							z80_block(10);
							z80_block(6);
							de_2++;
							continue;
						case 0x0016E7u:
							z80_block(42);
							de_2++;
							CHANNEL(channel_2)->unk_3C = z80_read8(de_2);
							z80_block(6);
							de_2++;
							continue;
						case 0x0016EFu:
							z80_block(186);
							de_2++;
							a_2 = z80_read8(de_2) & ~0xFu;
							a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
							a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
							a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
							CHANNEL(channel_2)->unk_08 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
							CHANNEL(channel_2)->unk_09 = z80_read8(de_2) & 0xFu;
							de_2++;
							a_2 = z80_read8(de_2) & ~0xFu;
							a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
							a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
							a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
							CHANNEL(channel_2)->unk_0A = (a_2 >> 1) | ((uint32_t)a_2 << 7);
							CHANNEL(channel_2)->unk_0B = z80_read8(de_2) & 0xFu;
							z80_block(6);
							de_2++;
							continue;
						case 0x001714u:
							z80_block(48);
							a_2 = CHANNEL(channel_2)->unk_38;
							if (a_2 == CHANNEL(channel_2)->unk_3D)
							{
								z80_block(41);
								CHANNEL(channel_2)->unk_3D = a_2 * 2u + a_2;
								z80_block(6);
								de_2++;
								continue;
							}
							z80_block(29);
							CHANNEL(channel_2)->unk_3D = a_2;
							z80_block(6);
							de_2++;
							continue;
						case 0x00172Cu:
							z80_block(33);
							CHANNEL(channel_2)->unk_02 |= 0x20u;
							z80_block(6);
							de_2++;
							continue;
						case 0x001733u:
							z80_block(33);
							a_2 = CHANNEL(channel_2)->unk_39;
							if (a_2 != 0u)
							{
								z80_block(86);
								CHANNEL(channel_2)->unk_3D = a_2;
								CHANNEL(channel_2)->unk_3B = count;
								CHANNEL(channel_2)->unk_03 = count;
								CHANNEL(channel_2)->unk_39 = count;
								z80_block(6);
								de_2++;
								continue;
							}
							z80_block(57);
							a_2 = CHANNEL(channel_2)->unk_3D;
							c = a_2;
							CHANNEL(channel_2)->unk_39 = a_2;
							carry = a_2 & 1u;
							a_2 = a_2 >> 1;
							if (carry == 0u)
							{
								z80_cycles(5);
								z80_block(29);
								CHANNEL(channel_2)->unk_3D = a_2;
							}
							else
							{
								z80_block(42);
								CHANNEL(channel_2)->unk_03 = c;
								CHANNEL(channel_2)->unk_3B = c - 1u;
								z80_block(29);
								CHANNEL(channel_2)->unk_3D = a_2;
							}
							z80_block(6);
							de_2++;
							continue;
						case 0x001761u:
							z80_block(27);
							de_2++;
							a_2 = z80_read8(de_2);
							if (a_2 == 0u)
							{
								z80_block(52);
								de_2++;
								a_2 = z80_read8(de_2);
								unk_F682 = a_2;
								unk_F681 = a_2;
								de_2++;
								a_2 = z80_read8(de_2);
							}
							z80_block(67);
							CHANNEL(channel_2)->unk_38 = a_2;
							c = a_2;
							CHANNEL(channel_2)->unk_3D = a_2 * 2u + c;
							bc = ((uint32_t)count << 8) | c;
							de_2 = sound_1B67(bc, de_2, hl, channel_2);
							z80_block(74);
							de_2++;
							CHANNEL(channel_2)->unk_25 = z80_read8(de_2);
							de_2++;
							CHANNEL(channel_2)->unk_3C = z80_read8(de_2);
							z80_block(6);
							de_2++;
							continue;
						case 0x00178Au:
							z80_block(42);
							de_2++;
							CHANNEL(channel_2)->unk_02 = z80_read8(de_2);
							z80_block(6);
							de_2++;
							continue;
						case 0x001792u:
							z80_block(73);
							de_2++;
							a_2 = z80_read8(de_2);
							CHANNEL(channel_2)->unk_38 = a_2;
							CHANNEL(channel_2)->unk_3D = a_2 * 2u + a_2;
							z80_block(6);
							de_2++;
							continue;
						case 0x0017A0u:
							z80_block(17);
							bc = ((uint32_t)count << 8) | c;
							de_2 = sound_1B67(bc, de_2, hl, channel_2);
							z80_block(10);
							z80_block(6);
							de_2++;
							continue;
						case 0x0017A6u:
							z80_block(65);
							de_2++;
							CHANNEL(channel_2)->unk_25 = z80_read8(de_2);
							CHANNEL(channel_2)->unk_02 |= 8u;
							z80_block(6);
							de_2++;
							continue;
						case 0x0017B2u:
							z80_block(46);
							de_2++;
							a_2 = z80_read8(de_2);
							AS8(CHANNEL(channel_2)->unk_1D) = a_2;
							if (a_2 == 0u)
							{
								z80_block(67);
								AT8(CHANNEL(channel_2)->unk_20, 1) = a_2;
								CHANNEL(channel_2)->unk_22 = a_2;
								CHANNEL(channel_2)->unk_12 = a_2;
								z80_block(6);
								de_2++;
								continue;
							}
							z80_block(133);
							hl = fm_shapes_ADDRESS + (((uint32_t)count << 8) | (uint8_t)(((uint32_t)a_2 << 1) | (a_2 >> 7)));
							CHANNEL(channel_2)->unk_4D = SOUND_ROM8(hl);
							CHANNEL(channel_2)->unk_4E = SOUND_ROM8(hl + 1u);
							de_2++;
							t36 = z80_read8(de_2) & ~0xFu;
							a_2 = (t36 >> 1) | ((uint32_t)t36 << 7);
							a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
							a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
							a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
							if (t36 != 0u)
							{
								z80_block(27);
								count = a_2;
								a_2 = 0u;
								c = CHANNEL(channel_2)->unk_3D;
								for (;;)
								{
									z80_block(12);
									a_2 += c;
									count--;
									if (count == 0u)
										break;
									z80_cycles(5);
								}
							}
							z80_block(70);
							CHANNEL(channel_2)->unk_12 = a_2 + 1u;
							a_2 = z80_read8(de_2) & 0xFu;
							CHANNEL(channel_2)->unk_4C = a_2;
							if (a_2 != 0u)
							{
								z80_block(6);
								de_2++;
								continue;
							}
							z80_block(33);
							CHANNEL(channel_2)->unk_4C++;
							z80_block(6);
							de_2++;
							continue;
						case 0x0017FDu:
							z80_block(70);
							hl = de_2 + 1u;
							a_2 = unk_F681 + z80_read8(hl);
							unk_F681 = a_2;
							unk_F682 = a_2;
							de_2 = hl;
							z80_block(6);
							de_2++;
							continue;
						case 0x00180Du:
							z80_block(44);
							hl = FM_F800;
							b = 0x18u;
							de_2++;
							a_2 = z80_read8(de_2);
							if (a_2 == 0u)
							{
								z80_block(29);
								CHANNEL(channel_2)->unk_14 = a_2;
							}
							else
							{
								z80_block(17);
								bc = (bc & 0xFFu) | ((uint32_t)b << 8);
								hl = sound_1193(bc, hl, a_2);
								z80_block(41);
								b++;
								de_2++;
								a_2 = z80_read8(de_2) | 0x80u;
								bc = (bc & 0xFFu) | ((uint32_t)b << 8);
								hl = sound_1193(bc, hl, a_2);
								z80_block(37);
								de_2++;
								a_2 = z80_read8(de_2) & 0x7Fu;
								bc = (bc & 0xFFu) | ((uint32_t)b << 8);
								hl = sound_1193(bc, hl, a_2);
								z80_block(42);
								de_2++;
								t37 = z80_read8(de_2) & ~0xFu;
								a_2 = (t37 >> 1) | ((uint32_t)t37 << 7);
								a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
								a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
								if (t37 == 0u)
								{
									z80_block(4);
									a_2++;
								}
								z80_block(57);
								CHANNEL(channel_2)->unk_3A = a_2;
								a_2 = z80_read8(de_2) & 3u;
								bc = (bc & 0xFFu) | 0x1B00u;
								sound_1193(bc, hl, a_2);
								z80_block(24);
								de_2++;
								a_2 = z80_read8(de_2);
								if (a_2 != 0u)
								{
									z80_cycles(5);
									z80_block(29);
									CHANNEL(channel_2)->unk_14 = a_2;
								}
								else
								{
									z80_block(4);
									a_2++;
									z80_block(29);
									CHANNEL(channel_2)->unk_14 = a_2;
								}
							}
							z80_block(6);
							de_2++;
							continue;
						case 0x001840u:
							z80_block(24);
							de_2++;
							a_2 = z80_read8(de_2);
							if (a_2 != 0u)
							{
								z80_cycles(5);
								z80_block(29);
								CHANNEL(channel_2)->unk_14 = a_2;
							}
							else
							{
								z80_block(4);
								a_2++;
								z80_block(29);
								CHANNEL(channel_2)->unk_14 = a_2;
							}
							z80_block(6);
							de_2++;
							continue;
						case 0x00184Cu:
							z80_block(50);
							de_2++;
							AT8(CHANNEL(channel_2)->unk_1D, 1) = 0u - z80_read8(de_2);
							z80_block(6);
							de_2++;
							continue;
						case 0x001856u:
							z80_block(108);
							de_2++;
							a_2 = z80_read8(de_2) & 0x30u;
							a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
							a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
							a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
							c = SOUND_ROM8(octave_steps_ADDRESS + (((uint32_t)count << 8) | (uint8_t)((a_2 >> 1) | ((uint32_t)a_2 << 7))));
							a_2 = z80_read8(de_2);
							b = a_2;
							a_2 = (a_2 & 0xFu) + c;
							if (b >> 7)
							{
								z80_block(8);
								a_2 = 0u - a_2;
							}
							z80_block(18);
							if (((b >> 6) & 1u) != 0u)
							{
								z80_block(23);
								unk_F680 = a_2;
								z80_block(6);
								de_2++;
								continue;
							}
							z80_block(29);
							CHANNEL(channel_2)->unk_17 = a_2;
							z80_block(6);
							de_2++;
							continue;
						case 0x001881u:
							z80_block(42);
							de_2++;
							a_2 = z80_read8(de_2);
							c = a_2;
							a_2 &= 0x7Fu;
							if (c >> 7 == 0u)
							{
								z80_block(48);
								CHANNEL(channel_2)->unk_19 = a_2;
								CHANNEL(channel_2)->unk_1A = count;
							}
							else
							{
								z80_block(12);
								count--;
								a_2 = 0u - a_2;
								z80_block(48);
								CHANNEL(channel_2)->unk_19 = a_2;
								CHANNEL(channel_2)->unk_1A = count;
							}
							z80_block(6);
							de_2++;
							continue;
						case 0x001897u:
							z80_block(33);
							if (CHANNEL(channel_2)->unk_2E != 0u)
							{
								z80_block(33);
								t38 = CHANNEL(channel_2)->unk_2E;
								CHANNEL(channel_2)->unk_2E = t38 - 1u;
								if (t38 == 1u)
								{
									z80_block(90);
									AT8(CHANNEL(channel_2)->unk_26, 1) = 0u;
									CHANNEL(channel_2)->unk_18 = 0u;
									CHANNEL(channel_2)->unk_2E = 0u;
									CHANNEL(channel_2)->unk_02 |= 8u;
									z80_block(6);
									de_2++;
									continue;
								}
								z80_block(90);
								CHANNEL(channel_2)->unk_18 += CHANNEL(channel_2)->unk_3E;
								t39 = CHANNEL(channel_2)->unk_41;
								CHANNEL(channel_2)->unk_41 = t39 - 1u;
								if (t39 != 1u)
								{
									z80_block(48);
									de_2 = (CHANNEL(channel_2)->unk_42 | ((uint32_t)CHANNEL(channel_2)->unk_43 << 8u));
								}
								else
								{
									z80_block(118);
									CHANNEL(channel_2)->unk_02 |= 8u;
									CHANNEL(channel_2)->unk_41 = CHANNEL(channel_2)->unk_40;
									AT8(CHANNEL(channel_2)->unk_26, 1) += CHANNEL(channel_2)->unk_3F;
									z80_block(48);
									de_2 = (CHANNEL(channel_2)->unk_42 | ((uint32_t)CHANNEL(channel_2)->unk_43 << 8u));
								}
								z80_block(6);
								de_2++;
								continue;
							}
							z80_block(74);
							de_2++;
							CHANNEL(channel_2)->unk_2E = z80_read8(de_2);
							de_2++;
							a_2 = z80_read8(de_2);
							c = a_2;
							a_2 &= 0x7Fu;
							if (c >> 7)
							{
								z80_block(8);
								a_2 = 0u - a_2;
							}
							z80_block(61);
							CHANNEL(channel_2)->unk_3E = a_2;
							de_2++;
							a_2 = z80_read8(de_2);
							c = a_2;
							a_2 &= 0xFu;
							if (c >> 7 == 0u)
							{
								z80_block(8);
								a_2 = 0u - a_2;
							}
							z80_block(170);
							CHANNEL(channel_2)->unk_3F = a_2;
							a_2 = c & 0x70u;
							a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
							a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
							a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
							a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
							CHANNEL(channel_2)->unk_40 = a_2;
							CHANNEL(channel_2)->unk_41 = a_2;
							AS16(CHANNEL(channel_2)->unk_42) = de_2;
							AT8(CHANNEL(channel_2)->unk_26, 1) = 0u;
							CHANNEL(channel_2)->unk_18 = 0u;
							z80_block(6);
							de_2++;
							continue;
						case 0x001923u:
							z80_block(42);
							de_2++;
							a_2 = z80_read8(de_2);
							c = a_2;
							a_2 &= 0x7Fu;
							if (c >> 7)
							{
								z80_block(12);
								a_2 = 0u - a_2;
								count--;
							}
							z80_block(68);
							unk_F68F = a_2;
							unk_F690 = count;
							b = 0u;
							de_2++;
							a_2 = z80_read8(de_2);
							if (a_2 >> 7 == 0u)
							{
								z80_block(40);
								unk_F691 = a_2;
								unk_F692 = b;
							}
							else
							{
								z80_block(19);
								a_2 = 0u - (a_2 & 0x7Fu);
								b--;
								z80_block(40);
								unk_F691 = a_2;
								unk_F692 = b;
							}
							z80_block(6);
							de_2++;
							continue;
						case 0x00194Fu:
							z80_block(68);
							CHANNEL(channel_2)->unk_16 = SOUND_ROM8(octave_steps_ADDRESS + (((uint32_t)count << 8) | (a_2 & 0xFu)));
							z80_block(6);
							de_2++;
							continue;
						case 0x001965u:
							z80_block(65);
							t40 = ((uint32_t)count << 8) | c;
							b = (uint8_t)(bc_alt >> 8);
							bc_alt = t40;
							de_alt = de_2;
							hl_alt = hl;
							de_2 = FM_F800;
							hl = 0xF801u;
							c = unk_F683;
							a_2 = 8u;
							bc_2 = c;
							sound_1186(bc_2, de_2, hl, a_2);
							z80_block(47);
							a_2 = c - 0x20u;
							bc = CHANNEL(channel_2)->unk_08;
							sound_11A4(de_2, hl, &bc, &a_2);
							z80_block(43);
							a_2 += 0x10u;
							bc = CHANNEL(channel_2)->unk_09;
							sound_11A4(de_2, hl, &bc, &a_2);
							z80_block(43);
							a_2 -= 8u;
							bc = CHANNEL(channel_2)->unk_0A;
							sound_11A4(de_2, hl, &bc, &a_2);
							z80_block(43);
							a_2 += 0x10u;
							bc = CHANNEL(channel_2)->unk_0B;
							sound_11A4(de_2, hl, &bc, &a_2);
							c = (uint8_t)bc;
							z80_block(14);
							bc_alt = ((uint32_t)b << 8) | c;
							t41 = de_2;
							de_2 = de_alt;
							de_alt = t41;
							hl_alt = hl;
							z80_block(6);
							de_2++;
							continue;
						case 0x00199Au:
							z80_block(38);
							de_2 = z80_read16((uint16_t)(de_2 + 1u));
							z80_block(10);
							continue;
						case 0x0019A1u:
							z80_block(10);
							continue;
						case 0x0019A4u:
							z80_block(54);
							de_2++;
							if ((CHANNEL(channel_2)->unk_2F | CHANNEL(channel_2)->unk_30) != 0u)
							{
								z80_block(59);
								CHANNEL(channel_2)->unk_44++;
								if (z80_read8(de_2) == CHANNEL(channel_2)->unk_44)
								{
									z80_block(48);
									CHANNEL(channel_2)->unk_2F = count;
									CHANNEL(channel_2)->unk_30 = count;
									z80_block(6);
									de_2++;
									continue;
								}
								z80_block(48);
								de_2 = (CHANNEL(channel_2)->unk_2F | ((uint32_t)CHANNEL(channel_2)->unk_30 << 8u));
								continue;
							}
							z80_block(67);
							AS16(CHANNEL(channel_2)->unk_2F) = de_2;
							CHANNEL(channel_2)->unk_44 = count;
							continue;
						case 0x0019D6u:
							z80_block(54);
							de_2++;
							if ((CHANNEL(channel_2)->unk_31 | CHANNEL(channel_2)->unk_32) != 0u)
							{
								z80_block(59);
								CHANNEL(channel_2)->unk_45++;
								if (z80_read8(de_2) == CHANNEL(channel_2)->unk_45)
								{
									z80_block(48);
									CHANNEL(channel_2)->unk_31 = count;
									CHANNEL(channel_2)->unk_32 = count;
									z80_block(6);
									de_2++;
									continue;
								}
								z80_block(48);
								de_2 = (CHANNEL(channel_2)->unk_31 | ((uint32_t)CHANNEL(channel_2)->unk_32 << 8u));
								continue;
							}
							z80_block(67);
							AS16(CHANNEL(channel_2)->unk_31) = de_2;
							CHANNEL(channel_2)->unk_45 = count;
							continue;
						case 0x001A08u:
							z80_block(48);
							if ((CHANNEL(channel_2)->unk_33 | CHANNEL(channel_2)->unk_34) != 0u)
							{
								z80_block(86);
								de_2 = (CHANNEL(channel_2)->unk_33 | ((uint32_t)CHANNEL(channel_2)->unk_34 << 8u));
								CHANNEL(channel_2)->unk_33 = count;
								CHANNEL(channel_2)->unk_34 = count;
								continue;
							}
							z80_block(96);
							de_2++;
							a_alt = z80_read8(de_2);
							de_2++;
							a_2 = z80_read8(de_2);
							de_2++;
							AS16(CHANNEL(channel_2)->unk_33) = de_2;
							de_2 = (uint32_t)a_2 << 8;
							t42 = a_2;
							a_2 = a_alt;
							a_alt = t42;
							de_2 |= a_2;
							continue;
						case 0x001A32u:
							z80_block(48);
							if (((uint8_t)CHANNEL(channel_2)->unk_35 | (uint8_t)(CHANNEL(channel_2)->unk_35 >> 8u)) != 0u)
							{
								z80_block(86);
								de_2 = CHANNEL(channel_2)->unk_35;
								AS8(CHANNEL(channel_2)->unk_35) = count;
								AT8(CHANNEL(channel_2)->unk_35, 1) = count;
								continue;
							}
							z80_block(96);
							de_2++;
							a_alt = z80_read8(de_2);
							de_2++;
							a_2 = z80_read8(de_2);
							de_2++;
							CHANNEL(channel_2)->unk_35 = de_2;
							de_2 = (uint32_t)a_2 << 8;
							t43 = a_2;
							a_2 = a_alt;
							a_alt = t43;
							de_2 |= a_2;
							continue;
						case 0x001A5Cu:
							z80_block(59);
							a_2 = CHANNEL(channel_2)->unk_37 + 1u;
							CHANNEL(channel_2)->unk_37 = a_2;
							if (a_2 == 1u)
							{
								z80_block(48);
								AS16(CHANNEL(channel_2)->unk_46) = de_2;
								z80_block(6);
								de_2++;
								continue;
							}
							z80_block(18);
							if ((a_2 & 1u) == 0u)
							{
								z80_block(17);
								if (a_2 == 2u)
								{
									z80_block(6);
									de_2++;
									continue;
								}
								z80_block(48);
								de_2 = CHANNEL(channel_2)->unk_48;
								continue;
							}
							z80_block(30);
							de_2++;
							if (z80_read8(de_2) != 0xFEu)
							{
								z80_block(86);
								CHANNEL(channel_2)->unk_48 = de_2;
								de_2 = (CHANNEL(channel_2)->unk_46 | ((uint32_t)CHANNEL(channel_2)->unk_47 << 8u));
							}
							else
							{
								z80_block(25);
								CHANNEL(channel_2)->unk_37 = 0xFFu;
								de_2++;
								z80_block(86);
								CHANNEL(channel_2)->unk_48 = de_2;
								de_2 = (CHANNEL(channel_2)->unk_46 | ((uint32_t)CHANNEL(channel_2)->unk_47 << 8u));
							}
							z80_block(6);
							de_2++;
							continue;
						case 0x001A9Fu:
							z80_block(71);
							de_2 = FM_F800;
							hl = 0xF801u;
							c = unk_F683;
							a_2 = 8u;
							bc_2 = c;
							sound_1186(bc_2, de_2, hl, a_2);
							z80_block(85);
							CHANNEL(channel_2)->unk_01 = count;
							CHANNEL(channel_2)->unk_00 = count;
							a_2 = c - 0x20u;
							bc = CHANNEL(channel_2)->unk_08;
							sound_11A4(de_2, hl, &bc, &a_2);
							z80_block(43);
							a_2 += 0x10u;
							bc = CHANNEL(channel_2)->unk_09;
							sound_11A4(de_2, hl, &bc, &a_2);
							z80_block(43);
							a_2 -= 8u;
							bc = CHANNEL(channel_2)->unk_0A;
							sound_11A4(de_2, hl, &bc, &a_2);
							z80_block(36);
							a_2 += 0x10u;
							bc = CHANNEL(channel_2)->unk_0B;
							sound_11A4(de_2, hl, &bc, &a_2);
							return de_2;
						}
						break;
					}
					z80_block(127);
					channel = stack;
					stack = de_2;
					saved_a = a_2;
					CHANNEL(channel - 0x7u)->unk_07 = de_2 >> 8;
					CHANNEL(channel_2)->unk_06 = (uint8_t)de_2;
					de_2 = channel;
					b = 0xF8u;
					c = 0u;
					hl = 0xF801u;
					a_alt = 0u;
					a_2 = unk_F683 + 0x38u;
					bc = FM_F800;
					a_2 = sound_1223(bc, hl, a_2);
					z80_block(31);
					t44 = a_2;
					a_2 = a_alt;
					a_alt = t44;
					if (CHANNEL(channel_2)->unk_02 >> 7 == 0u)
					{
						z80_cycles(5);
						z80_block(24);
						a_2 -= 0x58u;
						bc = ((uint32_t)b << 8) | c;
						sound_1173(bc, hl, &de_2, &a_2);
						z80_block(24);
						a_2 += 0x10u;
						bc = ((uint32_t)b << 8) | c;
						sound_1173(bc, hl, &de_2, &a_2);
						z80_block(24);
						a_2 -= 8u;
						bc = ((uint32_t)b << 8) | c;
						sound_1173(bc, hl, &de_2, &a_2);
						z80_block(24);
						a_2 += 0x10u;
						bc = ((uint32_t)b << 8) | c;
						sound_1173(bc, hl, &de_2, &a_2);
					}
					else
					{
						z80_block(36);
						de_2 += 4u;
					}
					z80_block(54);
					hl = de_2;
					a_2 = saved_a;
					de_2 = stack;
					if (((CHANNEL(channel_2)->unk_02 >> 5) & 1u) == 0u)
					{
						z80_block(43);
						t45 = ((uint32_t)b << 8) | c;
						c = (uint8_t)bc_alt;
						bc_alt = t45;
						de_alt = de_2;
						hl_alt = hl;
						count = a_2;
						hl = 0u;
						de_2 = CHANNEL(channel_2)->unk_3D;
						for (;;)
						{
							z80_block(19);
							hl += de_2;
							count--;
							if (count == 0u)
								break;
							z80_cycles(5);
						}
						z80_block(30);
						if (((CHANNEL(channel_2)->unk_02 >> 6) & 1u) == 0u)
						{
							z80_block(19);
							CHANNEL(channel_2)->unk_05 = hl >> 8;
						}
						else
						{
							z80_block(68);
							CHANNEL(channel_2)->unk_02 &= 0xBFu;
							c = CHANNEL(channel_2)->unk_50;
							count = 0u;
							hl -= c;
							z80_block(19);
							CHANNEL(channel_2)->unk_05 = hl >> 8;
						}
					}
					else
					{
						z80_block(116);
						CHANNEL(channel_2)->unk_02 &= 0xDFu;
						CHANNEL(channel_2)->unk_02 |= 0x40u;
						a_2 = z80_read8(de_2) & 0xFu;
						c = a_2;
						a_2 = a_2 * 2u + c;
						CHANNEL(channel_2)->unk_50 = a_2;
						t46 = ((uint32_t)b << 8) | c;
						count = (uint8_t)(bc_alt >> 8);
						c = (uint8_t)bc_alt;
						bc_alt = t46;
						t47 = de_2;
						de_2 = de_alt;
						de_alt = t47;
						hl_alt = hl;
						hl = a_2;
					}
					z80_block(52);
					CHANNEL(channel_2)->unk_04 = (uint8_t)hl;
					a_2 = CHANNEL(channel_2)->unk_3C;
					if (a_2 != 0u)
					{
						z80_block(23);
						de_2 = hl;
						hl = ((uint32_t)count << 8) | count;
						count = 8u;
						c = (uint8_t)de_2;
						for (;;)
						{
							z80_block(30);
							carry = (de_2 >> 8) & 1u;
							de_2 = (de_2 & 0xFFu) | ((uint32_t)((de_2 >> 8) >> 1) << 8);
							de_2 = IN_PAGE(de_2, (uint8_t)(((uint8_t)de_2 >> 1) | (carry << 7)));
							t48 = a_2;
							a_2 = ((uint32_t)t48 << 1) | (t48 >> 7);
							if (t48 >> 7)
							{
								z80_block(11);
								hl += de_2;
							}
							z80_block(8);
							count--;
							if (count == 0u)
								break;
							z80_cycles(5);
						}
						z80_block(15);
						if (hl >> 8 != 0u)
							z80_cycles(5);
						else
						{
							z80_block(21);
							if ((uint8_t)hl < 2u)
							{
								z80_block(7);
								hl = IN_PAGE(hl, 2u);
							}
						}
					}
					z80_block(225);
					AS16(CHANNEL(channel_2)->unk_4A) = hl;
					bc_alt = ((uint32_t)count << 8) | c;
					t49 = de_2;
					de_2 = de_alt;
					de_alt = t49;
					t50 = hl;
					hl = hl_alt;
					hl_alt = t50;
					hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
					AT8(CHANNEL(channel_2)->unk_20, 1) = 0u;
					CHANNEL(channel_2)->unk_22 = 0u;
					z80_write8(hl, 0u);
					hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
					z80_write8(hl, 0u);
					hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
					z80_write8(hl, 0u);
					hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
					z80_write8(hl, 1u);
					hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
					z80_write8(hl, 1u);
					hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
					z80_write8(hl, 0xFFu);
					hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
					a_2 = z80_read8(hl);
					hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
					z80_write8(hl, a_2);
					hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
					a_2 = z80_read8(hl);
					hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
					z80_write8(hl, a_2);
					t51 = z80_read8(de_2) & ~0xFu;
					a_2 = t51;
					if (t51 == 0u)
					{
						z80_block(61);
						de_2 = FM_F800;
						hl = 0xF801u;
						a_2 = 8u;
						bc_2 = unk_F683;
						sound_1186(bc_2, de_2, hl, a_2);
						z80_block(10);
						return de_2;
					}
					z80_block(227);
					CHANNEL(channel_2)->unk_02 &= 0x7Fu;
					a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
					a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
					a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
					hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
					a_2 = ((a_2 >> 1) | ((uint32_t)a_2 << 7)) + z80_read8(hl);
					hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
					a_2 += z80_read8(hl);
					hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
					b = unk_F680 + (a_2 + z80_read8(hl));
					carry = b & 1u;
					b = b >> 1;
					a_2 = carry << 7;
					carry = b & 1u;
					b = b >> 1;
					c = (a_2 >> 1) | (carry << 7);
					hl++;
					de_3 = z80_read8(hl);
					hl++;
					t52 = de_3 | ((uint32_t)z80_read8(hl) << 8);
					t53 = hl;
					de_2 = t52 + (((uint32_t)b << 8) | c);
					hl = t53 + 1u;
					z80_write8(hl, (uint8_t)de_2);
					hl++;
					z80_write8(hl, de_2 >> 8);
					hl++;
					if (z80_read8(hl) != 0u)
					{
						z80_cycles(7);
						sound_1521(channel_2, &bc, &de_2, &hl);
						b = (uint8_t)(bc >> 8);
						c = (uint8_t)bc;
					}
					z80_block(27);
					hl++;
					a_2 = z80_read8(hl);
					if (a_2 != 0u)
					{
						z80_cycles(7);
						bc = ((uint32_t)b << 8) | c;
						sound_15BC(bc, channel_2, a_2, &de_2, &hl);
					}
					z80_block(244);
					hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
					z80_write8(hl, (uint8_t)de_2);
					hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
					z80_write8(hl, de_2 >> 8);
					hl++;
					c = z80_read8(hl);
					hl++;
					b = z80_read8(hl);
					t54 = de_2;
					t55 = hl;
					de_2 = t54 + (((uint32_t)b << 8) | c);
					hl = t55 + 1u;
					z80_write8(hl, (uint8_t)de_2);
					hl++;
					z80_write8(hl, de_2 >> 8);
					stack = de_2;
					bc_alt = ((uint32_t)b << 8) | c;
					de_alt = de_2;
					hl_alt = hl;
					hl = stack * 2u * 2u;
					a_2 = unk_F683 + 0x28u;
					b = (uint8_t)hl;
					de_2 = FM_F800;
					c = rom_161C[hl >> 8];
					hl = 0xF801u;
					bc_2 = c;
					sound_1186(bc_2, de_2, hl, a_2);
					z80_block(28);
					a_2 += 8u;
					bc_2 = b;
					sound_1186(bc_2, de_2, hl, a_2);
					z80_block(61);
					a_2 = CHANNEL(channel_2)->unk_02;
					b = a_2;
					c = a_2 & 0xCu;
					t56 = unk_F694 | c;
					a_2 = t56;
					if (t56 != 0u)
					{
						z80_cycles(7);
						bc = ((uint32_t)b << 8) | c;
						sound_1AD6(channel_2, a_2, &bc, &de_2, &hl);
						b = (uint8_t)(bc >> 8);
					}
					z80_block(86);
					CHANNEL(channel_2)->unk_02 = b & ~0xCu;
					a_2 = unk_F683 - 0x20u;
					bc_2 = CHANNEL(channel_2)->unk_08;
					sound_1186(bc_2, de_2, hl, a_2);
					z80_block(43);
					a_2 += 0x10u;
					bc_2 = CHANNEL(channel_2)->unk_09;
					sound_1186(bc_2, de_2, hl, a_2);
					z80_block(43);
					a_2 -= 8u;
					bc_2 = CHANNEL(channel_2)->unk_0A;
					sound_1186(bc_2, de_2, hl, a_2);
					z80_block(43);
					a_2 += 0x10u;
					bc_2 = CHANNEL(channel_2)->unk_0B;
					sound_1186(bc_2, de_2, hl, a_2);
					z80_block(35);
					c = (a_2 + 8u) | 0x78u;
					a_2 = 8u;
					bc_2 = c;
					sound_1186(bc_2, de_2, hl, a_2);
					return de_2;
				}
			}
			do
			{
				if (!L_001CA4)
				{
					L_001CCB = false;
					z80_block(92);
					channel = stack;
					CHANNEL(channel - 0x7u)->unk_07 = de_2 >> 8;
					CHANNEL(channel_2)->unk_06 = (uint8_t)de_2;
					channel++;
					de_3 = CHANNEL(channel - 0x8u)->unk_08;
					channel++;
					t57 = de_3 | ((uint32_t)CHANNEL(channel - 0x9u)->unk_09 << 8);
					t58 = channel;
					de_2 = t57 + a_2;
					channel = t58;
				}
				for (;;)
				{
					if (!L_001CA4)
					{
						z80_block(348);
						channel++;
						CHANNEL(channel - 0xAu)->unk_0A = 0u;
						channel++;
						CHANNEL(channel - 0xBu)->unk_0B = 0u;
						channel++;
						CHANNEL(channel - 0xCu)->unk_0C = 0u;
						channel++;
						CHANNEL(channel - 0xDu)->unk_0D = 1u;
						channel++;
						CHANNEL(channel - 0xEu)->unk_0E = 1u;
						channel++;
						CHANNEL(channel - 0xFu)->unk_0F = 1u;
						channel++;
						CHANNEL(channel - 0x10u)->unk_10 = 1u;
						channel++;
						CHANNEL(channel - 0x11u)->unk_11 = 0xFFu;
						channel++;
						a_2 = CHANNEL(channel - 0x12u)->unk_12;
						channel++;
						CHANNEL(channel - 0x13u)->unk_13 = a_2;
						channel++;
						a_2 = CHANNEL(channel - 0x14u)->unk_14;
						channel++;
						CHANNEL(channel - 0x15u)->unk_15 = a_2;
						channel++;
						c = CHANNEL(channel - 0x16u)->unk_16;
						channel++;
						t59 = de_2;
						t60 = channel;
						de_2 = t59 + (((uint32_t)CHANNEL(channel - 0x17u)->unk_17 << 8) | c);
						channel = t60 + 1u;
						c = CHANNEL(channel - 0x18u)->unk_18;
						channel++;
						b = CHANNEL(channel - 0x19u)->unk_19;
						t61 = de_2;
						t62 = channel;
						de_2 = t61 + (((uint32_t)b << 8) | c);
						channel = t62 + 1u;
						CHANNEL(channel - 0x1Au)->unk_1A = (uint8_t)de_2;
						channel++;
						CHANNEL(channel - 0x1Bu)->unk_1B = de_2 >> 8;
						channel += 2u;
						AS8(CHANNEL(channel - 0x1Du)->unk_1D) = 0u;
						channel++;
						AT8(CHANNEL(channel - 0x1Eu)->unk_1D, 1) = 0u;
						channel++;
						if (CHANNEL(channel - 0x1Fu)->unk_1F != 0u)
						{
							z80_cycles(7);
							bc = ((uint32_t)b << 8) | c;
							sound_1EC5(bc, channel_2, &de_2, &channel);
						}
						z80_block(72);
						channel++;
						c = (uint8_t)CHANNEL(channel - 0x20u)->unk_20;
						channel++;
						t63 = de_2;
						t64 = channel;
						de_2 = t63 + (((uint32_t)(uint8_t)(CHANNEL(channel - 0x21u)->unk_20 >> 8u) << 8) | c);
						channel = t64 + 1u;
						a_2 = CHANNEL(channel - 0x22u)->unk_22;
						if (a_2 != 0u)
						{
							z80_cycles(7);
							sound_1E9F(channel_2, a_2, &de_2, &channel);
						}
						z80_block(72);
						channel++;
						c = z80_read8(channel);
						channel++;
						b = z80_read8(channel);
						t65 = de_2;
						t66 = channel;
						de_2 = t65 + (((uint32_t)b << 8) | c);
						hl = t66 + 1u;
						a_2 = z80_read8(hl);
						if (a_2 != 0u)
						{
							z80_cycles(7);
							bc = ((uint32_t)b << 8) | c;
							sound_1F58(channel_2, a_2, &bc, &de_2, &hl);
							b = (uint8_t)(bc >> 8);
							c = (uint8_t)bc;
						}
						z80_block(63);
						hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
						z80_write8(hl, (uint8_t)de_2);
						hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
						z80_write8(hl, de_2 >> 8);
						stack = de_2;
						bc_alt = ((uint32_t)b << 8) | c;
						de_alt = de_2;
						hl_alt = hl + 2u;
						hl = stack;
						a_2 = (uint8_t)(hl >> 8);
						for (;;)
						{
							z80_block(17);
							if (a_2 < 0x18u)
								break;
							z80_block(17);
							a_2 -= 0x18u;
						}
						z80_block(168);
						hl = (hl & 0xFFu) | ((uint32_t)a_2 << 8);
						AS16(CHANNEL(channel_2)->unk_28) = hl;
						hl = hl * 2u * 2u;
						a_2 = unk_F683 + 0x28u;
						b = (uint8_t)hl;
						de_2 = FM_F800;
						c = key_codes[hl >> 8];
						hl = 0xF801u;
						bc_2 = c;
						sound_1186(bc_2, de_2, hl, a_2);
						z80_block(28);
						c = b;
						a_2 += 8u;
						bc_2 = c;
						sound_1186(bc_2, de_2, hl, a_2);
						z80_block(40);
						a_2 = CHANNEL(channel_2)->unk_02;
						b = a_2;
						t67 = a_2 & 0xCu;
						a_2 = t67;
						if (t67 != 0u)
						{
							z80_cycles(7);
							bc = ((uint32_t)b << 8) | c;
							sound_2477(channel_2, a_2, &bc, &de_2, &hl);
							b = (uint8_t)(bc >> 8);
						}
						z80_block(57);
						a_2 = b & ~0xCu;
						CHANNEL(channel_2)->unk_02 = a_2;
						if (CHANNEL(channel_2)->unk_02 >> 7 == 0u)
						{
							z80_cycles(5);
							z80_block(12);
							if ((a_2 & 0x20u) == 0u)
							{
								z80_cycles(6);
								return de_2;
							}
							z80_block(79);
							CHANNEL(channel_2)->unk_02 &= 0xDFu;
							a_2 = unk_F683 - 0x20u;
							bc_2 = CHANNEL(channel_2)->unk_40;
							sound_1186(bc_2, de_2, hl, a_2);
							z80_block(43);
							a_2 += 0x10u;
							bc_2 = CHANNEL(channel_2)->unk_41;
							sound_1186(bc_2, de_2, hl, a_2);
							z80_block(43);
							a_2 -= 8u;
							bc_2 = CHANNEL(channel_2)->unk_42;
							sound_1186(bc_2, de_2, hl, a_2);
							z80_block(43);
							a_2 += 0x10u;
							bc_2 = CHANNEL(channel_2)->unk_43;
							sound_1186(bc_2, de_2, hl, a_2);
							z80_block(35);
							c = (a_2 + 8u) | 0x78u;
							a_2 = 8u;
							bc_2 = c;
							sound_1186(bc_2, de_2, hl, a_2);
							return de_2;
						}
						z80_block(35);
						CHANNEL(channel_2)->unk_02 &= 0x7Fu;
						z80_block(79);
						CHANNEL(channel_2)->unk_02 &= 0xDFu;
						a_2 = unk_F683 - 0x20u;
						bc_2 = CHANNEL(channel_2)->unk_40;
						sound_1186(bc_2, de_2, hl, a_2);
						z80_block(43);
						a_2 += 0x10u;
						bc_2 = CHANNEL(channel_2)->unk_41;
						sound_1186(bc_2, de_2, hl, a_2);
						z80_block(43);
						a_2 -= 8u;
						bc_2 = CHANNEL(channel_2)->unk_42;
						sound_1186(bc_2, de_2, hl, a_2);
						z80_block(43);
						a_2 += 0x10u;
						bc_2 = CHANNEL(channel_2)->unk_43;
						sound_1186(bc_2, de_2, hl, a_2);
						z80_block(35);
						c = (a_2 + 8u) | 0x78u;
						a_2 = 8u;
						bc_2 = c;
						sound_1186(bc_2, de_2, hl, a_2);
						return de_2;
					}
					L_001CA4 = false;
					z80_block(17);
					if (a_2 >= 0x20u)
					{
						z80_block(50);
						c = a_2;
						a_2 &= ~0xFu;
						a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
						a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
						a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
						count = (a_2 >> 1) | ((uint32_t)a_2 << 7);
						c &= 0xFu;
						a_2 = 0u;
						for (;;)
						{
							z80_block(12);
							a_2 += c;
							count--;
							if (count == 0u)
								break;
							z80_cycles(5);
						}
						L_001CCB = true;
					}
					if (L_001CCB)
						break;
					z80_block(101);
					channel = stack;
					a_alt = a_2;
					de_2++;
					a_2 = z80_read8(de_2);
					CHANNEL(channel - 0x7u)->unk_07 = de_2 >> 8;
					CHANNEL(channel_2)->unk_06 = (uint8_t)de_2;
					de_2 = a_2;
					t68 = a_2;
					a_2 = a_alt;
					a_alt = t68;
					de_2 |= (uint32_t)a_2 << 8;
					channel++;
					CHANNEL(channel - 0x8u)->unk_08 = (uint8_t)de_2;
					channel++;
					CHANNEL(channel - 0x9u)->unk_09 = de_2 >> 8;
				}
			} while (L_001CCB);
		}
		L_0020A9 = false;
		z80_block(10);
		z80_block(23);
		CHANNEL(channel_2)->unk_02 |= 0x20u;
		L_002296 = true;
	}
}

void unreached_144b(uint8_t bc, uint16_t de, uint16_t hl, uint16_t ix)
{
	uint8_t a = 0;
	uint16_t bc_2 = 0;

	z80_block(47);
	a = bc - 0x20u;
	bc_2 = z80_read8((uint16_t)(ix + 8u));
	sound_11A4(de, hl, &bc_2, &a);
	z80_block(43);
	a += 0x10u;
	bc_2 = z80_read8((uint16_t)(ix + 9u));
	sound_11A4(de, hl, &bc_2, &a);
	z80_block(43);
	a -= 8u;
	bc_2 = z80_read8((uint16_t)(ix + 0xAu));
	sound_11A4(de, hl, &bc_2, &a);
	z80_block(36);
	a += 0x10u;
	bc_2 = z80_read8((uint16_t)(ix + 0xBu));
	sound_11A4(de, hl, &bc_2, &a);
}

void sound_1521(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl)
{
	uint16_t de = (uint16_t)*p_de;
	uint16_t hl = (uint16_t)*p_hl;
	uint8_t a = 0, b = 0, c = 0, count = 0;
	uint16_t bc = 0, de_2 = 0, hl_2 = 0;
	uint8_t t1 = 0, t2 = 0;
	uint16_t t3 = 0, t4 = 0, t5 = 0;

	z80_block(39);
	b = 0u;
	c = 0u;
	t1 = CHANNEL(channel)->unk_13;
	CHANNEL(channel)->unk_13 = t1 - 1u;
	if (t1 != 1u)
	{
		z80_cycles(6);
		bc = ((uint32_t)b << 8) | c;
	}
	else
	{
		z80_block(51);
		CHANNEL(channel)->unk_13++;
		t2 = CHANNEL(channel)->unk_10;
		CHANNEL(channel)->unk_10 = t2 - 1u;
		if (t2 == 1u)
		{
			z80_block(61);
			CHANNEL(channel)->unk_10 = CHANNEL(channel)->unk_4F;
			bc_alt = ((uint32_t)b << 8) | c;
			de_alt = de;
			hl_alt = hl;
			c = CHANNEL(channel)->unk_11;
			for (;;)
			{
				z80_block(4);
				c++;
				z80_block(56);
				b = 0u;
				hl_2 = (CHANNEL(channel)->unk_4D | ((uint32_t)CHANNEL(channel)->unk_4E << 8u)) + c;
				for (;;)
				{
					z80_block(24);
					a = z80_read8(hl_2);
					if (a == 0x80u)
						break;
					z80_block(10);
					if (a < 0x80u)
					{
						z80_block(56);
						CHANNEL(channel)->unk_11 = c;
						de_2 = ((uint32_t)b << 8) | a;
						hl_2 = 0u;
						count = CHANNEL(channel)->unk_4C;
						for (;;)
						{
							z80_block(19);
							hl_2 += de_2;
							count--;
							if (count == 0u)
								break;
							z80_cycles(5);
						}
						z80_block(59);
						AT16(CHANNEL(channel)->unk_20, 1) = hl_2;
						t3 = ((uint32_t)count << 8) | c;
						b = (uint8_t)(bc_alt >> 8);
						bc_alt = t3;
						t4 = de_2;
						de = de_alt;
						de_alt = t4;
						t5 = hl_2;
						hl = hl_alt;
						hl_alt = t5;
						bc = ((uint32_t)b << 8) | 1u;
						*p_bc = bc;
						*p_de = de;
						*p_hl = hl;
						return;
					}
					z80_block(17);
					if (a == 0xF0u)
					{
						z80_block(33);
						if (CHANNEL(channel)->unk_0C != 0u)
						{
							z80_block(53);
							CHANNEL(channel)->unk_0D++;
							hl_2++;
							if (0xFFu != z80_read8(hl_2))
							{
								z80_block(36);
								if (CHANNEL(channel)->unk_0D == z80_read8(hl_2))
								{
									z80_block(62);
									hl_2++;
									c += 2u;
									CHANNEL(channel)->unk_0C = 0u;
									CHANNEL(channel)->unk_0D = 0u;
									continue;
								}
							}
							z80_block(29);
							c = CHANNEL(channel)->unk_0C;
							z80_block(56);
							b = 0u;
							hl_2 = (CHANNEL(channel)->unk_4D | ((uint32_t)CHANNEL(channel)->unk_4E << 8u)) + c;
							continue;
						}
						z80_block(39);
						c++;
						CHANNEL(channel)->unk_0C = c;
						hl_2++;
						continue;
					}
					z80_block(10);
					if (a >= 0xF0u)
					{
						z80_block(17);
						if (a == 0xFFu)
						{
							z80_block(20);
							c--;
							hl_2--;
							continue;
						}
						z80_block(65);
						a &= 0xFu;
						CHANNEL(channel)->unk_4F = a;
						CHANNEL(channel)->unk_10 = a;
						c++;
						hl_2++;
						continue;
					}
					z80_block(19);
					a = 0u - (a & 0x7Fu);
					b--;
					z80_block(56);
					CHANNEL(channel)->unk_11 = c;
					de_2 = ((uint32_t)b << 8) | a;
					hl_2 = 0u;
					count = CHANNEL(channel)->unk_4C;
					for (;;)
					{
						z80_block(19);
						hl_2 += de_2;
						count--;
						if (count == 0u)
							break;
						z80_cycles(5);
					}
					z80_block(59);
					AT16(CHANNEL(channel)->unk_20, 1) = hl_2;
					t3 = ((uint32_t)count << 8) | c;
					b = (uint8_t)(bc_alt >> 8);
					bc_alt = t3;
					t4 = de_2;
					de = de_alt;
					de_alt = t4;
					t5 = hl_2;
					hl = hl_alt;
					hl_alt = t5;
					bc = ((uint32_t)b << 8) | 1u;
					*p_bc = bc;
					*p_de = de;
					*p_hl = hl;
					return;
				}
			}
		}
		z80_cycles(6);
		bc = ((uint32_t)b << 8) | c;
	}
	*p_bc = bc;
	*p_de = de;
	*p_hl = hl;
}

void sound_15BC(uint16_t bc, uint16_t channel, uint8_t a, uint16_t *p_de, uint16_t *p_hl)
{
	uint16_t de = (uint16_t)*p_de;
	uint16_t hl = (uint16_t)*p_hl;

	z80_block(19);
	CHANNEL(channel)->unk_51 = 1u;
	*p_de = de;
	*p_hl = hl;
	sound_15C0(channel, &bc, p_de, p_hl, &a);
}

void sound_15C0(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a)
{
	uint16_t bc = (uint16_t)*p_bc;
	uint16_t de = (uint16_t)*p_de;
	uint16_t hl = (uint16_t)*p_hl;
	uint8_t a = (uint8_t)*p_a;
	uint32_t carry = 0, carry_alt = 0;
	uint8_t a_2 = 0, bc_3 = 0;
	uint16_t bc_2 = 0, count = 0, de_2 = 0, hl_2 = 0;
	uint16_t stack = 0, saved_hl = 0;
	uint8_t t2 = 0, t7 = 0, t8 = 0, t9 = 0, t12 = 0, t14 = 0;
	uint16_t t1 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t10 = 0, t11 = 0, t13 = 0;

	z80_block(25);
	if ((CHANNEL(channel)->unk_51 & 1u) == 0u)
	{
		z80_cycles(6);
		return;
	}
	z80_block(96);
	stack = de;
	t1 = bc;
	bc_2 = bc_alt;
	bc_alt = t1;
	de_alt = de;
	hl_alt = hl;
	hl_2 = stack;
	de_2 = (CHANNEL(channel)->unk_1F | ((uint32_t)(CHANNEL(channel)->unk_20 & 0xFFu) << 8u));
	stack = de_2;
	a_alt = a;
	a_2 = (uint8_t)(hl_2 >> 8);
	t2 = de_2 >> 8;
	carry = a_2 < t2;
	if (a_2 == t2)
	{
		z80_block(18);
		a_2 = (uint8_t)hl_2;
		carry = a_2 < (uint8_t)de_2;
		if (a_2 == (uint8_t)de_2)
		{
			z80_block(47);
			CHANNEL(channel)->unk_51 &= ~1u;
			t3 = bc_2;
			bc_2 = bc_alt;
			bc_alt = t3;
			t4 = stack;
			de_2 = de_alt;
			de_alt = t4;
			t5 = hl_2;
			hl_2 = hl_alt;
			hl_alt = t5;
			*p_bc = bc_2;
			*p_de = de_2;
			*p_hl = hl_2;
			*p_a = a_2;
			return;
		}
		z80_block(10);
		if (a_2 < (uint8_t)de_2)
		{
			z80_block(4);
			t6 = de_2;
			de_2 = hl_2;
			hl_2 = t6;
		}
	}
	else
	{
		z80_block(10);
		if (a_2 < de_2 >> 8)
		{
			z80_block(4);
			t6 = de_2;
			de_2 = hl_2;
			hl_2 = t6;
		}
		else
			z80_block(10);
	}
	z80_block(44);
	t7 = a_2;
	a_2 = a_alt;
	a_alt = t7;
	carry_alt = carry;
	de_2 = hl_2 - de_2;
	hl_2 = 0u;
	count = (bc_2 & 0xFFu) | 0x800u;
	for (;;)
	{
		z80_block(30);
		carry = (de_2 >> 8) & 1u;
		de_2 = (de_2 & 0xFFu) | ((uint32_t)((de_2 >> 8) >> 1) << 8);
		de_2 = (de_2 & ~0xFFu) | (uint8_t)(((uint8_t)de_2 >> 1) | (carry << 7));
		t8 = a_2;
		a_2 = ((uint32_t)t8 << 1) | (t8 >> 7);
		if (t8 >> 7)
		{
			z80_block(11);
			hl_2 += de_2;
		}
		z80_block(8);
		count = (count & 0xFFu) | ((uint32_t)(uint8_t)((count >> 8) - 1u) << 8);
		if (count >> 8 == 0u)
			break;
		z80_cycles(5);
	}
	z80_block(18);
	t9 = hl_2 | (hl_2 >> 8);
	a_2 = t9;
	if (t9 == 0u)
	{
		z80_block(4);
		hl_2 = (hl_2 & ~0xFFu) | (uint8_t)(hl_2 + 1u);
	}
	z80_block(14);
	a_alt = a_2;
	carry = carry_alt;
	if (carry)
	{
		z80_block(33);
		de_2 = hl_2;
		hl_2 = 0u - de_2;
	}
	z80_block(84);
	saved_hl = hl_2;
	t10 = count;
	bc_3 = (uint8_t)bc_alt;
	bc_alt = t10;
	de_alt = de_2;
	t11 = hl_2;
	hl_2 = hl_alt;
	hl_alt = t11;
	t12 = bc_3;
	bc_2 = saved_hl;
	t13 = hl_2;
	de_2 = stack + bc_2;
	hl_2 = t13;
	t14 = a_alt;
	a_2 = t12;
	a_alt = t14;
	bc_2 = (bc_2 & ~0xFFu) | a_2;
	a_2++;
	*p_bc = bc_2;
	*p_de = de_2;
	*p_hl = hl_2;
	*p_a = a_2;
}

void sound_1AD6(uint16_t channel, uint8_t a, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl)
{
	uint16_t bc = (uint16_t)*p_bc;
	uint16_t de = (uint16_t)*p_de;
	uint16_t hl = (uint16_t)*p_hl;
	uint32_t carry = 0;
	uint8_t a_2 = 0, b = 0, bc_2 = 0, c = 0;
	uint16_t bc_3 = 0, de_2 = 0, hl_2 = 0;
	uint8_t t7 = 0, t8 = 0, t9 = 0, t10 = 0, t14 = 0, t15 = 0, t16 = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t11 = 0, t12 = 0, t13 = 0, t17 = 0, t18 = 0, t19 = 0;

	z80_block(107);
	a_alt = a;
	t1 = bc;
	b = (uint8_t)(bc_alt >> 8);
	bc_alt = t1;
	t2 = de;
	de_2 = de_alt;
	de_alt = t2;
	t3 = hl;
	hl_2 = hl_alt;
	hl_alt = t3;
	hl_2++;
	a_2 = z80_read8(hl_2);
	hl_2++;
	a_2 += z80_read8(hl_2);
	hl_2++;
	c = unk_F68F + (a_2 + z80_read8(hl_2));
	a_2 = unk_F696 + c;
	if (a_2 >> 7 != 0u)
	{
		z80_block(17);
		bc_3 = (bc & 0xFFu) | ((uint32_t)b << 8);
		bc_3 = sound_126A(bc_3, hl_2, a_2);
		z80_block(24);
		a_2 -= 8u;
		bc_3 = sound_126A(bc_3, hl_2, a_2);
		z80_block(24);
		a_2 -= 8u;
		bc_3 = sound_126A(bc_3, hl_2, a_2);
		z80_block(24);
		a_2 -= 8u;
		bc_3 = sound_126A(bc_3, hl_2, a_2);
		b = (uint8_t)(bc_3 >> 8);
		z80_block(14);
		t4 = ((uint32_t)b << 8) | c;
		b = (uint8_t)(bc_alt >> 8);
		c = (uint8_t)bc_alt;
		bc_alt = t4;
		t5 = de_2;
		de_2 = de_alt;
		de_alt = t5;
		t6 = hl_2;
		hl_2 = hl_alt;
		hl_alt = t6;
		bc_3 = ((uint32_t)b << 8) | c;
	}
	else
	{
		z80_block(135);
		a_alt = a_2;
		de_2 = hl_2 + 1u;
		a_2 = z80_read8(de_2) & 7u;
		b = carrier_masks[a_2];
		hl_2 = 0xF801u;
		t7 = a_2;
		a_2 = a_alt;
		a_alt = t7;
		c = a_2;
		a_2 = unk_F683 + 0x78u;
		if (((CHANNEL(channel)->unk_02 >> 2) & 1u) != 0u)
		{
			z80_block(17);
			bc_3 = ((uint32_t)b << 8) | c;
			sound_124B(hl_2, &bc_3, &de_2, &a_2);
			b = (uint8_t)(bc_3 >> 8);
			z80_block(28);
			t8 = a_2;
			a_2 = a_alt;
			a_alt = t8;
			a_2 -= 8u;
			bc_3 = ((uint32_t)b << 8) | c;
			sound_124B(hl_2, &bc_3, &de_2, &a_2);
			b = (uint8_t)(bc_3 >> 8);
			z80_block(28);
			t9 = a_2;
			a_2 = a_alt;
			a_alt = t9;
			a_2 -= 8u;
			bc_3 = ((uint32_t)b << 8) | c;
			sound_124B(hl_2, &bc_3, &de_2, &a_2);
			b = (uint8_t)(bc_3 >> 8);
			z80_block(28);
			t10 = a_2;
			a_2 = a_alt;
			a_alt = t10;
			a_2 -= 8u;
			bc_3 = ((uint32_t)b << 8) | c;
			sound_124B(hl_2, &bc_3, &de_2, &a_2);
			b = (uint8_t)(bc_3 >> 8);
			z80_block(14);
			t11 = ((uint32_t)b << 8) | c;
			b = (uint8_t)(bc_alt >> 8);
			c = (uint8_t)bc_alt;
			bc_alt = t11;
			t12 = de_2;
			de_2 = de_alt;
			de_alt = t12;
			t13 = hl_2;
			hl_2 = hl_alt;
			hl_alt = t13;
			bc_3 = ((uint32_t)b << 8) | c;
		}
		else
		{
			z80_block(17);
			bc_2 = c;
			sound_1231(bc_2, hl_2, &de_2, &a_2);
			z80_block(26);
			b = b >> 1;
			carry = b & 1u;
			b = b >> 1;
			if (carry)
			{
				z80_block(28);
				t14 = a_2;
				a_2 = a_alt;
				a_alt = t14;
				a_2 -= 8u;
				bc_2 = c;
				sound_1231(bc_2, hl_2, &de_2, &a_2);
				z80_block(18);
				carry = b & 1u;
				b = b >> 1;
				if (carry)
				{
					z80_block(28);
					t15 = a_2;
					a_2 = a_alt;
					a_alt = t15;
					a_2 -= 8u;
					bc_2 = c;
					sound_1231(bc_2, hl_2, &de_2, &a_2);
					z80_block(18);
					carry = b & 1u;
					b = b >> 1;
					if (carry)
					{
						z80_block(28);
						t16 = a_2;
						a_2 = a_alt;
						a_alt = t16;
						a_2 -= 8u;
						bc_2 = c;
						sound_1231(bc_2, hl_2, &de_2, &a_2);
					}
				}
			}
			z80_block(14);
			t17 = ((uint32_t)b << 8) | c;
			b = (uint8_t)(bc_alt >> 8);
			c = (uint8_t)bc_alt;
			bc_alt = t17;
			t18 = de_2;
			de_2 = de_alt;
			de_alt = t18;
			t19 = hl_2;
			hl_2 = hl_alt;
			hl_alt = t19;
			bc_3 = ((uint32_t)b << 8) | c;
		}
	}
	*p_bc = bc_3;
	*p_de = de_2;
	*p_hl = hl_2;
}

uint16_t sound_1B67(uint16_t bc, uint16_t de, uint16_t hl, uint16_t channel)
{
	uint8_t a = 0;
	uint16_t bc_2 = 0, de_2 = 0, hl_2 = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0;
	uint16_t t10 = 0;

	z80_block(189);
	CHANNEL(channel)->unk_02 |= 4u;
	de++;
	bc_alt = bc;
	de_alt = de;
	hl_alt = hl;
	bc_2 = z80_read8(de);
	hl_2 = bc_2 * 2u;
	hl_2 += 0x25BBu;
	bc_2 = SOUND_ROM16(hl_2);
	de_2 = FM_F800;
	hl_2 = 0xF801u;
	a = unk_F683 + 0x20u;
	a = sound_11C9(bc_2, de_2, hl_2, a);
	z80_block(58);
	t1 = a;
	a = a_alt & 0x3Fu;
	CHANNEL(channel)->unk_28 = a;
	t2 = a;
	a_alt = t2;
	a = t1 + 0x20u;
	sound_11E7(de_2, hl_2, &bc_2, &a);
	z80_block(47);
	CHANNEL(channel)->unk_2C = a;
	t3 = a;
	a = a_alt;
	a_alt = t3;
	a += 0x40u;
	sound_11B7(de_2, hl_2, &bc_2, &a);
	z80_block(24);
	a += 0x20u;
	sound_11B7(de_2, hl_2, &bc_2, &a);
	z80_block(24);
	a += 0x20u;
	sound_11E7(de_2, hl_2, &bc_2, &a);
	z80_block(47);
	CHANNEL(channel)->unk_08 = a;
	t4 = a;
	a = a_alt;
	a_alt = t4;
	a -= 0x70u;
	sound_11E7(de_2, hl_2, &bc_2, &a);
	z80_block(47);
	CHANNEL(channel)->unk_2A = a;
	t5 = a;
	a = a_alt;
	a_alt = t5;
	a += 0x40u;
	sound_11B7(de_2, hl_2, &bc_2, &a);
	z80_block(24);
	a += 0x20u;
	sound_11B7(de_2, hl_2, &bc_2, &a);
	z80_block(24);
	a += 0x20u;
	sound_11E7(de_2, hl_2, &bc_2, &a);
	z80_block(47);
	CHANNEL(channel)->unk_09 = a;
	t6 = a;
	a = a_alt;
	a_alt = t6;
	a += 0x78u;
	sound_11E7(de_2, hl_2, &bc_2, &a);
	z80_block(47);
	CHANNEL(channel)->unk_2B = a;
	t7 = a;
	a = a_alt;
	a_alt = t7;
	a += 0x40u;
	sound_11B7(de_2, hl_2, &bc_2, &a);
	z80_block(24);
	a += 0x20u;
	sound_11B7(de_2, hl_2, &bc_2, &a);
	z80_block(24);
	a += 0x20u;
	sound_11E7(de_2, hl_2, &bc_2, &a);
	z80_block(47);
	CHANNEL(channel)->unk_0A = a;
	t8 = a;
	a = a_alt;
	a_alt = t8;
	a -= 0x70u;
	sound_11E7(de_2, hl_2, &bc_2, &a);
	z80_block(47);
	CHANNEL(channel)->unk_29 = a;
	t9 = a;
	a = a_alt;
	a_alt = t9;
	a += 0x40u;
	sound_11B7(de_2, hl_2, &bc_2, &a);
	z80_block(24);
	a += 0x20u;
	sound_11B7(de_2, hl_2, &bc_2, &a);
	z80_block(24);
	a += 0x20u;
	sound_11E7(de_2, hl_2, &bc_2, &a);
	z80_block(33);
	CHANNEL(channel)->unk_0B = a;
	bc_alt = bc_2;
	t10 = de_2;
	de_2 = de_alt;
	de_alt = t10;
	hl_alt = hl_2;
	return de_2;
}

void sound_1E7F(uint16_t channel, uint16_t *p_de, uint16_t *p_hl)
{
	uint16_t de = (uint16_t)*p_de;
	uint16_t hl = (uint16_t)*p_hl;
	uint16_t de_2 = 0, hl_2 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0, t3 = 0;

	z80_block(28);
	t1 = CHANNEL(channel)->unk_0E;
	CHANNEL(channel)->unk_0E = t1 - 1u;
	if (t1 != 1u)
	{
		z80_cycles(6);
		return;
	}
	z80_block(181);
	CHANNEL(channel)->unk_0E = CHANNEL(channel)->unk_1C;
	de_alt = de;
	hl_alt = hl;
	de_2 = (CHANNEL(channel)->unk_4C | ((uint32_t)CHANNEL(channel)->unk_4D << 8u));
	hl_2 = CHANNEL(channel)->unk_1D + de_2;
	CHANNEL(channel)->unk_1D = hl_2;
	t2 = de_2;
	de_2 = de_alt;
	de_alt = t2;
	t3 = hl_2;
	hl_2 = hl_alt;
	hl_alt = t3;
	*p_de = de_2;
	*p_hl = hl_2;
}

void sound_1E9F(uint16_t channel, uint8_t a, uint16_t *p_de, uint16_t *p_hl)
{
	uint16_t de = (uint16_t)*p_de;
	uint16_t hl = (uint16_t)*p_hl;
	uint16_t bc = 0, de_2 = 0, hl_2 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0, t3 = 0;

	z80_block(28);
	t1 = CHANNEL(channel)->unk_0D;
	CHANNEL(channel)->unk_0D = t1 - 1u;
	if (t1 != 1u)
	{
		z80_cycles(6);
		return;
	}
	z80_block(203);
	CHANNEL(channel)->unk_0D = a;
	de_alt = de;
	hl_alt = hl;
	hl_2 = unk_F68B;
	bc = CHANNEL(channel)->unk_48;
	de_2 = (CHANNEL(channel)->unk_4A | ((uint32_t)CHANNEL(channel)->unk_4B << 8u));
	AS8(CHANNEL(channel)->unk_23) = (z80_read8(hl_2) & bc) | de_2;
	hl_2++;
	AT8(CHANNEL(channel)->unk_23, 1) = (z80_read8(hl_2) & (bc >> 8)) | (de_2 >> 8);
	bc_alt = bc;
	t2 = de_2;
	de_2 = de_alt;
	de_alt = t2;
	t3 = hl_2;
	hl_2 = hl_alt;
	hl_alt = t3;
	*p_de = de_2;
	*p_hl = hl_2;
}

void sound_1EC5(uint16_t bc, uint16_t channel, uint16_t *p_de, uint16_t *p_hl)
{
	uint16_t de = (uint16_t)*p_de;
	uint16_t hl = (uint16_t)*p_hl;
	uint8_t a = 0, b = 0, c = 0, count = 0;
	uint16_t de_2 = 0, hl_2 = 0;
	uint8_t t1 = 0, t2 = 0;
	uint16_t t3 = 0, t4 = 0;

	b = (uint8_t)(bc >> 8);
	c = (uint8_t)bc;
	z80_block(28);
	t1 = CHANNEL(channel)->unk_13;
	CHANNEL(channel)->unk_13 = t1 - 1u;
	if (t1 != 1u)
	{
		z80_cycles(6);
		return;
	}
	z80_block(51);
	CHANNEL(channel)->unk_13++;
	t2 = CHANNEL(channel)->unk_0F;
	CHANNEL(channel)->unk_0F = t2 - 1u;
	if (t2 != 1u)
	{
		z80_cycles(6);
		return;
	}
	z80_block(72);
	CHANNEL(channel)->unk_0F = CHANNEL(channel)->unk_44;
	bc_alt = ((uint32_t)b << 8) | c;
	de_alt = de;
	hl_alt = hl;
	b = 0u;
	c = CHANNEL(channel)->unk_11 + 1u;
	z80_block(49);
	hl_2 = (CHANNEL(channel)->unk_45 | ((uint32_t)CHANNEL(channel)->unk_46 << 8u)) + (((uint32_t)b << 8) | c);
	for (;;)
	{
		z80_block(24);
		a = z80_read8(hl_2);
		if (a == 0x80u)
		{
			z80_block(21);
			c++;
			a = z80_read8(hl_2);
			z80_block(19);
			a = 0u - (a & 0x7Fu);
			b--;
			break;
		}
		z80_block(10);
		if (a < 0x80u)
			break;
		z80_block(17);
		if (a == 0xF0u)
		{
			z80_block(33);
			if (CHANNEL(channel)->unk_0A != 0u)
			{
				z80_block(65);
				CHANNEL(channel)->unk_0B++;
				hl_2++;
				if (CHANNEL(channel)->unk_0B == z80_read8(hl_2))
				{
					z80_block(62);
					hl_2++;
					c += 2u;
					CHANNEL(channel)->unk_0A = b;
					CHANNEL(channel)->unk_0B = b;
					continue;
				}
				z80_block(29);
				c = CHANNEL(channel)->unk_0A;
				z80_block(49);
				hl_2 = (CHANNEL(channel)->unk_45 | ((uint32_t)CHANNEL(channel)->unk_46 << 8u)) + (((uint32_t)b << 8) | c);
				continue;
			}
			z80_block(39);
			c++;
			CHANNEL(channel)->unk_0A = c;
			hl_2++;
			continue;
		}
		z80_block(10);
		if (a >= 0xF0u)
		{
			z80_block(17);
			if (a == 0xFFu)
			{
				z80_block(20);
				c--;
				hl_2--;
				continue;
			}
			z80_block(65);
			a &= 0xFu;
			CHANNEL(channel)->unk_44 = a;
			CHANNEL(channel)->unk_0F = a;
			c++;
			hl_2++;
			continue;
		}
		z80_block(19);
		a = 0u - (a & 0x7Fu);
		b--;
		break;
	}
	z80_block(56);
	CHANNEL(channel)->unk_11 = c;
	de_2 = ((uint32_t)b << 8) | a;
	hl_2 = 0u;
	count = CHANNEL(channel)->unk_47;
	for (;;)
	{
		z80_block(19);
		hl_2 += de_2;
		count--;
		if (count == 0u)
			break;
		z80_cycles(5);
	}
	z80_block(52);
	CHANNEL(channel)->unk_20 = hl_2;
	bc_alt = ((uint32_t)count << 8) | c;
	t3 = de_2;
	de_2 = de_alt;
	de_alt = t3;
	t4 = hl_2;
	hl_2 = hl_alt;
	hl_alt = t4;
	*p_de = de_2;
	*p_hl = hl_2;
}

void sound_1F58(uint16_t channel, uint8_t a, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl)
{
	uint16_t bc = (uint16_t)*p_bc;
	uint16_t de = (uint16_t)*p_de;
	uint16_t hl = (uint16_t)*p_hl;

	z80_block(19);
	CHANNEL(channel)->unk_5D = 1u;
	*p_bc = bc;
	*p_de = de;
	*p_hl = hl;
	sound_1F5C(channel, a, p_bc, p_de, p_hl);
}

void sound_1F5C(uint16_t channel, uint8_t a, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl)
{
	uint16_t bc = (uint16_t)*p_bc;
	uint16_t de = (uint16_t)*p_de;
	uint16_t hl = (uint16_t)*p_hl;
	uint32_t carry = 0, carry_alt = 0;
	uint8_t a_2 = 0, bc_3 = 0;
	uint16_t bc_2 = 0, count = 0, de_2 = 0, hl_2 = 0;
	uint16_t stack = 0, saved_hl = 0;
	uint8_t t2 = 0, t7 = 0, t8 = 0, t9 = 0, t12 = 0, t14 = 0;
	uint16_t t1 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t10 = 0, t11 = 0, t13 = 0;

	z80_block(25);
	if ((CHANNEL(channel)->unk_5D & 1u) == 0u)
	{
		z80_cycles(6);
		return;
	}
	z80_block(96);
	stack = de;
	t1 = bc;
	bc_2 = bc_alt;
	bc_alt = t1;
	de_alt = de;
	hl_alt = hl;
	hl_2 = stack;
	de_2 = CHANNEL(channel)->unk_26;
	stack = de_2;
	a_alt = a;
	a_2 = (uint8_t)(hl_2 >> 8);
	t2 = de_2 >> 8;
	carry = a_2 < t2;
	if (a_2 == t2)
	{
		z80_block(18);
		a_2 = (uint8_t)hl_2;
		carry = a_2 < (uint8_t)de_2;
		if (a_2 == (uint8_t)de_2)
		{
			z80_block(47);
			CHANNEL(channel)->unk_5D &= ~1u;
			t3 = bc_2;
			bc_2 = bc_alt;
			bc_alt = t3;
			t4 = stack;
			de_2 = de_alt;
			de_alt = t4;
			t5 = hl_2;
			hl_2 = hl_alt;
			hl_alt = t5;
			*p_bc = bc_2;
			*p_de = de_2;
			*p_hl = hl_2;
			return;
		}
		z80_block(10);
		if (a_2 < (uint8_t)de_2)
		{
			z80_block(4);
			t6 = de_2;
			de_2 = hl_2;
			hl_2 = t6;
		}
	}
	else
	{
		z80_block(10);
		if (a_2 < de_2 >> 8)
		{
			z80_block(4);
			t6 = de_2;
			de_2 = hl_2;
			hl_2 = t6;
		}
		else
			z80_block(10);
	}
	z80_block(44);
	t7 = a_2;
	a_2 = a_alt;
	a_alt = t7;
	carry_alt = carry;
	de_2 = hl_2 - de_2;
	hl_2 = 0u;
	count = (bc_2 & 0xFFu) | 0x800u;
	for (;;)
	{
		z80_block(30);
		carry = (de_2 >> 8) & 1u;
		de_2 = (de_2 & 0xFFu) | ((uint32_t)(uint8_t)((int8_t)(de_2 >> 8) >> 1) << 8);
		de_2 = (de_2 & ~0xFFu) | (uint8_t)(((uint8_t)de_2 >> 1) | (carry << 7));
		t8 = a_2;
		a_2 = ((uint32_t)t8 << 1) | (t8 >> 7);
		if (t8 >> 7)
		{
			z80_block(11);
			hl_2 += de_2;
		}
		z80_block(8);
		count = (count & 0xFFu) | ((uint32_t)(uint8_t)((count >> 8) - 1u) << 8);
		if (count >> 8 == 0u)
			break;
		z80_cycles(5);
	}
	z80_block(18);
	t9 = hl_2 | (hl_2 >> 8);
	a_2 = t9;
	if (t9 == 0u)
	{
		z80_block(4);
		hl_2 = (hl_2 & ~0xFFu) | (uint8_t)(hl_2 + 1u);
	}
	z80_block(14);
	a_alt = a_2;
	carry = carry_alt;
	if (carry)
	{
		z80_block(33);
		de_2 = hl_2;
		hl_2 = 0u - de_2;
	}
	z80_block(84);
	saved_hl = hl_2;
	t10 = count;
	bc_3 = (uint8_t)bc_alt;
	bc_alt = t10;
	de_alt = de_2;
	t11 = hl_2;
	hl_2 = hl_alt;
	hl_alt = t11;
	t12 = bc_3;
	bc_2 = saved_hl;
	t13 = hl_2;
	de_2 = stack + bc_2;
	hl_2 = t13;
	t14 = a_alt;
	a_alt = t14;
	bc_2 = (bc_2 & ~0xFFu) | t12;
	*p_bc = bc_2;
	*p_de = de_2;
	*p_hl = hl_2;
}

void sound_2477(uint16_t channel, uint8_t a, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl)
{
	uint16_t bc = (uint16_t)*p_bc;
	uint16_t de = (uint16_t)*p_de;
	uint16_t hl = (uint16_t)*p_hl;
	uint32_t carry = 0;
	uint8_t a_2 = 0, b = 0, bc_2 = 0, c = 0;
	uint16_t bc_3 = 0, de_2 = 0, hl_2 = 0;
	uint8_t t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t19 = 0, t20 = 0, t21 = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t9 = 0, t10 = 0, t11 = 0, t16 = 0, t17 = 0, t18 = 0, t22 = 0, t23 = 0, t24 = 0;

	z80_block(41);
	a_alt = a;
	t1 = bc;
	b = (uint8_t)(bc_alt >> 8);
	c = (uint8_t)bc_alt;
	bc_alt = t1;
	t2 = de;
	de_2 = de_alt;
	de_alt = t2;
	t3 = hl;
	hl_2 = hl_alt;
	hl_alt = t3;
	hl_2++;
	a_2 = z80_read8(hl_2);
	hl_2++;
	if (a_2 != 0u)
	{
		z80_block(44);
		c = a_2;
		a_2 = z80_read8(hl_2);
		t4 = CHANNEL(channel)->unk_3F;
		CHANNEL(channel)->unk_3F = t4 - 1u;
		if (t4 == 1u)
		{
			z80_block(49);
			b = CHANNEL(channel)->unk_4E;
			CHANNEL(channel)->unk_3F = b;
			a_2 += c;
			z80_write8(hl_2, a_2);
		}
	}
	z80_block(45);
	hl_2++;
	a_2 += z80_read8(hl_2);
	hl_2++;
	a_alt = a_2;
	a_2 = z80_read8(hl_2);
	if (a_2 >> 7 == 0u)
	{
		z80_cycles(5);
		z80_block(11);
		t5 = a_2;
		a_2 = a_alt;
		a_alt = t5;
		a_2 += z80_read8(hl_2);
	}
	else
	{
		z80_block(18);
		t6 = a_2;
		a_2 = a_alt;
		a_alt = t6;
		t7 = z80_read8(hl_2);
		t8 = a_2;
		a_2 = t8 + t7;
		if ((uint8_t)(t8 + t7) < t8)
			z80_cycles(5);
		else
		{
			z80_block(16);
			a_2 = 0u;
		}
	}
	z80_block(31);
	hl_2++;
	a_2 += z80_read8(hl_2);
	if (a_2 >> 7 != 0u)
	{
		z80_block(17);
		bc_3 = (bc & 0xFFu) | ((uint32_t)b << 8);
		bc_3 = sound_126A(bc_3, hl_2, a_2);
		z80_block(24);
		a_2 -= 8u;
		bc_3 = sound_126A(bc_3, hl_2, a_2);
		z80_block(24);
		a_2 -= 8u;
		bc_3 = sound_126A(bc_3, hl_2, a_2);
		z80_block(24);
		a_2 -= 8u;
		bc_3 = sound_126A(bc_3, hl_2, a_2);
		b = (uint8_t)(bc_3 >> 8);
		z80_block(14);
		t9 = ((uint32_t)b << 8) | c;
		b = (uint8_t)(bc_alt >> 8);
		c = (uint8_t)bc_alt;
		bc_alt = t9;
		t10 = de_2;
		de_2 = de_alt;
		de_alt = t10;
		t11 = hl_2;
		hl_2 = hl_alt;
		hl_alt = t11;
		bc_3 = ((uint32_t)b << 8) | c;
	}
	else
	{
		z80_block(135);
		a_alt = a_2;
		de_2 = hl_2 + 1u;
		a_2 = z80_read8(de_2) & 7u;
		b = effect_carrier_masks[a_2];
		t12 = a_2;
		a_2 = a_alt;
		a_alt = t12;
		c = a_2;
		hl_2 = 0xF801u;
		a_2 = unk_F683 + 0x78u;
		if (((CHANNEL(channel)->unk_02 >> 2) & 1u) != 0u)
		{
			z80_block(17);
			bc_3 = ((uint32_t)b << 8) | c;
			sound_124B(hl_2, &bc_3, &de_2, &a_2);
			b = (uint8_t)(bc_3 >> 8);
			z80_block(28);
			t13 = a_2;
			a_2 = a_alt;
			a_alt = t13;
			a_2 -= 8u;
			bc_3 = ((uint32_t)b << 8) | c;
			sound_124B(hl_2, &bc_3, &de_2, &a_2);
			b = (uint8_t)(bc_3 >> 8);
			z80_block(28);
			t14 = a_2;
			a_2 = a_alt;
			a_alt = t14;
			a_2 -= 8u;
			bc_3 = ((uint32_t)b << 8) | c;
			sound_124B(hl_2, &bc_3, &de_2, &a_2);
			b = (uint8_t)(bc_3 >> 8);
			z80_block(28);
			t15 = a_2;
			a_2 = a_alt;
			a_alt = t15;
			a_2 -= 8u;
			bc_3 = ((uint32_t)b << 8) | c;
			sound_124B(hl_2, &bc_3, &de_2, &a_2);
			b = (uint8_t)(bc_3 >> 8);
			z80_block(14);
			t16 = ((uint32_t)b << 8) | c;
			b = (uint8_t)(bc_alt >> 8);
			c = (uint8_t)bc_alt;
			bc_alt = t16;
			t17 = de_2;
			de_2 = de_alt;
			de_alt = t17;
			t18 = hl_2;
			hl_2 = hl_alt;
			hl_alt = t18;
			bc_3 = ((uint32_t)b << 8) | c;
		}
		else
		{
			z80_block(17);
			bc_2 = c;
			sound_1231(bc_2, hl_2, &de_2, &a_2);
			z80_block(26);
			b = b >> 1;
			carry = b & 1u;
			b = b >> 1;
			if (carry)
			{
				z80_block(28);
				t19 = a_2;
				a_2 = a_alt;
				a_alt = t19;
				a_2 -= 8u;
				bc_2 = c;
				sound_1231(bc_2, hl_2, &de_2, &a_2);
				z80_block(18);
				carry = b & 1u;
				b = b >> 1;
				if (carry)
				{
					z80_block(28);
					t20 = a_2;
					a_2 = a_alt;
					a_alt = t20;
					a_2 -= 8u;
					bc_2 = c;
					sound_1231(bc_2, hl_2, &de_2, &a_2);
					z80_block(18);
					carry = b & 1u;
					b = b >> 1;
					if (carry)
					{
						z80_block(28);
						t21 = a_2;
						a_2 = a_alt;
						a_alt = t21;
						a_2 -= 8u;
						bc_2 = c;
						sound_1231(bc_2, hl_2, &de_2, &a_2);
					}
				}
			}
			z80_block(14);
			t22 = ((uint32_t)b << 8) | c;
			b = (uint8_t)(bc_alt >> 8);
			c = (uint8_t)bc_alt;
			bc_alt = t22;
			t23 = de_2;
			de_2 = de_alt;
			de_alt = t23;
			t24 = hl_2;
			hl_2 = hl_alt;
			hl_alt = t24;
			bc_3 = ((uint32_t)b << 8) | c;
		}
	}
	*p_bc = bc_3;
	*p_de = de_2;
	*p_hl = hl_2;
}

void sound_2523(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl)
{
	uint16_t bc = (uint16_t)*p_bc;
	uint16_t de = (uint16_t)*p_de;
	uint16_t hl = (uint16_t)*p_hl;
	uint8_t a = 0;
	uint16_t bc_2 = 0, de_2 = 0, hl_2 = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0;
	uint16_t t10 = 0, t11 = 0, t12 = 0;

	z80_block(153);
	CHANNEL(channel)->unk_02 |= 4u;
	de++;
	a = z80_read8(de);
	bc_alt = bc;
	de_alt = de;
	hl_alt = hl;
	hl_2 = effect_fm_voice_pointers_ADDRESS + (uint8_t)(((uint32_t)a << 1) | (a >> 7));
	bc_2 = SOUND_ROM16(hl_2);
	de_2 = FM_F800;
	hl_2 = 0xF801u;
	a = unk_F683 + 0x20u;
	a = sound_11B8(bc_2, de_2, hl_2, a);
	z80_block(58);
	t1 = a;
	a = a_alt & 0x3Fu;
	CHANNEL(channel)->unk_2F = a;
	t2 = a;
	a_alt = t2;
	a = t1 + 0x20u;
	sound_11E7(de_2, hl_2, &bc_2, &a);
	z80_block(47);
	CHANNEL(channel)->unk_33 = a;
	t3 = a;
	a = a_alt;
	a_alt = t3;
	a += 0x40u;
	sound_11B7(de_2, hl_2, &bc_2, &a);
	z80_block(24);
	a += 0x20u;
	sound_11B7(de_2, hl_2, &bc_2, &a);
	z80_block(24);
	a += 0x20u;
	sound_11E7(de_2, hl_2, &bc_2, &a);
	z80_block(47);
	CHANNEL(channel)->unk_40 = a;
	t4 = a;
	a = a_alt;
	a_alt = t4;
	a -= 0x70u;
	sound_11E7(de_2, hl_2, &bc_2, &a);
	z80_block(47);
	CHANNEL(channel)->unk_31 = a;
	t5 = a;
	a = a_alt;
	a_alt = t5;
	a += 0x40u;
	sound_11B7(de_2, hl_2, &bc_2, &a);
	z80_block(24);
	a += 0x20u;
	sound_11B7(de_2, hl_2, &bc_2, &a);
	z80_block(24);
	a += 0x20u;
	sound_11E7(de_2, hl_2, &bc_2, &a);
	z80_block(47);
	CHANNEL(channel)->unk_41 = a;
	t6 = a;
	a = a_alt;
	a_alt = t6;
	a += 0x78u;
	sound_11E7(de_2, hl_2, &bc_2, &a);
	z80_block(47);
	CHANNEL(channel)->unk_32 = a;
	t7 = a;
	a = a_alt;
	a_alt = t7;
	a += 0x40u;
	sound_11B7(de_2, hl_2, &bc_2, &a);
	z80_block(24);
	a += 0x20u;
	sound_11B7(de_2, hl_2, &bc_2, &a);
	z80_block(24);
	a += 0x20u;
	sound_11E7(de_2, hl_2, &bc_2, &a);
	z80_block(47);
	CHANNEL(channel)->unk_42 = a;
	t8 = a;
	a = a_alt;
	a_alt = t8;
	a -= 0x70u;
	sound_11E7(de_2, hl_2, &bc_2, &a);
	z80_block(47);
	CHANNEL(channel)->unk_30 = a;
	t9 = a;
	a = a_alt;
	a_alt = t9;
	a += 0x40u;
	sound_11B7(de_2, hl_2, &bc_2, &a);
	z80_block(24);
	a += 0x20u;
	sound_11B7(de_2, hl_2, &bc_2, &a);
	z80_block(24);
	a += 0x20u;
	sound_11E7(de_2, hl_2, &bc_2, &a);
	z80_block(33);
	CHANNEL(channel)->unk_43 = a;
	t10 = bc_2;
	bc_2 = bc_alt;
	bc_alt = t10;
	t11 = de_2;
	de_2 = de_alt;
	de_alt = t11;
	t12 = hl_2;
	hl_2 = hl_alt;
	hl_alt = t12;
	*p_bc = bc_2;
	*p_de = de_2;
	*p_hl = hl_2;
}

uint16_t sound_40BB(uint16_t de, uint16_t channel, uint16_t channel_2, uint16_t iy)
{
	bool L_0040F4 = false;
	uint32_t zero = 0, carry = 0;
	uint8_t a = 0, b = 0, c = 0, count = 0, de_3 = 0;
	uint16_t bc = 0, de_2 = 0, hl = 0;
	uint16_t saved_channel = 0;
	uint8_t t1 = 0, t5 = 0, t6 = 0, t9 = 0, t15 = 0, t16 = 0, t17 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0, t23 = 0, t24 = 0, t26 = 0, t27 = 0, t33 = 0, t34 = 0, t37 = 0, t40 = 0, t43 = 0, t47 = 0, t48 = 0, t49 = 0;
	uint16_t t2 = 0, t3 = 0, t4 = 0, t7 = 0, t8 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t18 = 0, t25 = 0, t28 = 0, t29 = 0, t30 = 0, t31 = 0, t32 = 0, t35 = 0, t36 = 0, t38 = 0, t39 = 0, t41 = 0, t42 = 0, t44 = 0, t45 = 0, t46 = 0, t50 = 0;
	uint32_t jump_target = 0;

	z80_block(16);
	if (CHANNEL(channel - 0x1u)->unk_01 == 0u)
	{
		z80_cycles(6);
		return de;
	}
	z80_block(28);
	channel++;
	if ((CHANNEL(channel - 0x2u)->unk_02 & 1u) != 0u)
		return sound_4D22(de, channel, channel_2, iy);
	z80_block(22);
	if (unk_F699 != 0u)
	{
		z80_cycles(6);
		return de;
	}
	z80_block(53);
	channel++;
	a = CHANNEL(channel - 0x3u)->unk_03;
	channel++;
	c = CHANNEL(channel - 0x4u)->unk_04;
	channel++;
	b = CHANNEL(channel - 0x5u)->unk_05;
	if (a != 0u)
	{
		z80_block(30);
		t1 = CHANNEL(channel_2)->unk_46;
		CHANNEL(channel_2)->unk_46 = t1 - 1u;
		if (t1 != 1u)
			z80_cycles(5);
		else
		{
			z80_block(25);
			CHANNEL(channel_2)->unk_46 = a;
			t2 = (((uint32_t)b << 8) | c) + 1u;
			b = (uint8_t)(t2 >> 8);
			c = (uint8_t)t2;
		}
	}
	z80_block(50);
	t3 = (((uint32_t)b << 8) | c) - 1u;
	count = (uint8_t)(t3 >> 8);
	c = (uint8_t)t3;
	CHANNEL(channel - 0x5u)->unk_05 = count;
	CHANNEL(channel_2)->unk_04 = c;
	if ((c | count) != 0u)
	{
		z80_block(25);
		if (CHANNEL(channel_2)->unk_02 >> 7 != 0u)
		{
			z80_cycles(6);
			return de;
		}
		z80_block(30);
		if (((CHANNEL(channel_2)->unk_02 >> 1) & 1u) != 0u)
		{
			z80_block(28);
			channel = channel - 1u - 1u - 1u;
			return sound_4E6C(de, channel, channel_2, iy);
		}
		z80_block(30);
		if (unk_F683 == 3u)
		{
			z80_block(22);
			if (CHANNEL(PCM_SOUND_CHANNEL)->unk_01 != 0u)
			{
				z80_cycles(6);
				return de;
			}
		}
		z80_block(100);
		t4 = (CHANNEL(channel_2)->unk_59 | ((uint32_t)CHANNEL(channel_2)->unk_5A << 8u)) - 1u;
		b = (uint8_t)(t4 >> 8);
		c = (uint8_t)t4;
		CHANNEL(channel_2)->unk_59 = c;
		CHANNEL(channel_2)->unk_5A = b;
		if ((b | c) == 0u)
		{
			z80_block(56);
			CHANNEL(channel_2)->unk_59++;
			t5 = CHANNEL(channel_2)->unk_12;
			CHANNEL(channel_2)->unk_12 = t5 - 1u;
			if (t5 == 1u)
			{
				z80_block(93);
				CHANNEL(channel_2)->unk_12 = (uint8_t)(CHANNEL(channel_2)->unk_5B >> 8u);
				a = CHANNEL(channel_2)->unk_2D + CHANNEL(channel_2)->unk_5D;
				if (a >= 0x80u)
				{
					z80_block(7);
					a = 0x7Fu;
				}
				z80_block(19);
				CHANNEL(channel_2)->unk_2D = a;
			}
		}
		z80_block(62);
		channel = IN_PAGE(channel, (uint8_t)(0x18u + channel));
		de_2 = z80_read8(channel);
		channel++;
		de_2 |= (uint32_t)z80_read8(channel) << 8;
		channel++;
		t6 = z80_read8(channel);
		a = t6;
		if (t6 != 0u)
		{
			z80_cycles(7);
			bc = ((uint32_t)b << 8) | c;
			sound_4525(channel_2, &bc, &de_2, &channel, &a);
			b = (uint8_t)(bc >> 8);
			c = (uint8_t)bc;
		}
		z80_block(45);
		channel = IN_PAGE(channel, (uint8_t)(channel + 1u));
		z80_write8(channel, (uint8_t)de_2);
		channel = IN_PAGE(channel, (uint8_t)(channel + 1u));
		z80_write8(channel, de_2 >> 8);
		channel++;
		if ((a | z80_read8(channel)) != 0u)
		{
			z80_cycles(7);
			bc = ((uint32_t)b << 8) | c;
			sound_4475(bc, channel_2, &de_2, &channel);
		}
		z80_block(140);
		channel++;
		c = z80_read8(channel);
		channel++;
		b = z80_read8(channel);
		t7 = de_2;
		t8 = channel;
		de_2 = t7 + (((uint32_t)b << 8) | c);
		hl = t8 + 1u;
		z80_write8(hl, (uint8_t)de_2);
		hl++;
		z80_write8(hl, de_2 >> 8);
		z80_write16(iy, de_2);
		hl++;
		a = z80_read8(hl);
		if (a >> 7 != 0u)
		{
			z80_cycles(7);
			bc = ((uint32_t)b << 8) | c;
			sound_43F8(channel_2, &bc, &de_2, &hl, &a);
		}
		z80_block(70);
		a_alt = a;
		hl++;
		a = z80_read8(hl);
		hl++;
		c = a + z80_read8(hl);
		t9 = (uint32_t)unk_F697 << 1;
		a = t9 + c;
		if ((uint8_t)(t9 + c) < t9 == 0u)
			z80_cycles(5);
		else
		{
			z80_block(7);
			a = 0x7Fu;
		}
		z80_block(186);
		hl++;
		de_3 = z80_read8(hl);
		hl++;
		t10 = de_3 | ((uint32_t)z80_read8(hl) << 8);
		t11 = hl;
		hl = t11 + 1u;
		t12 = t10 + a;
		t13 = hl;
		de_2 = t12 + z80_read8(hl);
		hl = t13 + 1u;
		t14 = de_2;
		de_2 = hl;
		c = unk_F691;
		b = unk_F692;
		hl = t14 + z80_read8(hl) + (((uint32_t)b << 8) | c);
		t15 = (hl & 0x80u) | (hl >> 8);
		a = t15;
		if (t15 != 0u)
		{
			z80_block(18);
			if ((hl >> 8) >> 7 == 0u)
			{
				z80_block(11);
				a = 0x7Fu;
				hl = IN_PAGE(hl, 0x7Fu);
			}
		}
		z80_block(18);
		t16 = a;
		a = a_alt;
		a_alt = t16;
		t17 = a;
		a = t17 - hl;
		if (t17 < (uint8_t)hl)
		{
			z80_block(4);
			a = 0u;
		}
		else
		{
			z80_block(17);
			if (a < 4u)
			{
				z80_block(4);
				a = 0u;
			}
		}
		z80_block(54);
		z80_write8((uint16_t)(iy + 7u), a);
		t18 = de_2;
		de_2 = hl;
		hl = t18 + 1u;
		a = z80_read8(hl);
		if (a >> 7 != 0u)
		{
			z80_cycles(7);
			bc = ((uint32_t)b << 8) | c;
			sound_4583(channel_2, &bc, &de_2, &hl, &a);
			b = (uint8_t)(bc >> 8);
			c = (uint8_t)bc;
		}
		z80_block(17);
		bc = ((uint32_t)b << 8) | c;
		sound_46CF(bc, a, &de_2, &hl);
		z80_block(46);
		if ((z80_read8(PCM_FA29) & unk_F684 & 0xFu) != 0u)
		{
			z80_cycles(6);
			return de_2;
		}
		z80_block(25);
		hl++;
		if (z80_read8(hl) < 2u)
		{
			z80_cycles(6);
			return de_2;
		}
		z80_block(207);
		hl = IN_PAGE(hl, (uint8_t)(6u + hl));
		z80_write8((uint16_t)(iy + 2u), z80_read8(hl));
		hl++;
		z80_write8((uint16_t)(iy + 3u), z80_read8(hl));
		hl++;
		z80_write8((uint16_t)(iy + 4u), z80_read8(hl));
		z80_write8((uint16_t)(iy + 5u), z80_read8((uint16_t)(hl + 1u)));
		a = unk_F684 & 0xFu;
		b = a;
		a = unk_F687 & ~a;
		z80_write8(PCM_FA28, a);
		c = a | b;
		do
		{
			z80_block(34);
		} while ((z80_read8(PCM_FA29) & 0xFu & b) != 0u);
		z80_block(40);
		a = c;
		unk_F687 = a;
		z80_write8(PCM_FA28, a);
		return de_2;
	}
	z80_block(37);
	channel++;
	de_2 = CHANNEL(channel - 0x6u)->unk_06;
	channel++;
	de_2 |= (uint32_t)CHANNEL(channel - 0x7u)->unk_07 << 8;
	saved_channel = channel;
	z80_block(6);
	de_2++;
	for (;;)
	{
		z80_block(24);
		a = z80_read8(de_2);
		if (a < 0xD0u)
		{
			z80_block(7);
			t19 = a & 0xFu;
			zero = t19 == 0u;
			a = t19;
			L_0040F4 = true;
		}
		if (L_0040F4)
			break;
		z80_block(82);
		c = (a + 0x30u) << 1;
		count = 0u;
		hl = track_commands_3_ADDRESS + c;
		a = z80_read8(de_2);
		jump_target = SOUND_ROM16(hl);
		switch (jump_target)
		{
		case 0x00480Eu:
			z80_block(79);
			c = SOUND_ROM8(pcm_volume_steps_ADDRESS + (((uint32_t)count << 8) | (z80_read8(de_2) & 0xFu)));
			a = CHANNEL(channel_2)->unk_43;
			if (a == 0u)
			{
				z80_block(4);
				a++;
			}
			z80_block(8);
			count = a;
			a = 0u;
			for (;;)
			{
				z80_block(12);
				a += c;
				count--;
				if (count == 0u)
					break;
				z80_cycles(5);
			}
			z80_block(36);
			CHANNEL(channel_2)->unk_29 = a & 0x7Fu;
			z80_block(6);
			de_2++;
			continue;
		case 0x004834u:
			z80_block(42);
			de_2++;
			CHANNEL(channel_2)->unk_43 = z80_read8(de_2);
			z80_block(6);
			de_2++;
			continue;
		case 0x00483Cu:
			break;
		case 0x004852u:
			z80_block(69);
			de_2++;
			a = z80_read8(de_2);
			CHANNEL(channel_2)->unk_2E = a;
			CHANNEL(channel_2)->unk_69 = a;
			if (a >> 7 == 0u)
			{
				z80_block(6);
				de_2++;
				continue;
			}
			z80_block(104);
			a &= 0x7Fu;
			c = ((uint32_t)a << 1) | (a >> 7);
			hl = pcm_shapes_62_ADDRESS + (((uint32_t)count << 8) | c);
			AS8(CHANNEL(channel_2)->unk_62) = SOUND_ROM8(hl);
			AT8(CHANNEL(channel_2)->unk_62, 1) = SOUND_ROM8(hl + 1u);
			z80_block(6);
			de_2++;
			continue;
		case 0x004873u:
			z80_block(42);
			de_2++;
			CHANNEL(channel_2)->unk_58 = z80_read8(de_2);
			z80_block(6);
			de_2++;
			continue;
		case 0x00487Bu:
			z80_block(79);
			de_2++;
			CHANNEL(channel_2)->unk_5D = z80_read8(de_2) & 0xFu;
			t20 = z80_read8(de_2) & ~0xFu;
			a = (t20 >> 1) | ((uint32_t)t20 << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			if (t20 == 0u)
			{
				z80_block(19);
				CHANNEL(channel_2)->unk_58 = a;
			}
			z80_block(29);
			AT8(CHANNEL(channel_2)->unk_5B, 1) = a;
			z80_block(6);
			de_2++;
			continue;
		case 0x004895u:
			z80_block(48);
			a = CHANNEL(channel_2)->unk_44;
			if (a == CHANNEL(channel_2)->unk_64)
			{
				z80_block(41);
				c = a;
				CHANNEL(channel_2)->unk_64 = a * 2u + c;
				z80_block(6);
				de_2++;
				continue;
			}
			z80_block(29);
			CHANNEL(channel_2)->unk_64 = a;
			z80_block(6);
			de_2++;
			continue;
		case 0x0048ADu:
			z80_block(33);
			CHANNEL(channel_2)->unk_02 |= 0x20u;
			z80_block(6);
			de_2++;
			continue;
		case 0x0048B4u:
			z80_block(33);
			if (CHANNEL(channel_2)->unk_45 != 0u)
			{
				z80_block(105);
				CHANNEL(channel_2)->unk_64 = CHANNEL(channel_2)->unk_45;
				CHANNEL(channel_2)->unk_45 = count;
				CHANNEL(channel_2)->unk_46 = count;
				CHANNEL(channel_2)->unk_03 = count;
				z80_block(6);
				de_2++;
				continue;
			}
			z80_block(57);
			a = CHANNEL(channel_2)->unk_64;
			c = a;
			CHANNEL(channel_2)->unk_45 = a;
			carry = a & 1u;
			a = a >> 1;
			if (carry == 0u)
				z80_cycles(5);
			else
			{
				z80_block(42);
				CHANNEL(channel_2)->unk_03 = c;
				c--;
				CHANNEL(channel_2)->unk_46 = c;
			}
			z80_block(29);
			CHANNEL(channel_2)->unk_64 = a;
			z80_block(6);
			de_2++;
			continue;
		case 0x0048E5u:
			z80_block(30);
			de_2++;
			t21 = z80_read8(de_2) & ~0xFu;
			a = t21;
			if (t21 != 0u)
			{
				z80_block(168);
				a = (a >> 1) | ((uint32_t)a << 7);
				a = (a >> 1) | ((uint32_t)a << 7);
				a = (a >> 1) | ((uint32_t)a << 7);
				CHANNEL(channel_2)->unk_18 = ((a >> 1) | ((uint32_t)a << 7)) - 1u;
				a = z80_read8(de_2) & 0xFu;
				CHANNEL(channel_2)->unk_44 = a;
				c = a;
				CHANNEL(channel_2)->unk_64 = a * 2u + c;
				de_2++;
				CHANNEL(channel_2)->unk_28 = z80_read8(de_2);
				CHANNEL(channel_2)->unk_02 |= 2u;
				z80_block(6);
				de_2++;
				continue;
			}
			z80_block(93);
			CHANNEL(channel_2)->unk_02 = a;
			a = z80_read8(de_2);
			CHANNEL(channel_2)->unk_44 = a;
			CHANNEL(channel_2)->unk_64 = a * 2u + a;
			bc = (uint32_t)count << 8;
			sound_4709(channel_2, &bc, &de_2);
			count = (uint8_t)(bc >> 8);
			c = (uint8_t)bc;
			z80_block(81);
			de_2++;
			CHANNEL(channel_2)->unk_28 = z80_read8(de_2) & 0x7Fu;
			de_2++;
			CHANNEL(channel_2)->unk_58 = z80_read8(de_2);
			z80_block(6);
			de_2++;
			continue;
		case 0x00492Bu:
			z80_block(50);
			de_2++;
			CHANNEL(channel_2)->unk_02 &= 0x7Fu;
			a = z80_read8(de_2);
			if (a == 0u)
			{
				z80_block(6);
				de_2++;
				continue;
			}
			z80_block(56);
			CHANNEL(channel_2)->unk_18 = a - 1u;
			CHANNEL(channel_2)->unk_02 |= 2u;
			z80_block(6);
			de_2++;
			continue;
		case 0x004940u:
			z80_block(73);
			de_2++;
			a = z80_read8(de_2);
			CHANNEL(channel_2)->unk_44 = a;
			c = a;
			CHANNEL(channel_2)->unk_64 = a * 2u + c;
			z80_block(6);
			de_2++;
			continue;
		case 0x00494Eu:
			z80_block(17);
			bc = (uint32_t)count << 8;
			sound_4709(channel_2, &bc, &de_2);
			count = (uint8_t)(bc >> 8);
			c = (uint8_t)bc;
			z80_block(10);
			z80_block(6);
			de_2++;
			continue;
		case 0x004954u:
			z80_block(49);
			de_2++;
			CHANNEL(channel_2)->unk_28 = z80_read8(de_2) & 0x7Fu;
			z80_block(6);
			de_2++;
			continue;
		case 0x00495Eu:
			z80_block(46);
			de_2++;
			a = z80_read8(de_2);
			CHANNEL(channel_2)->unk_22 = a;
			carry = 0u;
			if (a == 0u)
			{
				z80_block(6);
				de_2++;
				continue;
			}
			z80_block(133);
			hl = pcm_shapes_60_ADDRESS + (((uint32_t)count << 8) | (uint8_t)(((uint32_t)a << 1) | carry));
			c = SOUND_ROM8(hl);
			count = SOUND_ROM8(hl + 1u);
			AS8(CHANNEL(channel_2)->unk_60) = c;
			AT8(CHANNEL(channel_2)->unk_60, 1) = count;
			de_2++;
			t22 = z80_read8(de_2) & ~0xFu;
			a = (t22 >> 1) | ((uint32_t)t22 << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			if (t22 != 0u)
			{
				z80_block(27);
				count = a;
				c = CHANNEL(channel_2)->unk_64;
				a = 0u;
				for (;;)
				{
					z80_block(12);
					a += c;
					count--;
					if (count == 0u)
						break;
					z80_cycles(5);
				}
			}
			z80_block(66);
			CHANNEL(channel_2)->unk_16 = a;
			a = z80_read8(de_2) & 0xFu;
			CHANNEL(channel_2)->unk_4A = a;
			if (a != 0u)
			{
				z80_block(6);
				de_2++;
				continue;
			}
			z80_block(33);
			CHANNEL(channel_2)->unk_4A++;
			z80_block(6);
			de_2++;
			continue;
		case 0x00499Cu:
			z80_block(27);
			de_2++;
			a = z80_read8(de_2);
			if (a == 0u)
			{
				z80_block(48);
				AT8(CHANNEL(channel_2)->unk_26, 1) = CHANNEL(channel_2)->unk_67;
				z80_block(6);
				de_2++;
				continue;
			}
			z80_block(165);
			a |= 0x80u;
			CHANNEL(channel_2)->unk_67 = (uint8_t)(CHANNEL(channel_2)->unk_26 >> 8u);
			AT8(CHANNEL(channel_2)->unk_26, 1) = a;
			c = (uint32_t)a << 1;
			hl = pcm_shapes_5e_ADDRESS + (((uint32_t)count << 8) | c);
			AS8(CHANNEL(channel_2)->unk_5E) = SOUND_ROM8(hl);
			AT8(CHANNEL(channel_2)->unk_5E, 1) = SOUND_ROM8(hl + 1u);
			z80_block(6);
			de_2++;
			continue;
		case 0x0049C9u:
			z80_block(42);
			de_2++;
			CHANNEL(channel_2)->unk_1F = z80_read8(de_2);
			z80_block(6);
			de_2++;
			continue;
		case 0x0049D1u:
			z80_block(52);
			de_2++;
			a = z80_read8(de_2);
			hl = a;
			a &= 0x30u;
			a = (a >> 1) | ((uint32_t)a << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			count = ((a >> 1) | ((uint32_t)a << 7)) + 1u;
			a = 0u;
			for (;;)
			{
				z80_block(15);
				a += 0xCu;
				count--;
				if (count == 0u)
					break;
				z80_cycles(5);
			}
			z80_block(47);
			hl |= (uint32_t)(uint8_t)(a - 0xCu) << 8;
			a = (z80_read8(de_2) & 0xFu) + (hl >> 8);
			if ((uint8_t)hl >> 7)
			{
				z80_block(8);
				a = 0u - a;
			}
			z80_block(18);
			if ((((uint8_t)hl >> 6) & 1u) != 0u)
			{
				z80_block(23);
				unk_F680 = a;
				z80_block(6);
				de_2++;
				continue;
			}
			z80_block(29);
			CHANNEL(channel_2)->unk_19 = a;
			z80_block(6);
			de_2++;
			continue;
		case 0x004A00u:
			z80_block(42);
			de_2++;
			a = z80_read8(de_2);
			c = a;
			a &= 0x7Fu;
			if (c >> 7)
			{
				z80_block(16);
				count--;
				c = 0u - a;
			}
			z80_block(48);
			CHANNEL(channel_2)->unk_1B = c;
			CHANNEL(channel_2)->unk_1C = count;
			z80_block(6);
			de_2++;
			continue;
		case 0x004A17u:
			z80_block(33);
			if (CHANNEL(channel_2)->unk_42 != 0u)
			{
				z80_block(33);
				t23 = CHANNEL(channel_2)->unk_42;
				CHANNEL(channel_2)->unk_42 = t23 - 1u;
				if (t23 == 1u)
				{
					z80_block(76);
					CHANNEL(channel_2)->unk_2A = 0u;
					CHANNEL(channel_2)->unk_2B = 0u;
					CHANNEL(channel_2)->unk_1A = 0u;
					CHANNEL(channel_2)->unk_42 = 0u;
					z80_block(10);
					z80_block(6);
					de_2++;
					continue;
				}
				z80_block(90);
				CHANNEL(channel_2)->unk_1A += CHANNEL(channel_2)->unk_51;
				t24 = CHANNEL(channel_2)->unk_56;
				CHANNEL(channel_2)->unk_56 = t24 - 1u;
				if (t24 == 1u)
				{
					z80_block(171);
					CHANNEL(channel_2)->unk_56 = CHANNEL(channel_2)->unk_57;
					bc_alt = ((uint32_t)count << 8) | c;
					c = CHANNEL(channel_2)->unk_2A;
					b = CHANNEL(channel_2)->unk_2B;
					hl = CHANNEL(channel_2)->unk_52 + (((uint32_t)b << 8) | c);
					AS16(CHANNEL(channel_2)->unk_2A) = hl;
					t25 = ((uint32_t)b << 8) | c;
					count = (uint8_t)(bc_alt >> 8);
					c = (uint8_t)bc_alt;
					bc_alt = t25;
					hl_alt = hl;
				}
				z80_block(48);
				de_2 = CHANNEL(channel_2)->unk_54;
				z80_block(6);
				de_2++;
				continue;
			}
			z80_block(74);
			de_2++;
			CHANNEL(channel_2)->unk_42 = z80_read8(de_2);
			de_2++;
			a = z80_read8(de_2);
			c = a;
			a &= 0x7Fu;
			if (c >> 7)
			{
				z80_block(8);
				a = 0u - a;
			}
			z80_block(61);
			CHANNEL(channel_2)->unk_51 = a;
			de_2++;
			a = z80_read8(de_2);
			c = a;
			a &= 0xFu;
			if (c >> 7 == 0u)
			{
				z80_block(12);
				a = 0u - a;
				count--;
			}
			z80_block(208);
			AT8(CHANNEL(channel_2)->unk_52, 1) = count;
			AS8(CHANNEL(channel_2)->unk_52) = a;
			a = (c >> 1) | ((uint32_t)c << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			a = ((a >> 1) | ((uint32_t)a << 7)) & 7u;
			CHANNEL(channel_2)->unk_57 = a;
			CHANNEL(channel_2)->unk_56 = a;
			CHANNEL(channel_2)->unk_54 = de_2;
			CHANNEL(channel_2)->unk_2A = 0u;
			CHANNEL(channel_2)->unk_2B = 0u;
			CHANNEL(channel_2)->unk_1A = 0u;
			z80_block(6);
			de_2++;
			continue;
		case 0x004AB0u:
			z80_block(10);
			z80_block(6);
			de_2++;
			continue;
		case 0x004AB3u:
			z80_block(49);
			b = 0u;
			de_2++;
			a = z80_read8(de_2);
			c = a;
			a &= 0x7Fu;
			if (c >> 7)
			{
				z80_block(12);
				a = 0u - a;
				b--;
			}
			z80_block(68);
			unk_F68F = a;
			unk_F690 = b;
			count = 0u;
			de_2++;
			a = z80_read8(de_2);
			if (a >> 7)
			{
				z80_block(19);
				a = 0u - (a & 0x7Fu);
				count--;
			}
			z80_block(40);
			unk_F691 = a;
			unk_F692 = count;
			z80_block(6);
			de_2++;
			continue;
		case 0x004AE1u:
			z80_block(41);
			a = (a & 0xFu) - 1u;
			if (((CHANNEL(channel_2)->unk_02 >> 1) & 1u) == 0u)
			{
				z80_block(23);
				count = a + 2u;
				c = 0xCu;
				a = 0u;
				for (;;)
				{
					z80_block(12);
					a += c;
					count--;
					if (count == 0u)
						break;
					z80_cycles(5);
				}
				z80_block(4);
				a -= c;
			}
			z80_block(29);
			CHANNEL(channel_2)->unk_18 = a;
			z80_block(6);
			de_2++;
			continue;
		case 0x004AFBu:
			z80_block(52);
			de_2++;
			a_alt = z80_read8(de_2);
			a = z80_read8((uint16_t)(de_2 + 1u));
			de_2 = (uint32_t)a << 8;
			t26 = a;
			a = a_alt;
			a_alt = t26;
			de_2 |= a;
			continue;
		case 0x004B06u:
			z80_block(48);
			if ((CHANNEL(channel_2)->unk_39 | CHANNEL(channel_2)->unk_3A) == 0u)
			{
				z80_block(67);
				AS16(CHANNEL(channel_2)->unk_39) = de_2;
				CHANNEL(channel_2)->unk_4B = 0u;
				z80_block(6);
				de_2++;
				continue;
			}
			z80_block(65);
			de_2++;
			a = z80_read8(de_2);
			CHANNEL(channel_2)->unk_4B++;
			if (a == CHANNEL(channel_2)->unk_4B)
			{
				z80_block(48);
				CHANNEL(channel_2)->unk_39 = 0u;
				CHANNEL(channel_2)->unk_3A = 0u;
				z80_block(6);
				de_2++;
				continue;
			}
			z80_block(48);
			de_2 = (CHANNEL(channel_2)->unk_39 | ((uint32_t)CHANNEL(channel_2)->unk_3A << 8u));
			z80_block(6);
			de_2++;
			continue;
		case 0x004B3Bu:
			z80_block(48);
			if ((CHANNEL(channel_2)->unk_3B | CHANNEL(channel_2)->unk_3C) == 0u)
			{
				z80_block(67);
				AS16(CHANNEL(channel_2)->unk_3B) = de_2;
				CHANNEL(channel_2)->unk_4C = 0u;
				z80_block(6);
				de_2++;
				continue;
			}
			z80_block(65);
			de_2++;
			a = z80_read8(de_2);
			CHANNEL(channel_2)->unk_4C++;
			if (a == CHANNEL(channel_2)->unk_4C)
			{
				z80_block(48);
				CHANNEL(channel_2)->unk_3B = 0u;
				CHANNEL(channel_2)->unk_3C = 0u;
				z80_block(6);
				de_2++;
				continue;
			}
			z80_block(48);
			de_2 = (CHANNEL(channel_2)->unk_3B | ((uint32_t)CHANNEL(channel_2)->unk_3C << 8u));
			z80_block(6);
			de_2++;
			continue;
		case 0x004B70u:
			z80_block(48);
			if ((CHANNEL(channel_2)->unk_3E | CHANNEL(channel_2)->unk_3D) != 0u)
			{
				z80_block(86);
				de_2 = CHANNEL(channel_2)->unk_3E | ((uint32_t)CHANNEL(channel_2)->unk_3D << 8);
				CHANNEL(channel_2)->unk_3E = 0u;
				CHANNEL(channel_2)->unk_3D = 0u;
				z80_block(6);
				de_2++;
				continue;
			}
			z80_block(86);
			de_2++;
			a = z80_read8(de_2);
			de_2++;
			CHANNEL(channel_2)->unk_3E = (uint8_t)de_2;
			CHANNEL(channel_2)->unk_3D = de_2 >> 8;
			c = a;
			de_2 = ((uint32_t)z80_read8(de_2) << 8) | c;
			continue;
		case 0x004B9Au:
			z80_block(48);
			if ((CHANNEL(channel_2)->unk_3F | CHANNEL(channel_2)->unk_40) != 0u)
			{
				z80_block(86);
				de_2 = (CHANNEL(channel_2)->unk_3F | ((uint32_t)CHANNEL(channel_2)->unk_40 << 8u));
				CHANNEL(channel_2)->unk_3F = 0u;
				CHANNEL(channel_2)->unk_40 = 0u;
				z80_block(6);
				de_2++;
				continue;
			}
			z80_block(86);
			de_2++;
			a = z80_read8(de_2);
			de_2++;
			AS16(CHANNEL(channel_2)->unk_3F) = de_2;
			c = a;
			de_2 = ((uint32_t)z80_read8(de_2) << 8) | c;
			continue;
		case 0x004BC4u:
			z80_block(59);
			a = CHANNEL(channel_2)->unk_41 + 1u;
			CHANNEL(channel_2)->unk_41 = a;
			if (a == 1u)
			{
				z80_block(48);
				AS16(CHANNEL(channel_2)->unk_4D) = de_2;
				z80_block(6);
				de_2++;
				continue;
			}
			z80_block(18);
			if ((a & 1u) == 0u)
			{
				z80_block(17);
				if (a == 2u)
				{
					z80_block(6);
					de_2++;
					continue;
				}
				z80_block(48);
				de_2 = (CHANNEL(channel_2)->unk_4F | ((uint32_t)CHANNEL(channel_2)->unk_50 << 8u));
				continue;
			}
			z80_block(30);
			de_2++;
			if (z80_read8(de_2) == 0xFEu)
			{
				z80_block(25);
				CHANNEL(channel_2)->unk_41 = 0xFFu;
				de_2++;
			}
			z80_block(86);
			AS16(CHANNEL(channel_2)->unk_4F) = de_2;
			de_2 = (CHANNEL(channel_2)->unk_4D | ((uint32_t)CHANNEL(channel_2)->unk_4E << 8u));
			z80_block(6);
			de_2++;
			continue;
		case 0x004C07u:
			z80_block(129);
			a = unk_F687 & ~(unk_F684 & 0xFu);
			unk_F687 = a;
			z80_write8(PCM_FA28, a);
			CHANNEL(channel_2)->unk_01 = 0u;
			CHANNEL(channel_2)->unk_00 = 0u;
			return de_2;
		}
		break;
	}
	if (!L_0040F4)
	{
		do
		{
			z80_block(34);
			count++;
			de_2++;
			a = z80_read8(de_2);
		} while (a == 0xD9u);
		z80_block(17);
		t27 = a & 0xFu;
		a = t27;
		if (t27 == 0u)
		{
			z80_block(7);
			a = 0x10u;
		}
		for (;;)
		{
			z80_block(15);
			zero = (uint8_t)(a + 0x10u) == 0u;
			a += 0x10u;
			count--;
			if (count == 0u)
				break;
			z80_cycles(5);
		}
		z80_block(10);
	}
	z80_block(50);
	channel = saved_channel;
	CHANNEL(channel - 0x7u)->unk_07 = de_2 >> 8;
	CHANNEL(channel_2)->unk_06 = (uint8_t)de_2;
	t28 = ((uint32_t)count << 8) | c;
	count = (uint8_t)(bc_alt >> 8);
	c = (uint8_t)bc_alt;
	bc_alt = t28;
	t29 = de_2;
	de_2 = de_alt;
	de_alt = t29;
	hl_alt = channel;
	if (zero)
	{
		z80_block(7);
		a |= 0x10u;
	}
	z80_block(30);
	if (((CHANNEL(channel_2)->unk_02 >> 5) & 1u) == 0u)
	{
		z80_block(39);
		count = a;
		hl = 0u;
		de_2 = CHANNEL(channel_2)->unk_64;
		for (;;)
		{
			z80_block(19);
			hl += de_2;
			count--;
			if (count == 0u)
				break;
			z80_cycles(5);
		}
		z80_block(30);
		if ((CHANNEL(channel_2)->unk_02 >> 6) & 1u)
		{
			z80_block(68);
			c = CHANNEL(channel_2)->unk_66;
			count = 0u;
			hl -= c;
			CHANNEL(channel_2)->unk_02 &= 0xBFu;
		}
		z80_block(38);
		AS16(CHANNEL(channel_2)->unk_04) = hl;
	}
	else
	{
		z80_block(117);
		c = a;
		a = a * 2u + c;
		CHANNEL(channel_2)->unk_04 = a;
		hl = a;
		CHANNEL(channel_2)->unk_66 = a;
		CHANNEL(channel_2)->unk_02 |= 0x40u;
		CHANNEL(channel_2)->unk_02 &= 0xDFu;
	}
	z80_block(30);
	if (((CHANNEL(channel_2)->unk_02 >> 1) & 1u) != 0u)
	{
		z80_block(28);
		t30 = ((uint32_t)count << 8) | c;
		b = (uint8_t)(bc_alt >> 8);
		c = (uint8_t)bc_alt;
		bc_alt = t30;
		t31 = de_2;
		de_2 = de_alt;
		de_alt = t31;
		t32 = hl;
		hl = hl_alt;
		hl_alt = t32;
		t33 = z80_read8(de_2) & ~0xFu;
		a = t33;
		if (t33 == 0u)
		{
			z80_block(104);
			CHANNEL(channel_2)->unk_02 |= 0x80u;
			a = unk_F687 & ~(unk_F684 & 0xFu);
			unk_F687 = a;
			z80_write8(PCM_FA28, a);
			return de_2;
		}
		z80_block(148);
		a = (a >> 1) | ((uint32_t)a << 7);
		a = (a >> 1) | ((uint32_t)a << 7);
		bc_alt = ((uint32_t)b << 8) | c;
		de_alt = de_2;
		hl_alt = hl;
		c = (a >> 1) | ((uint32_t)a << 7);
		a = CHANNEL(channel_2)->unk_18;
		hl = pcm_drum_kits_ADDRESS + (uint8_t)(((uint32_t)a << 1) | (a >> 7));
		hl = SOUND_ROM16(hl) + c;
		hl = z80_read16(hl);
		return sound_4D42(hl, channel_2, iy);
	}
	z80_block(30);
	if (unk_F683 == 3u)
	{
		z80_block(22);
		if (CHANNEL(PCM_SOUND_CHANNEL)->unk_01 != 0u)
		{
			z80_cycles(6);
			return de_2;
		}
	}
	z80_block(33);
	a = CHANNEL(channel_2)->unk_58;
	if (a != 0u)
	{
		z80_block(19);
		de_2 = hl;
		hl = count | ((uint32_t)count << 8);
		count = 8u;
		for (;;)
		{
			z80_block(30);
			carry = (de_2 >> 8) & 1u;
			de_2 = (de_2 & 0xFFu) | ((uint32_t)((de_2 >> 8) >> 1) << 8);
			de_2 = IN_PAGE(de_2, (uint8_t)(((uint8_t)de_2 >> 1) | (carry << 7)));
			t34 = a;
			a = ((uint32_t)t34 << 1) | (t34 >> 7);
			if (t34 >> 7)
			{
				z80_block(11);
				hl += de_2;
			}
			z80_block(8);
			count--;
			if (count == 0u)
				break;
			z80_cycles(5);
		}
		z80_block(18);
		if ((uint8_t)((hl >> 8) | hl) == 0u)
		{
			z80_block(4);
			hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
		}
	}
	z80_block(113);
	AS16(CHANNEL(channel_2)->unk_59) = hl;
	bc_alt = ((uint32_t)count << 8) | c;
	t35 = de_2;
	de_2 = de_alt;
	de_alt = t35;
	t36 = hl;
	hl = hl_alt;
	hl_alt = t36;
	a = unk_F687 & ~(unk_F684 & 0xFu);
	unk_F687 = a;
	z80_write8(PCM_FA28, a);
	for (;;)
	{
		z80_block(55);
		if ((z80_read8(PCM_FA29) & 0xFu & unk_F684 & 0xFu) == 0u)
			break;
		z80_cycles(5);
	}
	z80_block(360);
	a = unk_F688 & ~(unk_F684 & ~0xFu);
	unk_F688 = a;
	z80_write8(PCM_FA2A, a);
	AS8(CHANNEL(channel_2)->unk_23) = 0u;
	AT8(CHANNEL(channel_2)->unk_23, 1) = 0u;
	b = 0u;
	hl++;
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 1u);
	hl++;
	z80_write8(hl, 1u);
	hl++;
	z80_write8(hl, 1u);
	hl++;
	z80_write8(hl, 1u);
	hl++;
	z80_write8(hl, 1u);
	hl++;
	z80_write8(hl, 0xFFu);
	hl++;
	z80_write8(hl, 0xFFu);
	hl++;
	z80_write8(hl, 0xFFu);
	hl++;
	a = z80_read8(hl);
	hl++;
	z80_write8(hl, a);
	t37 = z80_read8(de_2) & ~0xFu;
	a = t37;
	if (t37 == 0u)
	{
		z80_block(33);
		CHANNEL(channel_2)->unk_02 |= 0x80u;
		return de_2;
	}
	z80_block(254);
	CHANNEL(channel_2)->unk_02 &= 0x7Fu;
	a = (a >> 1) | ((uint32_t)a << 7);
	a = (a >> 1) | ((uint32_t)a << 7);
	a = (a >> 1) | ((uint32_t)a << 7);
	hl++;
	a = ((a >> 1) | ((uint32_t)a << 7)) + z80_read8(hl);
	hl++;
	a += z80_read8(hl);
	hl++;
	a = unk_F680 + (a + z80_read8(hl));
	de_2 = hl;
	hl = pcm_pitches_ADDRESS - 0x2u + (((uint32_t)b << 8) | (uint8_t)(((uint32_t)a << 1) | (a >> 7)));
	c = SOUND_ROM8(hl);
	b = SOUND_ROM8(hl + 1u);
	hl = de_2 + 1u;
	de_3 = z80_read8(hl);
	hl++;
	t38 = de_3 | ((uint32_t)z80_read8(hl) << 8);
	t39 = hl;
	de_2 = t38 + (((uint32_t)b << 8) | c);
	hl = t39 + 1u;
	z80_write8(hl, (uint8_t)de_2);
	hl++;
	z80_write8(hl, de_2 >> 8);
	hl++;
	t40 = z80_read8(hl);
	a = t40;
	if (t40 != 0u)
	{
		z80_cycles(7);
		bc = ((uint32_t)b << 8) | c;
		sound_4521(channel_2, &bc, &de_2, &hl, &a);
		b = (uint8_t)(bc >> 8);
		c = (uint8_t)bc;
	}
	z80_block(43);
	hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
	z80_write8(hl, (uint8_t)de_2);
	hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
	z80_write8(hl, de_2 >> 8);
	hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
	if ((a | z80_read8(hl)) != 0u)
	{
		z80_cycles(7);
		bc = ((uint32_t)b << 8) | c;
		sound_4475(bc, channel_2, &de_2, &hl);
	}
	z80_block(138);
	hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
	c = z80_read8(hl);
	hl++;
	b = z80_read8(hl);
	t41 = de_2;
	t42 = hl;
	de_2 = t41 + (((uint32_t)b << 8) | c);
	hl = t42 + 1u;
	z80_write8(hl, (uint8_t)de_2);
	hl++;
	z80_write8(hl, de_2 >> 8);
	z80_write16(iy, de_2);
	hl++;
	a = z80_read8(hl);
	if (a >> 7 != 0u)
	{
		z80_cycles(7);
		bc = ((uint32_t)b << 8) | c;
		sound_43F8(channel_2, &bc, &de_2, &hl, &a);
	}
	z80_block(70);
	a_alt = a;
	hl++;
	a = z80_read8(hl);
	hl++;
	c = a + z80_read8(hl);
	t43 = (uint32_t)unk_F697 << 1;
	a = t43 + c;
	if ((uint8_t)(t43 + c) < t43 == 0u)
		z80_cycles(5);
	else
	{
		z80_block(7);
		a = 0x7Fu;
	}
	z80_block(168);
	hl++;
	de_3 = z80_read8(hl);
	hl++;
	t44 = de_3 | ((uint32_t)z80_read8(hl) << 8);
	t45 = hl;
	hl = t45 + 1u;
	t46 = t44 + a;
	de_2 = hl;
	c = unk_F691;
	a = unk_F692;
	b = a;
	hl = t46 + z80_read8(hl) + (((uint32_t)b << 8) | c);
	de_2++;
	z80_write8(de_2, a);
	t47 = (hl & 0x80u) | (hl >> 8);
	a = t47;
	if (t47 != 0u)
	{
		z80_block(18);
		if ((hl >> 8) >> 7 == 0u)
		{
			z80_block(11);
			a = 0x7Fu;
			hl = IN_PAGE(hl, 0x7Fu);
		}
	}
	z80_block(18);
	t48 = a;
	a = a_alt;
	a_alt = t48;
	t49 = a;
	a = t49 - hl;
	if (t49 < (uint8_t)hl)
	{
		z80_block(4);
		a = 0u;
	}
	else
	{
		z80_block(17);
		if (a < 4u)
		{
			z80_block(4);
			a = 0u;
		}
	}
	z80_block(54);
	z80_write8((uint16_t)(iy + 7u), a);
	t50 = de_2;
	de_2 = hl;
	hl = t50 + 1u;
	a = z80_read8(hl);
	if (a >> 7 != 0u)
	{
		z80_cycles(7);
		bc = ((uint32_t)b << 8) | c;
		sound_4583(channel_2, &bc, &de_2, &hl, &a);
		b = (uint8_t)(bc >> 8);
		c = (uint8_t)bc;
	}
	z80_block(17);
	bc = ((uint32_t)b << 8) | c;
	sound_46CF(bc, a, &de_2, &hl);
	z80_block(243);
	hl += 2u;
	z80_write8((uint16_t)(iy + 2u), z80_read8(hl));
	hl++;
	z80_write8((uint16_t)(iy + 3u), z80_read8(hl));
	hl++;
	z80_write8((uint16_t)(iy + 4u), z80_read8(hl));
	hl++;
	z80_write8((uint16_t)(iy + 5u), z80_read8(hl));
	z80_write8((uint16_t)(iy + 6u), z80_read8((uint16_t)(hl + 1u)));
	a = unk_F687 | (unk_F684 & 0xFu);
	unk_F687 = a;
	z80_write8(PCM_FA28, a);
	return de_2;
}

void unreached_43c2(uint16_t hl, uint16_t ix, uint16_t iy)
{
	uint8_t a = 0, b = 0, c = 0;
	uint16_t de = 0, hl_2 = 0;

	z80_block(302);
	hl++;
	de = z80_read8(hl);
	hl++;
	de |= (uint32_t)z80_read8(hl) << 8;
	hl++;
	c = z80_read8(hl);
	b = z80_read8((uint16_t)(hl + 1u));
	hl_2 = de + (((uint32_t)b << 8) | c);
	z80_write16((uint16_t)(iy + 4u), hl_2);
	hl_2 = z80_read16((uint16_t)(ix + 0x47u)) - (((uint32_t)b << 8) | c);
	z80_write16((uint16_t)(iy + 2u), hl_2);
	a = unk_F684 & 0xFu;
	b = a;
	a = unk_F687 & ~a;
	z80_write8(PCM_FA28, a);
	a |= b;
	unk_F687 = a;
	z80_write8(PCM_FA28, a);
}

void sound_43F8(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a)
{
	uint16_t bc = (uint16_t)*p_bc;
	uint16_t de = (uint16_t)*p_de;
	uint16_t hl = (uint16_t)*p_hl;
	uint8_t a = (uint8_t)*p_a;
	uint16_t bc_2 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0, t3 = 0;

	z80_block(35);
	a &= 0x7Fu;
	t1 = CHANNEL(channel)->unk_0E;
	CHANNEL(channel)->unk_0E = t1 - 1u;
	if (t1 != 1u)
		z80_cycles(6);
	else
	{
		z80_block(65);
		t2 = bc;
		bc_2 = bc_alt;
		bc_alt = t2;
		t3 = de;
		de = de_alt;
		de_alt = t3;
		hl_alt = hl;
		bc = (bc_2 & ~0xFFu) | (uint8_t)CHANNEL(channel)->unk_5B;
		CHANNEL(channel)->unk_0E = (uint8_t)bc;
		a = CHANNEL(channel)->unk_13 + 1u;
		sound_4409(channel, &bc, &de, &hl, &a);
	}
	*p_bc = bc;
	*p_de = de;
	*p_hl = hl;
	*p_a = a;
}

void sound_4409(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a)
{
	uint16_t bc = (uint16_t)*p_bc;
	uint16_t de = (uint16_t)*p_de;
	uint8_t a = (uint8_t)*p_a;
	uint16_t hl = 0;

	z80_block(38);
	hl = CHANNEL(channel)->unk_5E;
	*p_bc = bc;
	*p_de = de;
	*p_hl = hl;
	*p_a = a;
	sound_440F(channel, p_bc, p_de, p_hl, p_a);
}

void sound_440F(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a)
{
	uint16_t bc = (uint16_t)*p_bc;
	uint16_t de = (uint16_t)*p_de;
	uint16_t hl = (uint16_t)*p_hl;
	uint8_t a = (uint8_t)*p_a;
	uint8_t a_2 = 0, e = 0;
	uint16_t bc_2 = 0, de_2 = 0, hl_2 = 0;
	uint8_t t1 = 0, t2 = 0, t6 = 0;
	uint16_t t3 = 0, t4 = 0, t5 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0;

	z80_block(22);
	e = a;
	t1 = a;
	t2 = (uint8_t)hl;
	hl_2 = (hl & ~0xFFu) | (uint8_t)(t1 + t2);
	if ((uint8_t)(t1 + t2) < t1)
	{
		z80_block(4);
		hl_2 = (hl_2 & 0xFFu) | ((uint32_t)(uint8_t)((hl_2 >> 8) + 1u) << 8);
	}
	for (;;)
	{
		z80_block(24);
		a_2 = z80_read8(hl_2);
		if (a_2 < 0xF0u)
		{
			z80_block(73);
			CHANNEL(channel)->unk_13 = e;
			t3 = bc;
			bc_2 = bc_alt;
			bc_alt = t3;
			t4 = (de & ~0xFFu) | e;
			de_2 = de_alt;
			de_alt = t4;
			t5 = hl_2;
			hl_2 = hl_alt;
			hl_alt = t5;
			a_2 = (a_2 & 0x7Fu) | 0x80u;
			AT8(CHANNEL(channel)->unk_26, 1) = a_2;
			a_2 &= 0x7Fu;
			break;
		}
		z80_block(17);
		t6 = a_2 & 0xFu;
		a_2 = t6;
		if (t6 != 0u)
		{
			z80_block(17);
			if (a_2 == 0xFu)
			{
				z80_block(20);
				hl_2--;
				e--;
				continue;
			}
			z80_block(58);
			AS8(CHANNEL(channel)->unk_5B) = a_2;
			CHANNEL(channel)->unk_0E = a_2;
			hl_2++;
			e++;
			continue;
		}
		z80_block(33);
		if (CHANNEL(channel)->unk_08 == 0u)
		{
			z80_block(58);
			CHANNEL(channel)->unk_09 = 0u;
			e++;
			hl_2++;
			CHANNEL(channel)->unk_08 = e;
			continue;
		}
		z80_block(65);
		hl_2++;
		CHANNEL(channel)->unk_09++;
		if (CHANNEL(channel)->unk_09 == z80_read8(hl_2))
		{
			z80_block(43);
			CHANNEL(channel)->unk_08 = 0u;
			hl_2++;
			e += 2u;
			continue;
		}
		z80_block(44);
		t7 = bc;
		t8 = (de & ~0xFFu) | e;
		t9 = bc_alt;
		bc_2 = t7;
		bc_alt = t9;
		t10 = de_alt;
		de_2 = t8;
		de_alt = t10;
		a_2 = CHANNEL(channel)->unk_08;
		sound_4409(channel, &bc_2, &de_2, &hl_2, &a_2);
		break;
	}
	*p_bc = bc_2;
	*p_de = de_2;
	*p_hl = hl_2;
	*p_a = a_2;
}

void sound_4475(uint16_t bc, uint16_t channel, uint16_t *p_de, uint16_t *p_hl)
{
	uint16_t de = (uint16_t)*p_de;
	uint16_t hl = (uint16_t)*p_hl;
	uint8_t t1 = 0;

	z80_block(33);
	if (CHANNEL(channel)->unk_17 != 0u)
	{
		z80_block(28);
		t1 = CHANNEL(channel)->unk_17;
		CHANNEL(channel)->unk_17 = t1 - 1u;
		if (t1 != 1u)
		{
			z80_cycles(6);
			return;
		}
	}
	*p_de = de;
	*p_hl = hl;
	sound_4480(bc, channel, p_de, p_hl);
}

void sound_4480(uint16_t bc, uint16_t channel, uint16_t *p_de, uint16_t *p_hl)
{
	uint16_t de = (uint16_t)*p_de;
	uint16_t hl = (uint16_t)*p_hl;
	uint8_t a = 0, bc_2 = 0;
	uint8_t t1 = 0;

	z80_block(28);
	t1 = CHANNEL(channel)->unk_0F;
	CHANNEL(channel)->unk_0F = t1 - 1u;
	if (t1 != 1u)
		z80_cycles(6);
	else
	{
		z80_block(65);
		bc_alt = bc;
		de_alt = de;
		hl_alt = hl;
		bc_2 = (uint8_t)(CHANNEL(channel)->unk_48 >> 8u);
		CHANNEL(channel)->unk_0F = bc_2;
		a = CHANNEL(channel)->unk_14 + 1u;
		sound_448F(bc_2, channel, a, &de, &hl);
	}
	*p_de = de;
	*p_hl = hl;
}

void sound_448F(uint8_t bc, uint16_t channel, uint8_t a, uint16_t *p_de, uint16_t *p_hl)
{
	uint16_t de = 0, hl = 0;

	z80_block(38);
	hl = CHANNEL(channel)->unk_60;
	*p_de = de;
	*p_hl = hl;
	sound_4495(bc, channel, a, p_de, p_hl);
}

void sound_4495(uint8_t bc, uint16_t channel, uint8_t a, uint16_t *p_de, uint16_t *p_hl)
{
	uint16_t hl = (uint16_t)*p_hl;
	uint8_t a_2 = 0, count = 0, d = 0, e = 0;
	uint16_t de = 0, hl_2 = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0;
	uint16_t t4 = 0, t5 = 0;

	z80_block(22);
	e = a;
	t1 = a;
	t2 = (uint8_t)hl;
	hl_2 = (hl & ~0xFFu) | (uint8_t)(t1 + t2);
	if ((uint8_t)(t1 + t2) < t1)
	{
		z80_block(4);
		hl_2 = (hl_2 & 0xFFu) | ((uint32_t)(uint8_t)((hl_2 >> 8) + 1u) << 8);
	}
	for (;;)
	{
		z80_block(24);
		a_2 = z80_read8(hl_2);
		if (a_2 != 0x80u)
		{
			z80_block(17);
			if (a_2 >= 0xF0u)
			{
				z80_block(17);
				t3 = a_2 & 0xFu;
				a_2 = t3;
				if (t3 != 0u)
				{
					z80_block(17);
					if (a_2 == 0xFu)
					{
						z80_block(20);
						hl_2--;
						e--;
						continue;
					}
					z80_block(58);
					AT8(CHANNEL(channel)->unk_48, 1) = a_2;
					CHANNEL(channel)->unk_0F = a_2;
					hl_2++;
					e++;
					continue;
				}
				z80_block(33);
				if (CHANNEL(channel)->unk_0A != 0u)
				{
					z80_block(30);
					hl_2++;
					if (0xFFu != z80_read8(hl_2))
					{
						z80_block(59);
						CHANNEL(channel)->unk_0B++;
						if (CHANNEL(channel)->unk_0B == z80_read8(hl_2))
						{
							z80_block(43);
							CHANNEL(channel)->unk_0A = 0u;
							hl_2++;
							e += 2u;
							continue;
						}
					}
					z80_block(29);
					a_2 = CHANNEL(channel)->unk_0A;
					sound_448F(bc, channel, a_2, &de, &hl_2);
					break;
				}
				z80_block(58);
				CHANNEL(channel)->unk_0B = 0u;
				e++;
				hl_2++;
				CHANNEL(channel)->unk_0A = e;
				continue;
			}
		}
		else
		{
			z80_block(27);
			a_2 = z80_read8((uint16_t)(hl_2 + 1u));
			e++;
		}
		z80_block(52);
		d = 0u;
		hl_2 = 0u;
		CHANNEL(channel)->unk_14 = e;
		if (a_2 >> 7)
		{
			z80_block(19);
			a_2 = 0u - (a_2 & 0x7Fu);
			d--;
		}
		z80_block(37);
		e = a_2;
		a_2 = CHANNEL(channel)->unk_4A;
		if (a_2 == 0u)
		{
			z80_block(4);
			a_2++;
		}
		z80_block(4);
		count = a_2;
		for (;;)
		{
			z80_block(19);
			hl_2 += ((uint32_t)d << 8) | e;
			count--;
			if (count == 0u)
				break;
			z80_cycles(5);
		}
		z80_block(52);
		CHANNEL(channel)->unk_23 = hl_2;
		bc_alt = ((uint32_t)count << 8) | (bc & 0xFFu);
		t4 = ((uint32_t)d << 8) | e;
		d = (uint8_t)(de_alt >> 8);
		e = (uint8_t)de_alt;
		de_alt = t4;
		t5 = hl_2;
		hl_2 = hl_alt;
		hl_alt = t5;
		de = ((uint32_t)d << 8) | e;
		break;
	}
	*p_de = de;
	*p_hl = hl_2;
}

void sound_4521(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a)
{
	uint16_t bc = (uint16_t)*p_bc;
	uint16_t de = (uint16_t)*p_de;
	uint16_t hl = (uint16_t)*p_hl;
	uint8_t a = (uint8_t)*p_a;

	z80_block(19);
	CHANNEL(channel)->unk_68 = 1u;
	*p_bc = bc;
	*p_de = de;
	*p_hl = hl;
	*p_a = a;
	sound_4525(channel, p_bc, p_de, p_hl, p_a);
}

void sound_4525(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a)
{
	uint16_t bc = (uint16_t)*p_bc;
	uint16_t de = (uint16_t)*p_de;
	uint16_t hl = (uint16_t)*p_hl;
	uint8_t a = (uint8_t)*p_a;
	uint32_t carry = 0, carry_alt = 0;
	uint8_t a_2 = 0, bc_3 = 0;
	uint16_t bc_2 = 0, count = 0, de_2 = 0, hl_2 = 0;
	uint16_t stack = 0, saved_hl = 0;
	uint8_t t2 = 0, t7 = 0, t8 = 0, t9 = 0, t12 = 0, t14 = 0;
	uint16_t t1 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t10 = 0, t11 = 0, t13 = 0;

	z80_block(25);
	if ((CHANNEL(channel)->unk_68 & 1u) == 0u)
	{
		z80_cycles(6);
		return;
	}
	z80_block(96);
	stack = de;
	t1 = bc;
	bc_2 = bc_alt;
	bc_alt = t1;
	de_alt = de;
	hl_alt = hl;
	hl_2 = stack;
	de_2 = CHANNEL(channel)->unk_20;
	stack = de_2;
	a_alt = a;
	a_2 = (uint8_t)(hl_2 >> 8);
	t2 = de_2 >> 8;
	carry = a_2 < t2;
	if (a_2 == t2)
	{
		z80_block(18);
		a_2 = (uint8_t)hl_2;
		carry = a_2 < (uint8_t)de_2;
		if (a_2 == (uint8_t)de_2)
		{
			z80_block(47);
			CHANNEL(channel)->unk_68 &= ~1u;
			t3 = bc_2;
			bc_2 = bc_alt;
			bc_alt = t3;
			t4 = stack;
			de_2 = de_alt;
			de_alt = t4;
			t5 = hl_2;
			hl_2 = hl_alt;
			hl_alt = t5;
			*p_bc = bc_2;
			*p_de = de_2;
			*p_hl = hl_2;
			*p_a = a_2;
			return;
		}
		z80_block(10);
		if (a_2 < (uint8_t)de_2)
		{
			z80_block(4);
			t6 = de_2;
			de_2 = hl_2;
			hl_2 = t6;
		}
	}
	else
	{
		z80_block(10);
		if (a_2 < de_2 >> 8)
		{
			z80_block(4);
			t6 = de_2;
			de_2 = hl_2;
			hl_2 = t6;
		}
		else
			z80_block(10);
	}
	z80_block(44);
	t7 = a_2;
	a_2 = a_alt;
	a_alt = t7;
	carry_alt = carry;
	de_2 = hl_2 - de_2;
	hl_2 = 0u;
	count = (bc_2 & 0xFFu) | 0x800u;
	for (;;)
	{
		z80_block(30);
		carry = (de_2 >> 8) & 1u;
		de_2 = (de_2 & 0xFFu) | ((uint32_t)(uint8_t)((int8_t)(de_2 >> 8) >> 1) << 8);
		de_2 = (de_2 & ~0xFFu) | (uint8_t)(((uint8_t)de_2 >> 1) | (carry << 7));
		t8 = a_2;
		a_2 = ((uint32_t)t8 << 1) | (t8 >> 7);
		if (t8 >> 7)
		{
			z80_block(11);
			hl_2 += de_2;
		}
		z80_block(8);
		count = (count & 0xFFu) | ((uint32_t)(uint8_t)((count >> 8) - 1u) << 8);
		if (count >> 8 == 0u)
			break;
		z80_cycles(5);
	}
	z80_block(18);
	t9 = hl_2 | (hl_2 >> 8);
	a_2 = t9;
	if (t9 == 0u)
	{
		z80_block(4);
		hl_2 = (hl_2 & ~0xFFu) | (uint8_t)(hl_2 + 1u);
	}
	z80_block(14);
	a_alt = a_2;
	carry = carry_alt;
	if (carry)
	{
		z80_block(33);
		de_2 = hl_2;
		hl_2 = 0u - de_2;
	}
	z80_block(84);
	saved_hl = hl_2;
	t10 = count;
	bc_3 = (uint8_t)bc_alt;
	bc_alt = t10;
	de_alt = de_2;
	t11 = hl_2;
	hl_2 = hl_alt;
	hl_alt = t11;
	t12 = bc_3;
	bc_2 = saved_hl;
	t13 = hl_2;
	de_2 = stack + bc_2;
	hl_2 = t13;
	t14 = a_alt;
	a_2 = t12;
	a_alt = t14;
	bc_2 = (bc_2 & ~0xFFu) | a_2;
	a_2++;
	*p_bc = bc_2;
	*p_de = de_2;
	*p_hl = hl_2;
	*p_a = a_2;
}

void sound_4583(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a)
{
	uint16_t bc = (uint16_t)*p_bc;
	uint16_t de = (uint16_t)*p_de;
	uint16_t hl = (uint16_t)*p_hl;
	uint8_t a = (uint8_t)*p_a;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	z80_block(35);
	a &= 0x7Fu;
	t1 = CHANNEL(channel)->unk_10;
	CHANNEL(channel)->unk_10 = t1 - 1u;
	if (t1 != 1u)
		z80_cycles(6);
	else
	{
		z80_block(65);
		bc_alt = bc;
		t2 = de;
		de = de_alt;
		de_alt = t2;
		hl_alt = hl;
		CHANNEL(channel)->unk_10 = CHANNEL(channel)->unk_65;
		a = CHANNEL(channel)->unk_15 + 1u;
		sound_4594(channel, &bc, &de, &hl, &a);
	}
	*p_bc = bc;
	*p_de = de;
	*p_hl = hl;
	*p_a = a;
}

void sound_4594(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a)
{
	uint16_t de = (uint16_t)*p_de;
	uint8_t a = (uint8_t)*p_a;
	uint16_t bc = 0, hl = 0;

	z80_block(38);
	hl = CHANNEL(channel)->unk_62;
	*p_bc = bc;
	*p_de = de;
	*p_hl = hl;
	*p_a = a;
	sound_459A(channel, p_bc, p_de, p_hl, p_a);
}

void sound_459A(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a)
{
	uint16_t de = (uint16_t)*p_de;
	uint16_t hl = (uint16_t)*p_hl;
	uint8_t a = (uint8_t)*p_a;
	uint8_t a_2 = 0, b = 0, c = 0, count = 0, e = 0;
	uint16_t bc = 0, hl_2 = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0;
	uint16_t t4 = 0, t5 = 0, t6 = 0;

	z80_block(22);
	e = a;
	t1 = a;
	t2 = (uint8_t)hl;
	hl_2 = (hl & ~0xFFu) | (uint8_t)(t1 + t2);
	if ((uint8_t)(t1 + t2) < t1)
	{
		z80_block(4);
		hl_2 = (hl_2 & 0xFFu) | ((uint32_t)(uint8_t)((hl_2 >> 8) + 1u) << 8);
	}
	for (;;)
	{
		z80_block(24);
		a_2 = z80_read8(hl_2);
		if (a_2 == 0xF0u)
		{
			z80_block(33);
			if (CHANNEL(channel)->unk_0C != 0u)
			{
				z80_block(65);
				hl_2++;
				CHANNEL(channel)->unk_0D++;
				if (CHANNEL(channel)->unk_0D == z80_read8(hl_2))
				{
					z80_block(24);
					hl_2++;
					e += 2u;
					continue;
				}
				z80_block(29);
				a_2 = CHANNEL(channel)->unk_0C;
				sound_4594(channel, &bc, &de, &hl_2, &a_2);
				break;
			}
			z80_block(58);
			CHANNEL(channel)->unk_0D = 0u;
			e++;
			hl_2++;
			CHANNEL(channel)->unk_0C = e;
			continue;
		}
		z80_block(10);
		if (a_2 >= 0xF0u)
		{
			z80_block(24);
			a_2 &= 0xFu;
			if (a_2 == 0xFu)
			{
				z80_block(20);
				e--;
				hl_2--;
				continue;
			}
			z80_block(58);
			CHANNEL(channel)->unk_10 = a_2;
			CHANNEL(channel)->unk_65 = a_2;
			e++;
			hl_2++;
			continue;
		}
		z80_block(52);
		CHANNEL(channel)->unk_15 = e;
		t3 = a_2 & ~0xFu;
		a_2 = (t3 >> 1) | ((uint32_t)t3 << 7);
		a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
		a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
		a_2 = (a_2 >> 1) | ((uint32_t)a_2 << 7);
		if (t3 == 0u)
		{
			z80_block(4);
			a_2++;
		}
		z80_block(27);
		count = a_2;
		a_2 = 0u;
		c = CHANNEL(channel)->unk_10;
		for (;;)
		{
			z80_block(12);
			a_2 += c;
			count--;
			if (count == 0u)
				break;
			z80_cycles(5);
		}
		z80_block(80);
		CHANNEL(channel)->unk_10 = a_2;
		a_2 = (z80_read8(hl_2) & 0xFu) | 0x80u;
		CHANNEL(channel)->unk_2E = a_2;
		a_2 &= 0xFu;
		t4 = ((uint32_t)count << 8) | c;
		b = (uint8_t)(bc_alt >> 8);
		c = (uint8_t)bc_alt;
		bc_alt = t4;
		t5 = (de & ~0xFFu) | e;
		de = de_alt;
		de_alt = t5;
		t6 = hl_2;
		hl_2 = hl_alt;
		hl_alt = t6;
		bc = ((uint32_t)b << 8) | c;
		break;
	}
	*p_bc = bc;
	*p_de = de;
	*p_hl = hl_2;
	*p_a = a_2;
}

void sound_46CF(uint16_t bc, uint8_t a, uint16_t *p_de, uint16_t *p_hl)
{
	uint16_t de = (uint16_t)*p_de;
	uint16_t hl = (uint16_t)*p_hl;
	uint8_t a_2 = 0, b = 0, c = 0;
	uint16_t de_2 = 0, hl_2 = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	z80_block(32);
	bc_alt = bc;
	de_alt = de;
	hl_alt = hl;
	c = a;
	if (unk_F68E != 0u)
		z80_cycles(5);
	else
	{
		z80_block(7);
		c = 4u;
	}
	z80_block(59);
	a_2 = unk_F683;
	b = a_2;
	hl_2 = 0xFA2Cu;
	de_2 = 0xF689u;
	if ((a_2 & 2u) >> 1 == 0u)
		z80_cycles(5);
	else
	{
		z80_block(20);
		hl_2 = 0xFA2Du;
		de_2 = 0xF68Au;
	}
	z80_block(18);
	if ((b & 1u) != 0u)
	{
		z80_block(66);
		a_2 = ((uint32_t)c << 1) | (c >> 7);
		a_2 = ((uint32_t)a_2 << 1) | (a_2 >> 7);
		c = ((uint32_t)a_2 << 1) | (a_2 >> 7);
		a_2 = (z80_read8(de_2) & 7u) | c;
		z80_write8(de_2, a_2);
		z80_write8(hl_2, a_2);
		bc_alt = ((uint32_t)b << 8) | c;
		t1 = de_2;
		de_2 = de_alt;
		de_alt = t1;
		t2 = hl_2;
		hl_2 = hl_alt;
		hl_alt = t2;
	}
	else
	{
		z80_block(46);
		a_2 = (z80_read8(de_2) & 0x38u) | c;
		z80_write8(de_2, a_2);
		z80_write8(hl_2, a_2);
		bc_alt = ((uint32_t)b << 8) | c;
		t3 = de_2;
		de_2 = de_alt;
		de_alt = t3;
		t4 = hl_2;
		hl_2 = hl_alt;
		hl_alt = t4;
	}
	*p_de = de_2;
	*p_hl = hl_2;
}

void sound_4709(uint16_t channel, uint16_t *p_bc, uint16_t *p_de)
{
	uint16_t bc = (uint16_t)*p_bc;
	uint16_t de = (uint16_t)*p_de;
	uint8_t a = 0, b = 0, c = 0;
	uint16_t bc_2 = 0, de_2 = 0, hl = 0;
	uint8_t saved_b = 0, saved_c = 0;
	uint8_t t4 = 0, t5 = 0, t6 = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0;

	z80_block(146);
	de++;
	a = z80_read8(de);
	hl = pcm_sample_pointers_ADDRESS + (((uint32_t)(bc >> 8) << 8) | (uint8_t)(((uint32_t)a << 1) | (a >> 7)));
	c = SOUND_ROM8(hl);
	hl++;
	b = SOUND_ROM8(hl);
	saved_b = b;
	saved_c = c;
	bc_alt = ((uint32_t)b << 8) | c;
	de_alt = de;
	hl_alt = hl;
	hl = ((uint32_t)saved_b << 8) | saved_c;
	c = unk_F687;
	a = unk_F684 & ~0xFu;
	if (((z80_read8(hl) >> 3) & 1u) == 0u)
	{
		z80_block(12);
		a = ~a & c;
		c = a;
	}
	z80_block(76);
	unk_F687 = a | c;
	c = unk_F688;
	a = unk_F684 & ~0xFu;
	if (((z80_read8(hl) >> 4) & 1u) == 0u)
	{
		z80_block(12);
		a = ~a & c;
		c = a;
	}
	z80_block(76);
	c |= a;
	CHANNEL(channel)->unk_2F = z80_read8(hl);
	a = unk_F684 & 0xFu;
	if ((z80_read8(hl) & 1u) == 0u)
	{
		z80_block(12);
		a = ~a & c;
		c = a;
	}
	z80_block(67);
	a |= c;
	unk_F688 = a;
	z80_write8(PCM_FA2A, a);
	a = z80_read8(hl);
	hl++;
	if ((a & 3u) == 2u)
	{
		z80_block(298);
		c = z80_read8(hl);
		hl++;
		b = z80_read8(hl);
		hl++;
		de_2 = z80_read8(hl);
		hl++;
		de_2 |= (uint32_t)z80_read8(hl) << 8;
		AS16(CHANNEL(channel)->unk_30) = de_2;
		t1 = de_2;
		de_2 = hl;
		hl = t1 - (((uint32_t)b << 8) | c);
		CHANNEL(channel)->unk_35 = hl;
		hl = de_2 + 1u;
		de_2 = z80_read8(hl);
		hl++;
		de_2 |= (uint32_t)z80_read8(hl) << 8;
		hl++;
		a = z80_read8(hl);
		AS16(CHANNEL(channel)->unk_32) = de_2;
		CHANNEL(channel)->unk_34 = a;
		t2 = de_2;
		de_2 = hl;
		hl = t2 + (((uint32_t)b << 8) | c);
		AS16(CHANNEL(channel)->unk_37) = hl;
	}
	else
	{
		z80_block(150);
		c = z80_read8(hl);
		CHANNEL(channel)->unk_30 = c;
		hl++;
		b = z80_read8(hl);
		CHANNEL(channel)->unk_31 = b;
		hl++;
		de_2 = z80_read8(hl);
		hl++;
		de_2 |= (uint32_t)z80_read8(hl) << 8;
		hl++;
		CHANNEL(channel)->unk_34 = z80_read8(hl);
		t3 = de_2;
		de_2 = hl;
		hl = t3;
		if ((CHANNEL(channel)->unk_2F >> 3) & 1u)
		{
			z80_block(11);
			hl += ((uint32_t)b << 8) | c;
		}
		z80_block(48);
		AS16(CHANNEL(channel)->unk_32) = hl;
	}
	z80_block(31);
	de_2++;
	a = z80_read8(de_2);
	if (a >> 7)
	{
		z80_block(85);
		t4 = a;
		a = a_alt & 0x7Fu;
		b = 0u;
		hl = pcm_shapes_5e_ADDRESS + c;
		CHANNEL(channel)->unk_5E = hl;
		t5 = ((uint32_t)a << 1) | (a >> 7);
		a = t4;
		a_alt = t5;
	}
	z80_block(82);
	AT8(CHANNEL(channel)->unk_26, 1) = a;
	de_2++;
	c = z80_read8(de_2);
	de_2++;
	t6 = z80_read8(de_2) & ~0xFu;
	a = (t6 >> 1) | ((uint32_t)t6 << 7);
	a = (a >> 1) | ((uint32_t)a << 7);
	a = (a >> 1) | ((uint32_t)a << 7);
	a = (a >> 1) | ((uint32_t)a << 7);
	if (t6 == 0u)
	{
		z80_block(4);
		c = a;
	}
	z80_block(107);
	CHANNEL(channel)->unk_58 = c;
	AT8(CHANNEL(channel)->unk_5B, 1) = a;
	CHANNEL(channel)->unk_5D = z80_read8(de_2) & 0xFu;
	de_2++;
	a = CHANNEL(channel)->unk_69;
	if (a != 0u)
		z80_cycles(5);
	else
	{
		z80_block(26);
		a = z80_read8(de_2);
		CHANNEL(channel)->unk_2E = a;
	}
	z80_block(17);
	t7 = ((uint32_t)b << 8) | c;
	b = (uint8_t)(bc_alt >> 8);
	c = (uint8_t)bc_alt;
	bc_alt = t7;
	t8 = de_2;
	de_2 = de_alt;
	de_alt = t8;
	hl_alt = hl;
	if (a >> 7 == 0u)
	{
		z80_cycles(6);
		bc_2 = ((uint32_t)b << 8) | c;
	}
	else
	{
		z80_block(119);
		bc_alt = ((uint32_t)b << 8) | c;
		t9 = de_2;
		a &= 0x7Fu;
		hl = pcm_shapes_62_ADDRESS + (uint8_t)(((uint32_t)a << 1) | (a >> 7));
		c = SOUND_ROM8(hl);
		hl++;
		b = SOUND_ROM8(hl);
		AS8(CHANNEL(channel)->unk_62) = c;
		AT8(CHANNEL(channel)->unk_62, 1) = b;
		t10 = ((uint32_t)b << 8) | c;
		b = (uint8_t)(bc_alt >> 8);
		c = (uint8_t)bc_alt;
		bc_alt = t10;
		t11 = de_alt;
		de_2 = t9;
		de_alt = t11;
		hl_alt = hl;
		bc_2 = ((uint32_t)b << 8) | c;
	}
	*p_bc = bc_2;
	*p_de = de_2;
}

void sound_4CD3(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a)
{
	uint16_t bc = (uint16_t)*p_bc;
	uint16_t de = (uint16_t)*p_de;
	uint16_t hl = (uint16_t)*p_hl;
	uint8_t a = (uint8_t)*p_a;
	uint8_t a_2 = 0;
	uint16_t bc_2 = 0, de_2 = 0, hl_2 = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0;
	uint16_t t4 = 0, t5 = 0, t6 = 0;

	z80_block(291);
	bc_alt = bc;
	de_alt = de;
	hl_alt = hl;
	a_alt = a;
	de_2 = CHANNEL(channel)->unk_2C;
	hl_2 = (uint8_t)(CHANNEL(channel)->unk_28 + CHANNEL(channel)->unk_29) + (uint8_t)((uint32_t)unk_F697 << 1) + (CHANNEL(channel)->unk_2A | ((uint32_t)CHANNEL(channel)->unk_2B << 8u)) + de_2;
	de_2 = CHANNEL(channel)->unk_2D;
	bc_2 = (unk_F691 | ((uint32_t)unk_F692 << 8u));
	hl_2 = hl_2 + de_2 + bc_2;
	t1 = (hl_2 & 0x80u) | (hl_2 >> 8);
	a_2 = t1;
	if (t1 != 0u)
	{
		z80_block(18);
		if ((hl_2 >> 8) >> 7 == 0u)
		{
			z80_block(11);
			a_2 = 0x7Fu;
			hl_2 = (hl_2 & ~0xFFu) | 0x7Fu;
		}
	}
	z80_block(18);
	t2 = a_2;
	a_2 = a_alt;
	a_alt = t2;
	t3 = a_2;
	a_2 = t3 - hl_2;
	if (t3 < (uint8_t)hl_2)
	{
		z80_block(4);
		a_2 = 0u;
	}
	else
	{
		z80_block(17);
		if (a_2 < 4u)
		{
			z80_block(4);
			a_2 = 0u;
		}
	}
	z80_block(14);
	t4 = bc_2;
	bc_2 = bc_alt;
	bc_alt = t4;
	t5 = de_2;
	de_2 = de_alt;
	de_alt = t5;
	t6 = hl_2;
	hl_2 = hl_alt;
	hl_alt = t6;
	*p_bc = bc_2;
	*p_de = de_2;
	*p_hl = hl_2;
	*p_a = a_2;
}

void sound_4D1E(uint16_t de, uint16_t channel, uint16_t ix, uint16_t iy)
{
	z80_block(16);
	if (CHANNEL(channel - 0x1u)->unk_01 == 0u)
	{
		z80_cycles(6);
		return;
	}
	z80_block(6);
	channel++;
	sound_4D22(de, channel, ix, iy);
}

uint16_t sound_4D22(uint16_t de, uint16_t channel, uint16_t ix, uint16_t iy)
{
	uint8_t a = 0;
	uint16_t hl = 0;

	z80_block(22);
	if (((CHANNEL(channel - 0x2u)->unk_02 >> 4) & 1u) != 0u)
		return sound_4E6C(de, channel, ix, iy);
	z80_block(134);
	CHANNEL(channel - 0x2u)->unk_02 |= 0x10u;
	a = unk_F687 & ~(unk_F684 & 0xFu);
	unk_F687 = a;
	z80_write8(PCM_FA28, a);
	channel += 4u;
	hl = (CHANNEL(channel - 0x6u)->unk_06 | ((uint32_t)CHANNEL(channel - 0x6u)->unk_07 << 8u));
	return sound_4D42(hl, ix, iy);
}

uint16_t sound_4D42(uint16_t hl, uint16_t channel, uint16_t iy)
{
	uint8_t a = 0, b = 0, c = 0, count = 0;
	uint16_t bc = 0, de = 0, hl_2 = 0;
	uint8_t saved_b = 0;
	uint16_t saved_de = 0, saved_de_2 = 0;
	uint8_t t5 = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	z80_block(114);
	de = z80_read8(hl);
	hl++;
	de |= (uint32_t)z80_read8(hl) << 8;
	CHANNEL(channel)->unk_1D = de;
	hl++;
	b = 0u;
	c = 0u;
	a = z80_read8(hl);
	CHANNEL(channel)->unk_22 = a;
	if (a != 0u)
	{
		z80_cycles(7);
		bc = ((uint32_t)b << 8) | c;
		sound_4F62(channel, a, &bc, &de, &hl);
		b = (uint8_t)(bc >> 8);
		c = (uint8_t)bc;
	}
	z80_block(122);
	t1 = de;
	de = hl;
	hl_2 = t1 + (((uint32_t)b << 8) | c);
	z80_write16(iy, hl_2);
	hl_2 = de + 1u;
	c = unk_F687;
	a = unk_F684 & ~0xFu;
	if (((z80_read8(hl_2) >> 3) & 1u) == 0u)
	{
		z80_block(12);
		a = ~a & c;
		c = a;
	}
	z80_block(76);
	unk_F687 = a | c;
	c = unk_F688;
	a = unk_F684 & ~0xFu;
	if (((z80_read8(hl_2) >> 4) & 1u) == 0u)
	{
		z80_block(12);
		a = ~a & c;
		c = a;
	}
	z80_block(86);
	a |= c;
	unk_F688 = a;
	z80_write8(PCM_FA2A, a);
	a = z80_read8(hl_2);
	CHANNEL(channel)->unk_2F = a;
	hl_2++;
	if ((a & 3u) < 2u)
	{
		z80_block(63);
		c = z80_read8(hl_2);
		hl_2++;
		b = z80_read8(hl_2);
		hl_2++;
		de = z80_read8(hl_2);
		hl_2++;
		de |= (uint32_t)z80_read8(hl_2) << 8;
		hl_2++;
		a = z80_read8(hl_2);
		t2 = de;
		de = hl_2;
		hl_2 = t2;
	}
	else
	{
		z80_block(255);
		c = z80_read8(hl_2);
		hl_2++;
		b = z80_read8(hl_2);
		hl_2++;
		de = z80_read8(hl_2);
		hl_2++;
		de |= (uint32_t)z80_read8(hl_2) << 8;
		saved_de = de;
		t3 = de;
		de = hl_2;
		hl_2 = t3 - (((uint32_t)b << 8) | c);
		CHANNEL(channel)->unk_35 = hl_2;
		hl_2 = de + 1u;
		de = z80_read8(hl_2);
		hl_2++;
		de |= (uint32_t)z80_read8(hl_2) << 8;
		hl_2++;
		a = z80_read8(hl_2);
		saved_de_2 = de;
		t4 = de;
		de = hl_2;
		hl_2 = t4 + (((uint32_t)b << 8) | c);
		AS16(CHANNEL(channel)->unk_37) = hl_2;
		hl_2 = saved_de_2;
		b = (uint8_t)(saved_de >> 8);
		c = (uint8_t)saved_de;
	}
	z80_block(164);
	z80_write8((uint16_t)(iy + 2u), c);
	z80_write8((uint16_t)(iy + 3u), b);
	z80_write16((uint16_t)(iy + 4u), hl_2);
	z80_write8((uint16_t)(iy + 6u), a);
	CHANNEL(channel)->unk_2D = 0u;
	de++;
	a = z80_read8(de);
	AT8(CHANNEL(channel)->unk_26, 1) = a;
	if (a >> 7 != 0u)
	{
		z80_cycles(7);
		bc = ((uint32_t)b << 8) | c;
		sound_4F99(channel, &bc, &de, &hl_2, &a);
		b = (uint8_t)(bc >> 8);
		c = (uint8_t)bc;
	}
	z80_block(30);
	if (((CHANNEL(channel)->unk_02 >> 1) & 1u) != 0u)
	{
		z80_cycles(7);
		bc = ((uint32_t)b << 8) | c;
		sound_4CD3(channel, &bc, &de, &hl_2, &a);
		b = (uint8_t)(bc >> 8);
		c = (uint8_t)bc;
	}
	z80_block(226);
	z80_write8((uint16_t)(iy + 7u), a);
	de++;
	CHANNEL(channel)->unk_59 = z80_read8(de);
	de++;
	CHANNEL(channel)->unk_5A = z80_read8(de);
	de++;
	a = z80_read8(de) & ~0xFu;
	a = (a >> 1) | ((uint32_t)a << 7);
	a = (a >> 1) | ((uint32_t)a << 7);
	a = (a >> 1) | ((uint32_t)a << 7);
	CHANNEL(channel)->unk_12 = 1u;
	AT8(CHANNEL(channel)->unk_5B, 1) = (a >> 1) | ((uint32_t)a << 7);
	CHANNEL(channel)->unk_5D = z80_read8(de) & 0xFu;
	de++;
	a = CHANNEL(channel)->unk_69;
	if (a != 0u)
		z80_cycles(5);
	else
	{
		z80_block(26);
		a = z80_read8(de);
		CHANNEL(channel)->unk_2E = a;
	}
	z80_block(18);
	if (a >> 7 != 0u)
	{
		z80_cycles(7);
		bc = ((uint32_t)b << 8) | c;
		sound_4FB3(channel, &bc, &de, &hl_2, &a);
		b = (uint8_t)(bc >> 8);
		c = (uint8_t)bc;
	}
	z80_block(17);
	bc = ((uint32_t)b << 8) | c;
	sound_46CF(bc, a, &de, &hl_2);
	z80_block(83);
	a = unk_F684 & 0xFu;
	c = a;
	a = unk_F687 & ~a;
	z80_write8(PCM_FA28, a);
	a |= c;
	unk_F687 = a;
	b = a;
	for (;;)
	{
		z80_block(31);
		if ((z80_read8(PCM_FA29) & 0xFu & c) == 0u)
			break;
		z80_cycles(5);
	}
	z80_block(52);
	t5 = unk_F684 & ~0xFu & unk_F688;
	a = b;
	if (t5 == 0u)
	{
		z80_block(23);
		z80_write8(PCM_FA28, a);
		return de;
	}
	z80_cycles(5);
	z80_block(68);
	unk_F69C = 0xFFu;
	unk_F69C = 0u;
	saved_b = b;
	count = 0xAu;
	for (;;)
	{
		z80_block(24);
		count--;
		if (count == 0u)
			break;
		z80_cycles(5);
	}
	z80_block(37);
	z80_write8(PCM_FA28, saved_b);
	return de;
}

uint16_t sound_4E6C(uint16_t de, uint16_t channel, uint16_t channel_2, uint16_t iy)
{
	uint8_t a = 0, b = 0, c = 0, d = 0;
	uint16_t bc = 0, de_2 = 0;
	uint8_t t2 = 0, t3 = 0, t4 = 0;
	uint16_t t1 = 0;

	z80_block(113);
	channel++;
	d = CHANNEL(channel - 0x3u)->unk_03;
	t1 = (CHANNEL(channel_2)->unk_59 | ((uint32_t)CHANNEL(channel_2)->unk_5A << 8u)) - 1u;
	b = (uint8_t)(t1 >> 8);
	c = (uint8_t)t1;
	CHANNEL(channel_2)->unk_59 = c;
	CHANNEL(channel_2)->unk_5A = b;
	if ((b | c) == 0u)
	{
		z80_block(56);
		CHANNEL(channel_2)->unk_59++;
		t2 = CHANNEL(channel_2)->unk_00;
		a = t2 - d;
		if (d <= t2)
		{
			z80_block(19);
			CHANNEL(channel_2)->unk_00 = a;
		}
		z80_block(33);
		t3 = CHANNEL(channel_2)->unk_12;
		CHANNEL(channel_2)->unk_12 = t3 - 1u;
		if (t3 == 1u)
		{
			z80_block(93);
			CHANNEL(channel_2)->unk_12 = (uint8_t)(CHANNEL(channel_2)->unk_5B >> 8u);
			a = CHANNEL(channel_2)->unk_2D + CHANNEL(channel_2)->unk_5D;
			if (a >= 0x80u)
			{
				z80_block(7);
				a = 0x7Fu;
			}
			z80_block(19);
			CHANNEL(channel_2)->unk_2D = a;
		}
	}
	z80_block(37);
	a = (uint8_t)(CHANNEL(channel_2)->unk_26 >> 8u);
	if (a >> 7 != 0u)
	{
		z80_cycles(7);
		bc = ((uint32_t)b << 8) | c;
		de = (de & 0xFFu) | ((uint32_t)d << 8);
		sound_43F8(channel_2, &bc, &de, &channel, &a);
		d = (uint8_t)(de >> 8);
		b = (uint8_t)(bc >> 8);
		c = (uint8_t)bc;
	}
	z80_block(30);
	if (((CHANNEL(channel_2)->unk_02 >> 1) & 1u) == 0u)
	{
		z80_block(33);
		c = CHANNEL(channel_2)->unk_2D;
		t4 = a;
		a = t4 - c;
		if (t4 < c)
		{
			z80_block(142);
			z80_write8((uint16_t)(iy + 7u), 0u);
			a = unk_F687 & ~(unk_F684 & 0xFu);
			unk_F687 = a;
			z80_write8(PCM_FA28, a);
			CHANNEL(channel_2)->unk_01 = 0u;
			CHANNEL(channel_2)->unk_00 = 0u;
			de_2 = (de & 0xFFu) | ((uint32_t)d << 8);
			return de_2;
		}
		z80_block(17);
		if (a < 4u)
		{
			z80_block(142);
			z80_write8((uint16_t)(iy + 7u), 0u);
			a = unk_F687 & ~(unk_F684 & 0xFu);
			unk_F687 = a;
			z80_write8(PCM_FA28, a);
			CHANNEL(channel_2)->unk_01 = 0u;
			CHANNEL(channel_2)->unk_00 = 0u;
			de_2 = (de & 0xFFu) | ((uint32_t)d << 8);
			return de_2;
		}
		z80_block(18);
		if (a >> 7 != 0u)
		{
			z80_block(142);
			z80_write8((uint16_t)(iy + 7u), 0u);
			a = unk_F687 & ~(unk_F684 & 0xFu);
			unk_F687 = a;
			z80_write8(PCM_FA28, a);
			CHANNEL(channel_2)->unk_01 = 0u;
			CHANNEL(channel_2)->unk_00 = 0u;
			de_2 = (de & 0xFFu) | ((uint32_t)d << 8);
			return de_2;
		}
		z80_block(29);
		z80_write8((uint16_t)(iy + 7u), a);
	}
	else
	{
		z80_block(17);
		bc = ((uint32_t)b << 8) | c;
		de = (de & 0xFFu) | ((uint32_t)d << 8);
		sound_4CD3(channel_2, &bc, &de, &channel, &a);
		d = (uint8_t)(de >> 8);
		b = (uint8_t)(bc >> 8);
		c = (uint8_t)bc;
		z80_block(29);
		z80_write8((uint16_t)(iy + 7u), a);
	}
	z80_block(33);
	if (CHANNEL(channel_2)->unk_22 != 0u)
	{
		z80_cycles(7);
		bc = ((uint32_t)b << 8) | c;
		de = (de & 0xFFu) | ((uint32_t)d << 8);
		sound_4F82(channel_2, iy, &bc, &de, &channel);
		d = (uint8_t)(de >> 8);
		b = (uint8_t)(bc >> 8);
		c = (uint8_t)bc;
	}
	z80_block(37);
	a = CHANNEL(channel_2)->unk_2E;
	if (a >> 7 != 0u)
	{
		z80_cycles(7);
		bc = ((uint32_t)b << 8) | c;
		de = (de & 0xFFu) | ((uint32_t)d << 8);
		de = sound_4FCD(bc, de, channel, channel_2, a);
		d = (uint8_t)(de >> 8);
	}
	z80_block(53);
	if ((unk_F684 & 0xFu & z80_read8(PCM_FA29) & 0xFu) != 0u)
	{
		z80_cycles(6);
		de_2 = (de & 0xFFu) | ((uint32_t)d << 8);
		return de_2;
	}
	z80_block(38);
	a = CHANNEL(channel_2)->unk_2F & 3u;
	if (a == 1u)
	{
		z80_cycles(6);
		de_2 = (de & 0xFFu) | ((uint32_t)d << 8);
		return de_2;
	}
	z80_block(10);
	if (a == 0u)
	{
		z80_block(83);
		unk_F687 &= ~(unk_F684 & 0xFu);
		if (((CHANNEL(channel_2)->unk_02 >> 1) & 1u) != 0u)
		{
			z80_cycles(6);
			de_2 = (de & 0xFFu) | ((uint32_t)d << 8);
			return de_2;
		}
		z80_block(48);
		CHANNEL(channel_2)->unk_01 = 0u;
		CHANNEL(channel_2)->unk_00 = 0u;
		de_2 = (de & 0xFFu) | ((uint32_t)d << 8);
		return de_2;
	}
	z80_block(229);
	z80_write8((uint16_t)(iy + 2u), (uint8_t)CHANNEL(channel_2)->unk_35);
	z80_write8((uint16_t)(iy + 3u), (uint8_t)(CHANNEL(channel_2)->unk_35 >> 8u));
	z80_write8((uint16_t)(iy + 3u), CHANNEL(channel_2)->unk_37);
	z80_write8((uint16_t)(iy + 4u), CHANNEL(channel_2)->unk_38);
	a = unk_F687 | (unk_F684 & 0xFu);
	unk_F687 = a;
	z80_write8(PCM_FA28, a);
	de_2 = (de & 0xFFu) | ((uint32_t)d << 8);
	return de_2;
}

void sound_4F62(uint16_t channel, uint8_t a, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl)
{
	uint16_t bc = (uint16_t)*p_bc;
	uint16_t de = (uint16_t)*p_de;
	uint16_t hl = (uint16_t)*p_hl;
	uint8_t a_2 = 0;
	uint16_t bc_2 = 0, de_2 = 0, hl_2 = 0;

	z80_block(130);
	bc_alt = bc;
	de_alt = de;
	hl_alt = hl;
	a &= 0x7Fu;
	bc_2 = (uint8_t)(((uint32_t)a << 1) | (a >> 7));
	hl_2 = pcm_shapes_60_ADDRESS + bc_2;
	de_2 = SOUND_ROM16(hl_2);
	CHANNEL(channel)->unk_60 = de_2;
	a_2 = 0u;
	hl_2 = de_2;
	sound_4495((uint8_t)bc_2, channel, a_2, &de_2, &hl_2);
	z80_block(48);
	bc_2 = CHANNEL(channel)->unk_23;
	*p_bc = bc_2;
	*p_de = de_2;
	*p_hl = hl_2;
}

void sound_4F82(uint16_t channel, uint16_t iy, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl)
{
	uint16_t bc = (uint16_t)*p_bc;
	uint16_t de = (uint16_t)*p_de;
	uint16_t hl = (uint16_t)*p_hl;
	uint16_t bc_2 = 0, hl_2 = 0;

	z80_block(17);
	sound_4480(bc, channel, &de, &hl);
	z80_block(135);
	bc_2 = CHANNEL(channel)->unk_23;
	hl_2 = CHANNEL(channel)->unk_1D + bc_2;
	z80_write16(iy, hl_2);
	*p_bc = bc_2;
	*p_de = de;
	*p_hl = hl_2;
}

void sound_4F99(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a)
{
	uint16_t bc = (uint16_t)*p_bc;
	uint16_t de = (uint16_t)*p_de;
	uint16_t hl = (uint16_t)*p_hl;
	uint8_t a = (uint8_t)*p_a;
	uint8_t a_2 = 0;
	uint16_t bc_2 = 0, de_2 = 0, hl_2 = 0;
	uint16_t t1 = 0;

	z80_block(130);
	bc_alt = bc;
	de_alt = de;
	hl_alt = hl;
	a &= 0x7Fu;
	bc_2 = (uint8_t)(((uint32_t)a << 1) | (a >> 7));
	hl_2 = pcm_shapes_5e_ADDRESS + bc_2;
	de_2 = SOUND_ROM8(hl_2);
	hl_2++;
	de_2 |= (uint32_t)SOUND_ROM8(hl_2) << 8;
	CHANNEL(channel)->unk_5E = de_2;
	t1 = de_2;
	de_2 = hl_2;
	hl_2 = t1;
	a_2 = 0u;
	sound_440F(channel, &bc_2, &de_2, &hl_2, &a_2);
	z80_block(10);
	*p_bc = bc_2;
	*p_de = de_2;
	*p_hl = hl_2;
	*p_a = a_2;
}

void sound_4FB3(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a)
{
	uint16_t bc = (uint16_t)*p_bc;
	uint16_t de = (uint16_t)*p_de;
	uint16_t hl = (uint16_t)*p_hl;
	uint8_t a = (uint8_t)*p_a;
	uint8_t a_2 = 0, de_2 = 0;
	uint16_t bc_2 = 0, de_3 = 0, hl_2 = 0;
	uint16_t t1 = 0;

	z80_block(130);
	a &= 0x7Fu;
	bc_alt = bc;
	de_alt = de;
	hl_alt = hl;
	hl_2 = pcm_shapes_62_ADDRESS + (uint8_t)(((uint32_t)a << 1) | (a >> 7));
	de_2 = SOUND_ROM8(hl_2);
	hl_2++;
	t1 = de_2 | ((uint32_t)SOUND_ROM8(hl_2) << 8);
	de_3 = hl_2;
	hl_2 = t1;
	CHANNEL(channel)->unk_62 = hl_2;
	a_2 = 0u;
	sound_459A(channel, &bc_2, &de_3, &hl_2, &a_2);
	z80_block(10);
	*p_bc = bc_2;
	*p_de = de_3;
	*p_hl = hl_2;
	*p_a = a_2;
}

uint16_t sound_4FCD(uint16_t bc, uint16_t de, uint16_t channel, uint16_t channel_2, uint8_t a)
{
	z80_block(17);
	sound_4583(channel_2, &bc, &de, &channel, &a);
	z80_block(10);
	sound_46CF(bc, a, &de, &channel);
	return de;
}
