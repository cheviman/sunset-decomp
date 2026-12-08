/**
 *    Name:        main.c
 *    Description: the program's frame: the reset, the interrupts, sound_main and its main loop, the silence of every channel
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
	write_when_ready(bc, de, hl, a);
	z80_block(31);
	a = 0x12u;
	bc = 0xF2u;
	write_when_ready(bc, de, hl, a);
	z80_block(31);
	a = 0x14u;
	bc = 0x2Au;
	write_when_ready(bc, de, hl, a);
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

/* Stops every sound: keeps the K053260's ongoing loops, clears the channels' records and the music's
   state, keys every YM2151 channel off and silences its operators. */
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
	write_fm_register(bc, de, hl, a);
	z80_block(21);
	c++;
	bc = c;
	write_fm_register(bc, de, hl, a);
	z80_block(21);
	c++;
	bc = c;
	write_fm_register(bc, de, hl, a);
	z80_block(21);
	c++;
	bc = c;
	write_fm_register(bc, de, hl, a);
	z80_block(21);
	c++;
	bc = c;
	write_fm_register(bc, de, hl, a);
	z80_block(21);
	c++;
	bc = c;
	write_fm_register(bc, de, hl, a);
	z80_block(21);
	c++;
	bc = c;
	write_fm_register(bc, de, hl, a);
	z80_block(21);
	bc = (uint8_t)(c + 1u);
	write_fm_register(bc, de, hl, a);
	z80_block(37);
	a = CHANNEL(FM_0)->unk_08;
	bc_2 = 0xDF00u;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_0)->unk_09;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_0)->unk_0A;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_0)->unk_0B;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_1)->unk_08;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_1)->unk_09;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_1)->unk_0A;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_1)->unk_0B;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_2)->unk_08;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_2)->unk_09;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_2)->unk_0A;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_2)->unk_0B;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_3)->unk_08;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_3)->unk_09;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_3)->unk_0A;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_3)->unk_0B;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_4)->unk_08;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_4)->unk_09;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_4)->unk_0A;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_4)->unk_0B;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_5)->unk_08;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_5)->unk_09;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_5)->unk_0A;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_5)->unk_0B;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_6)->unk_08;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_6)->unk_09;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_6)->unk_0A;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_6)->unk_0B;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_7)->unk_08;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_7)->unk_09;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_7)->unk_0A;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_7)->unk_0B;
	fm_write_when_ready(de, hl, &bc_2, &a);
	b = (uint8_t)(bc_2 >> 8);
	z80_block(31);
	a = 0x38u;
	c = 0u;
	bc = 0u;
	write_fm_register(bc, de, hl, a);
	z80_block(21);
	a++;
	bc = c;
	write_fm_register(bc, de, hl, a);
	z80_block(21);
	a++;
	bc = c;
	write_fm_register(bc, de, hl, a);
	z80_block(21);
	a++;
	bc = c;
	write_fm_register(bc, de, hl, a);
	z80_block(21);
	a++;
	bc = c;
	write_fm_register(bc, de, hl, a);
	z80_block(21);
	a++;
	bc = c;
	write_fm_register(bc, de, hl, a);
	z80_block(21);
	a++;
	bc = c;
	write_fm_register(bc, de, hl, a);
	z80_block(21);
	a++;
	bc = c;
	write_fm_register(bc, de, hl, a);
	z80_block(10);
	bc_2 = ((uint32_t)b << 8) | c;
	*p_bc = bc_2;
	*p_de = de;
}

/* Clears every channel's note and key state, re-sends the YM2151 voice registers and releases the FM
   voices and the PCM voices, silencing all channels; the main loop runs it every 32 or 16 passes. */
uint16_t silence_all_channels(void)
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
	write_fm_register(bc, de, hl, a);
	z80_block(21);
	c++;
	bc = c;
	write_fm_register(bc, de, hl, a);
	z80_block(21);
	c++;
	bc = c;
	write_fm_register(bc, de, hl, a);
	z80_block(21);
	c++;
	bc = c;
	write_fm_register(bc, de, hl, a);
	z80_block(21);
	c++;
	bc = c;
	write_fm_register(bc, de, hl, a);
	z80_block(21);
	c++;
	bc = c;
	write_fm_register(bc, de, hl, a);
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
		write_fm_register(bc, de, hl, a);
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
			write_fm_register(bc, de, hl, a);
		}
	}
	z80_block(37);
	a = CHANNEL(FM_0)->unk_08;
	bc_2 = 0xDF00u;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_0)->unk_09;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_0)->unk_0A;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_0)->unk_0B;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_1)->unk_08;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_1)->unk_09;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_1)->unk_0A;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_1)->unk_0B;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_2)->unk_08;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_2)->unk_09;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_2)->unk_0A;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_2)->unk_0B;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_3)->unk_08;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_3)->unk_09;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_3)->unk_0A;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_3)->unk_0B;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_4)->unk_08;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_4)->unk_09;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_4)->unk_0A;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_4)->unk_0B;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_5)->unk_08;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_5)->unk_09;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_5)->unk_0A;
	fm_write_when_ready(de, hl, &bc_2, &a);
	z80_block(30);
	a = CHANNEL(FM_5)->unk_0B;
	fm_write_when_ready(de, hl, &bc_2, &a);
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
		fm_write_when_ready(de, hl, &bc_2, &a);
		z80_block(30);
		a = CHANNEL(FM_6)->unk_09;
		fm_write_when_ready(de, hl, &bc_2, &a);
		z80_block(30);
		a = CHANNEL(FM_6)->unk_0A;
		fm_write_when_ready(de, hl, &bc_2, &a);
		z80_block(30);
		a = CHANNEL(FM_6)->unk_0B;
		fm_write_when_ready(de, hl, &bc_2, &a);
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
			fm_write_when_ready(de, hl, &bc_2, &a);
			z80_block(30);
			a = CHANNEL(FM_7)->unk_09;
			fm_write_when_ready(de, hl, &bc_2, &a);
			z80_block(30);
			a = CHANNEL(FM_7)->unk_0A;
			fm_write_when_ready(de, hl, &bc_2, &a);
			z80_block(30);
			a = CHANNEL(FM_7)->unk_0B;
			fm_write_when_ready(de, hl, &bc_2, &a);
		}
	}
	z80_block(31);
	a = 0x38u;
	c = 0u;
	bc = 0u;
	write_fm_register(bc, de, hl, a);
	z80_block(21);
	a++;
	bc = c;
	write_fm_register(bc, de, hl, a);
	z80_block(21);
	a++;
	bc = c;
	write_fm_register(bc, de, hl, a);
	z80_block(21);
	a++;
	bc = c;
	write_fm_register(bc, de, hl, a);
	z80_block(21);
	a++;
	bc = c;
	write_fm_register(bc, de, hl, a);
	z80_block(21);
	a++;
	bc = c;
	write_fm_register(bc, de, hl, a);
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
	write_fm_register(bc, de, hl, a);
	z80_block(21);
	a++;
	bc = c;
	write_fm_register(bc, de, hl, a);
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
	write_fm_register(bc, de, hl, a);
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
				de = silence_all_channels();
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
	de = run_fm_channel(de, channel, channel_2, a);
	z80_block(48);
	a = 1u;
	channel_2 = FM_1;
	channel = 0xF081u;
	de = run_fm_channel(de, channel, channel_2, a);
	z80_block(48);
	a = 2u;
	channel_2 = FM_2;
	channel = 0xF101u;
	de = run_fm_channel(de, channel, channel_2, a);
	z80_block(48);
	a = 3u;
	channel_2 = FM_3;
	channel = 0xF181u;
	de = run_fm_channel(de, channel, channel_2, a);
	z80_block(48);
	a = 4u;
	channel_2 = FM_4;
	channel = 0xF201u;
	de = run_fm_channel(de, channel, channel_2, a);
	z80_block(48);
	a = 5u;
	channel_2 = FM_5;
	channel = 0xF281u;
	de = run_fm_channel(de, channel, channel_2, a);
	z80_block(48);
	a = 6u;
	channel_2 = FM_6;
	channel = unk_F301_ADDRESS;
	de = run_fm_channel(de, channel, channel_2, a);
	z80_block(48);
	a = 7u;
	channel_2 = FM_7;
	channel = unk_F381_ADDRESS;
	de = run_fm_channel(de, channel, channel_2, a);
	z80_block(81);
	unk_F683 = 0u;
	unk_F684 = 0x11u;
	channel_2 = PCM_0;
	channel = 0xF401u;
	iy = 0xFA08u;
	de = pcm_voice_update(de, channel, channel_2, iy);
	z80_block(81);
	unk_F683 = 1u;
	unk_F684 = 0x22u;
	channel_2 = PCM_1;
	channel = 0xF481u;
	iy = 0xFA10u;
	de = pcm_voice_update(de, channel, channel_2, iy);
	z80_block(81);
	unk_F683 = 2u;
	unk_F684 = 0x44u;
	channel_2 = PCM_2;
	iy = 0xFA18u;
	channel = 0xF501u;
	de = pcm_voice_update(de, channel, channel_2, iy);
	z80_block(81);
	unk_F683 = 3u;
	unk_F684 = 0x88u;
	channel_2 = PCM_3;
	iy = 0xFA20u;
	channel = unk_F581_ADDRESS;
	de = pcm_voice_update(de, channel, channel_2, iy);
	z80_block(81);
	unk_F683 = 2u;
	unk_F684 = 0x88u;
	channel = unk_F601_ADDRESS;
	iy = 0xFA20u;
	ix = PCM_SOUND_CHANNEL;
	pcm_sound_next_channel(de, channel, ix, iy);
	z80_block(77);
	hl = unk_F68B + 1u;
	unk_F68B = hl;
	if (hl != 0xB3Cu)
		return;
	z80_block(36);
	unk_F68B = random_bytes_ADDRESS;
}
