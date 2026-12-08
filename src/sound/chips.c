/**
 *    Name:        chips.c
 *    Description: the YM2151's register writes, each after the chip's busy flag, and the voices' operators
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the Z80 sound program decompiled into C by
 *    tools/decompile_sound.py, with the names of sound_symbols.txt.
 */
#include "sound.h"

/* Sends a byte to the sound chip and waits for its busy flag to clear before the next write, handing the
   call to the alternate handler while the chip is still busy. */
void write_when_ready(uint8_t bc, uint16_t de, uint16_t hl, uint8_t a)
{
	z80_block(22);
	if (z80_read8(hl) >> 7 != 0u)
	{
		write_fm_register(bc, de, hl, a);
		return;
	}
	z80_block(24);
	z80_write8(de, a);
	short_wait();
	z80_block(17);
	short_wait();
	z80_block(17);
	short_wait();
	z80_block(17);
	short_wait();
	z80_block(17);
	short_wait();
	do
	{
		z80_block(22);
	} while (z80_read8(hl) >> 7 != 0u);
	z80_block(24);
	z80_write8(hl, bc);
	short_wait();
	z80_block(17);
	short_wait();
	z80_block(17);
	short_wait();
	z80_block(17);
	short_wait();
	z80_block(17);
	short_wait();
	z80_block(10);
}

/* Waits a fixed number of cycles and nothing else: a plain delay the sound program's routines call,
   touching no channel, voice, note, track, command or effect. */
void short_wait(void)
{
	z80_block(50);
}

/* Steps to the next byte of the voice being loaded, waits for the YM2151 to be free, selects the
   register it was given, waits again and writes that byte with its release rate at the fastest (its low
   four bits set). */
void write_register_fast_release(uint16_t bc, uint16_t hl, uint16_t *p_de, uint8_t *p_a)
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

/* Waits for the FM chip's busy flag to clear, sends it a register number, waits again and then sends
   that register's value, the way the music's channels and effects are programmed. */
void write_fm_register(uint8_t bc, uint16_t de, uint16_t hl, uint8_t a)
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

/* It walks a track forward past its note and command bytes to the next duration byte, writes a value
   just before it and a second value on it, and hands back the pointer one byte earlier. */
uint16_t track_store_pair_after_run(uint16_t bc, uint16_t hl, uint8_t a)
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

/* Sends a byte to the sound chip only once it signals it is free, then puts the mark back so the next
   write can be made. */
void write_byte_when_ready(uint16_t de, uint16_t hl, uint16_t *p_bc, uint8_t *p_a)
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

/* Steps to the next byte of the FM voice a channel is loading and applies it, so the voice is written
   into the YM2151 one byte at a time. */
void apply_next_voice_byte(uint16_t de, uint16_t hl, uint16_t *p_bc, uint8_t *p_a)
{
	uint16_t bc = (uint16_t)*p_bc;
	uint8_t a = (uint8_t)*p_a;

	z80_block(6);
	bc++;
	a = fm_voice_write_register(bc, de, hl, a);
	*p_bc = bc;
	*p_a = a;
}

/* Writes one register of an FM voice to the YM2151, waiting for the chip to be ready, taking the
   register number and the voice's next byte, and keeping the register number for the next write. */
uint8_t fm_voice_write_register(uint16_t bc, uint16_t de, uint16_t hl, uint8_t a)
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

/* Unused: steps one byte further into an FM voice's definition, the byte the voice writer reads next
   while setting that voice up on the FM chip. */
void advance_fm_voice_byte(uint16_t bc, uint16_t de, uint16_t hl, uint8_t a)
{
	z80_block(6);
	bc++;
	fm_chip_byte_write(bc, de, hl, a);
}

/* Waits for the FM chip to be ready and then writes a byte to it, the step the FM voice loaders use when
   they set a music or effect voice's operators up. */
uint8_t fm_chip_byte_write(uint16_t bc, uint16_t de, uint16_t hl, uint8_t a)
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

/* Waits until the FM chip is ready, then hands it one of an FM voice's settings and the next setting to
   change, stepping through the voice's bytes so an effect or a music channel can be given its voice. */
void fm_voice_write_byte(uint16_t de, uint16_t hl, uint16_t *p_bc, uint8_t *p_a)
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

/* Waits for the FM sound chip to signal it is ready, then sends it the value held for it and refreshes
   the copy the driver keeps of that setting. */
void write_fm_chip_when_ready(uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a)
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

/* Waits until the FM chip is free, then writes a register number and a value to it, advancing the
   register number and the value it keeps for the caller. */
void fm_write_when_ready(uint16_t de, uint16_t hl, uint16_t *p_bc, uint8_t *p_a)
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

/* Waits for the sound chip's ready flag to clear before each of two writes, sending the value it was
   given and then the value it had kept from the previous call, so a channel's stored pair of values
   stays in step with the chip. */
uint8_t write_when_chip_ready(uint16_t bc, uint16_t hl, uint8_t a)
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

/* Waits for the sound chip to signal it is ready, sends it the value held by the caller, then computes
   the next value from the track's data byte plus a fixed offset, caps it at 127 and stores it back to
   the polled location. */
void wait_ready_and_write_value(uint8_t bc, uint16_t hl, uint16_t *p_de, uint8_t *p_a)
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

/* Adds the given step to an FM operator's stored level, clamped at its maximum, only when the mask says
   that operator takes it, writes the result to the chip and back to the copy, and advances the mask one
   operator per call. */
void fm_operator_level_step(uint16_t hl, uint16_t *p_bc, uint16_t *p_de, uint8_t *p_a)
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

/* Writes a YM2151 register and, when the caller's bitmask bit is set, clears the channel's pending flag. */
uint16_t fm_write_register_and_clear(uint16_t bc, uint16_t hl, uint8_t a)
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
