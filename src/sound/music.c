/**
 *    Name:        music.c
 *    Description: the FM channels' tracks: their notes, commands, voices, volumes, pitch slides and random modulation
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the Z80 sound program decompiled into C by
 *    tools/decompile_sound.py, with the names of sound_symbols.txt.
 */
#include "sound.h"

/* Runs one pass of an FM channel: reads the next byte of the channel's track, playing it as a note
   (keying the voice and setting its pitch and volume) or carrying out the track's command (volume, pan,
   key on/off, or the track's end, which releases the voice). */
uint16_t run_fm_channel(uint16_t de, uint16_t channel, uint16_t channel_2, uint8_t a)
{
	bool note_byte_fetched = false, note_is_tied = false, resume_note_stream = false, voice_change_pending = false;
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
		if (resume_note_stream || (CHANNEL(channel - 0x2u)->unk_02 & 1u) != 0u)
		{
			if (!resume_note_stream)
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
								write_fm_register(bc_2, de_2, hl, a_2);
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
						advance_channel_pitch(channel_2, &de_2, &channel);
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
						next_track_delta(bc, channel_2, &de_2, &hl);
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
						random_modulation_step(channel_2, a_2, &de_2, &hl);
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
						ramp_channel_value(channel_2, a_2, &bc, &de_2, &hl);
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
					write_fm_register(bc_2, de_2, hl, a_2);
					z80_block(28);
					c = b;
					a_2 += 8u;
					bc_2 = c;
					write_fm_register(bc_2, de_2, hl, a_2);
					z80_block(14);
					a_2 = 0u;
					bc = ((uint32_t)b << 8) | c;
					set_fx_operator_level(channel_2, a_2, &bc, &de_2, &hl);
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
					if (!resume_note_stream && ((c >> 1) & 1u) != 0u)
					{
						z80_cycles(5);
						z80_block(6);
						de_2++;
					}
					else
					{
						if (!resume_note_stream)
						{
							if (!resume_note_stream)
							{
								if (!resume_note_stream)
								{
									z80_block(33);
									CHANNEL(channel_2)->unk_02 |= 0x20u;
								}
							}
						}
						if (resume_note_stream || ((c >> 1) & 1u) == 0u)
						{
							resume_note_stream = false;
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
							write_fm_register(bc_2, de_2, hl, a_2);
							z80_block(28);
							a_2 = 8u;
							bc_2 = b;
							write_fm_register(bc_2, de_2, hl, a_2);
							z80_block(47);
							a_2 = b - 0x20u;
							bc = CHANNEL(channel_2)->unk_40;
							write_byte_when_ready(de_2, hl, &bc, &a_2);
							z80_block(43);
							a_2 += 0x10u;
							bc = CHANNEL(channel_2)->unk_41;
							write_byte_when_ready(de_2, hl, &bc, &a_2);
							z80_block(43);
							a_2 -= 8u;
							bc = CHANNEL(channel_2)->unk_42;
							write_byte_when_ready(de_2, hl, &bc, &a_2);
							z80_block(43);
							a_2 += 0x10u;
							bc = CHANNEL(channel_2)->unk_43;
							write_byte_when_ready(de_2, hl, &bc, &a_2);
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
						note_is_tied = ((CHANNEL(channel_2)->unk_02 >> 6) & 1u) != 0u;
						if (note_is_tied)
							break;
						z80_block(17);
						note_byte_fetched = a_2 < 0xD0u;
						if (note_byte_fetched)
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
							write_when_chip_ready(bc, hl, a_2);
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
							write_fm_register(bc_2, de_2, hl, a_2);
							z80_block(47);
							a_2 = c - 0x20u;
							bc = CHANNEL(channel_2)->unk_40;
							write_byte_when_ready(de_2, hl, &bc, &a_2);
							z80_block(43);
							a_2 += 0x10u;
							bc = CHANNEL(channel_2)->unk_41;
							write_byte_when_ready(de_2, hl, &bc, &a_2);
							z80_block(43);
							a_2 -= 8u;
							bc = CHANNEL(channel_2)->unk_42;
							write_byte_when_ready(de_2, hl, &bc, &a_2);
							z80_block(36);
							a_2 += 0x10u;
							bc = CHANNEL(channel_2)->unk_43;
							write_byte_when_ready(de_2, hl, &bc, &a_2);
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
							apply_track_fm_voice(channel_2, &bc, &de_2, &channel);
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
							apply_track_fm_voice(channel_2, &bc, &de_2, &channel);
							b = (uint8_t)(bc >> 8);
							c = (uint8_t)bc;
							z80_block(30);
							if (((CHANNEL(channel_2)->unk_02 >> 1) & 1u) == 0u)
							{
								z80_block(6);
								de_2++;
								continue;
							}
							voice_change_pending = true;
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
							hl = track_store_pair_after_run(bc, hl, a_2);
							z80_block(41);
							b++;
							de_2++;
							a_2 = z80_read8(de_2) | 0x80u;
							bc = (bc & 0xFFu) | ((uint32_t)b << 8);
							hl = track_store_pair_after_run(bc, hl, a_2);
							z80_block(37);
							de_2++;
							a_2 = z80_read8(de_2) & 0x7Fu;
							bc = (bc & 0xFFu) | ((uint32_t)b << 8);
							hl = track_store_pair_after_run(bc, hl, a_2);
							z80_block(44);
							de_2++;
							a_2 = z80_read8(de_2) & 3u;
							bc = (bc & 0xFFu) | 0x1B00u;
							track_store_pair_after_run(bc, hl, a_2);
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
							resume_note_stream = true;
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
							write_fm_register(bc_2, de_2, hl, a_2);
							z80_block(47);
							a_2 = b - 0x20u;
							bc = CHANNEL(channel_2)->unk_40;
							write_byte_when_ready(de_2, hl, &bc, &a_2);
							z80_block(43);
							a_2 += 0x10u;
							bc = CHANNEL(channel_2)->unk_41;
							write_byte_when_ready(de_2, hl, &bc, &a_2);
							z80_block(43);
							a_2 -= 8u;
							bc = CHANNEL(channel_2)->unk_42;
							write_byte_when_ready(de_2, hl, &bc, &a_2);
							z80_block(36);
							a_2 += 0x10u;
							bc = CHANNEL(channel_2)->unk_43;
							write_byte_when_ready(de_2, hl, &bc, &a_2);
							return de_2;
						case 0x002414u:
							z80_block(10);
							z80_block(6);
							de_2++;
							continue;
						}
						if (voice_change_pending)
							break;
						if (resume_note_stream)
							break;
						break;
					}
					if (note_is_tied)
						break;
					if (note_byte_fetched)
						break;
					if (voice_change_pending)
						break;
				} while (resume_note_stream);
				if (note_is_tied)
					break;
				if (note_byte_fetched)
					break;
				if (voice_change_pending)
					break;
				z80_block(23);
				CHANNEL(channel_2)->unk_02 |= 0x20u;
				resume_note_stream = true;
			}
		}
		if (note_is_tied || note_byte_fetched || !voice_change_pending)
		{
			if (note_is_tied || !note_byte_fetched)
			{
				if (!note_is_tied)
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
									write_when_chip_ready(bc, hl, a_2);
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
								write_fm_register(bc_2, de_2, hl, a_2);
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
							channel_next_note(channel_2, &bc, &de_2, &channel);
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
							scale_signed_difference(channel_2, &bc, &de_2, &channel, &a_2);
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
						write_fm_register(bc_2, de_2, hl, a_2);
						z80_block(21);
						a_2 += 8u;
						bc_2 = b;
						write_fm_register(bc_2, de_2, hl, a_2);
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
							write_when_chip_ready(bc, hl, a_2);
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
							de_2 = load_fm_voice(bc, de_2, hl, channel_2);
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
							de_2 = load_fm_voice(bc, de_2, hl, channel_2);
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
								hl = track_store_pair_after_run(bc, hl, a_2);
								z80_block(41);
								b++;
								de_2++;
								a_2 = z80_read8(de_2) | 0x80u;
								bc = (bc & 0xFFu) | ((uint32_t)b << 8);
								hl = track_store_pair_after_run(bc, hl, a_2);
								z80_block(37);
								de_2++;
								a_2 = z80_read8(de_2) & 0x7Fu;
								bc = (bc & 0xFFu) | ((uint32_t)b << 8);
								hl = track_store_pair_after_run(bc, hl, a_2);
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
								track_store_pair_after_run(bc, hl, a_2);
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
							write_fm_register(bc_2, de_2, hl, a_2);
							z80_block(47);
							a_2 = c - 0x20u;
							bc = CHANNEL(channel_2)->unk_08;
							write_byte_when_ready(de_2, hl, &bc, &a_2);
							z80_block(43);
							a_2 += 0x10u;
							bc = CHANNEL(channel_2)->unk_09;
							write_byte_when_ready(de_2, hl, &bc, &a_2);
							z80_block(43);
							a_2 -= 8u;
							bc = CHANNEL(channel_2)->unk_0A;
							write_byte_when_ready(de_2, hl, &bc, &a_2);
							z80_block(43);
							a_2 += 0x10u;
							bc = CHANNEL(channel_2)->unk_0B;
							write_byte_when_ready(de_2, hl, &bc, &a_2);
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
							write_fm_register(bc_2, de_2, hl, a_2);
							z80_block(85);
							CHANNEL(channel_2)->unk_01 = count;
							CHANNEL(channel_2)->unk_00 = count;
							a_2 = c - 0x20u;
							bc = CHANNEL(channel_2)->unk_08;
							write_byte_when_ready(de_2, hl, &bc, &a_2);
							z80_block(43);
							a_2 += 0x10u;
							bc = CHANNEL(channel_2)->unk_09;
							write_byte_when_ready(de_2, hl, &bc, &a_2);
							z80_block(43);
							a_2 -= 8u;
							bc = CHANNEL(channel_2)->unk_0A;
							write_byte_when_ready(de_2, hl, &bc, &a_2);
							z80_block(36);
							a_2 += 0x10u;
							bc = CHANNEL(channel_2)->unk_0B;
							write_byte_when_ready(de_2, hl, &bc, &a_2);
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
					a_2 = write_when_chip_ready(bc, hl, a_2);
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
						write_register_fast_release(bc, hl, &de_2, &a_2);
						z80_block(24);
						a_2 += 0x10u;
						bc = ((uint32_t)b << 8) | c;
						write_register_fast_release(bc, hl, &de_2, &a_2);
						z80_block(24);
						a_2 -= 8u;
						bc = ((uint32_t)b << 8) | c;
						write_register_fast_release(bc, hl, &de_2, &a_2);
						z80_block(24);
						a_2 += 0x10u;
						bc = ((uint32_t)b << 8) | c;
						write_register_fast_release(bc, hl, &de_2, &a_2);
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
						write_fm_register(bc_2, de_2, hl, a_2);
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
						channel_next_note(channel_2, &bc, &de_2, &hl);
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
						sound_channel_note_on(bc, channel_2, a_2, &de_2, &hl);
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
					write_fm_register(bc_2, de_2, hl, a_2);
					z80_block(28);
					a_2 += 8u;
					bc_2 = b;
					write_fm_register(bc_2, de_2, hl, a_2);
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
						set_channel_operator_volume(channel_2, a_2, &bc, &de_2, &hl);
						b = (uint8_t)(bc >> 8);
					}
					z80_block(86);
					CHANNEL(channel_2)->unk_02 = b & ~0xCu;
					a_2 = unk_F683 - 0x20u;
					bc_2 = CHANNEL(channel_2)->unk_08;
					write_fm_register(bc_2, de_2, hl, a_2);
					z80_block(43);
					a_2 += 0x10u;
					bc_2 = CHANNEL(channel_2)->unk_09;
					write_fm_register(bc_2, de_2, hl, a_2);
					z80_block(43);
					a_2 -= 8u;
					bc_2 = CHANNEL(channel_2)->unk_0A;
					write_fm_register(bc_2, de_2, hl, a_2);
					z80_block(43);
					a_2 += 0x10u;
					bc_2 = CHANNEL(channel_2)->unk_0B;
					write_fm_register(bc_2, de_2, hl, a_2);
					z80_block(35);
					c = (a_2 + 8u) | 0x78u;
					a_2 = 8u;
					bc_2 = c;
					write_fm_register(bc_2, de_2, hl, a_2);
					return de_2;
				}
			}
			do
			{
				if (!note_byte_fetched)
				{
					note_is_tied = false;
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
					if (!note_byte_fetched)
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
							next_track_delta(bc, channel_2, &de_2, &channel);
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
							random_modulation_step(channel_2, a_2, &de_2, &channel);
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
							begin_slow_release(channel_2, a_2, &bc, &de_2, &hl);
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
						write_fm_register(bc_2, de_2, hl, a_2);
						z80_block(28);
						c = b;
						a_2 += 8u;
						bc_2 = c;
						write_fm_register(bc_2, de_2, hl, a_2);
						z80_block(40);
						a_2 = CHANNEL(channel_2)->unk_02;
						b = a_2;
						t67 = a_2 & 0xCu;
						a_2 = t67;
						if (t67 != 0u)
						{
							z80_cycles(7);
							bc = ((uint32_t)b << 8) | c;
							set_fx_operator_level(channel_2, a_2, &bc, &de_2, &hl);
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
							write_fm_register(bc_2, de_2, hl, a_2);
							z80_block(43);
							a_2 += 0x10u;
							bc_2 = CHANNEL(channel_2)->unk_41;
							write_fm_register(bc_2, de_2, hl, a_2);
							z80_block(43);
							a_2 -= 8u;
							bc_2 = CHANNEL(channel_2)->unk_42;
							write_fm_register(bc_2, de_2, hl, a_2);
							z80_block(43);
							a_2 += 0x10u;
							bc_2 = CHANNEL(channel_2)->unk_43;
							write_fm_register(bc_2, de_2, hl, a_2);
							z80_block(35);
							c = (a_2 + 8u) | 0x78u;
							a_2 = 8u;
							bc_2 = c;
							write_fm_register(bc_2, de_2, hl, a_2);
							return de_2;
						}
						z80_block(35);
						CHANNEL(channel_2)->unk_02 &= 0x7Fu;
						z80_block(79);
						CHANNEL(channel_2)->unk_02 &= 0xDFu;
						a_2 = unk_F683 - 0x20u;
						bc_2 = CHANNEL(channel_2)->unk_40;
						write_fm_register(bc_2, de_2, hl, a_2);
						z80_block(43);
						a_2 += 0x10u;
						bc_2 = CHANNEL(channel_2)->unk_41;
						write_fm_register(bc_2, de_2, hl, a_2);
						z80_block(43);
						a_2 -= 8u;
						bc_2 = CHANNEL(channel_2)->unk_42;
						write_fm_register(bc_2, de_2, hl, a_2);
						z80_block(43);
						a_2 += 0x10u;
						bc_2 = CHANNEL(channel_2)->unk_43;
						write_fm_register(bc_2, de_2, hl, a_2);
						z80_block(35);
						c = (a_2 + 8u) | 0x78u;
						a_2 = 8u;
						bc_2 = c;
						write_fm_register(bc_2, de_2, hl, a_2);
						return de_2;
					}
					note_byte_fetched = false;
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
						note_is_tied = true;
					}
					if (note_is_tied)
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
			} while (note_is_tied);
		}
		voice_change_pending = false;
		z80_block(10);
		z80_block(23);
		CHANNEL(channel_2)->unk_02 |= 0x20u;
		resume_note_stream = true;
	}
}

/* Unused: copies an FM voice's four operator release rates into the sound channel's release-rate fields,
   exactly as the track command that carries them does. */
void copy_fm_voice_release_rates(uint8_t bc, uint16_t de, uint16_t hl, uint16_t ix)
{
	uint8_t a = 0;
	uint16_t bc_2 = 0;

	z80_block(47);
	a = bc - 0x20u;
	bc_2 = z80_read8((uint16_t)(ix + 8u));
	write_byte_when_ready(de, hl, &bc_2, &a);
	z80_block(43);
	a += 0x10u;
	bc_2 = z80_read8((uint16_t)(ix + 9u));
	write_byte_when_ready(de, hl, &bc_2, &a);
	z80_block(43);
	a -= 8u;
	bc_2 = z80_read8((uint16_t)(ix + 0xAu));
	write_byte_when_ready(de, hl, &bc_2, &a);
	z80_block(36);
	a += 0x10u;
	bc_2 = z80_read8((uint16_t)(ix + 0xBu));
	write_byte_when_ready(de, hl, &bc_2, &a);
}

/* Walks a channel's track to its next note, skipping rests, applying the length, loop and rewind bytes,
   and turning the note into the channel's pitch step. */
void channel_next_note(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl)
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

/* Marks the channel as playing and then starts its note, passing the note's arguments on to the routine
   that keys the voice. */
void sound_channel_note_on(uint16_t bc, uint16_t channel, uint8_t a, uint16_t *p_de, uint16_t *p_hl)
{
	uint16_t de = (uint16_t)*p_de;
	uint16_t hl = (uint16_t)*p_hl;

	z80_block(19);
	CHANNEL(channel)->unk_51 = 1u;
	*p_de = de;
	*p_hl = hl;
	scale_signed_difference(channel, &bc, p_de, p_hl, &a);
}

/* Computes the signed step a channel takes toward its target by multiplying the distance between its
   current and target values by a fraction, forcing a nonzero step and gating it on the channel's active
   flag. */
void scale_signed_difference(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a)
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

/* Writes the channel's volume to the YM2151 operators the voice's algorithm's carrier mask selects,
   taking the value from the track's three bytes and the channel's state. */
void set_channel_operator_volume(uint16_t channel, uint8_t a, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl)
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
		bc_3 = fm_write_register_and_clear(bc_3, hl_2, a_2);
		z80_block(24);
		a_2 -= 8u;
		bc_3 = fm_write_register_and_clear(bc_3, hl_2, a_2);
		z80_block(24);
		a_2 -= 8u;
		bc_3 = fm_write_register_and_clear(bc_3, hl_2, a_2);
		z80_block(24);
		a_2 -= 8u;
		bc_3 = fm_write_register_and_clear(bc_3, hl_2, a_2);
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
			fm_operator_level_step(hl_2, &bc_3, &de_2, &a_2);
			b = (uint8_t)(bc_3 >> 8);
			z80_block(28);
			t8 = a_2;
			a_2 = a_alt;
			a_alt = t8;
			a_2 -= 8u;
			bc_3 = ((uint32_t)b << 8) | c;
			fm_operator_level_step(hl_2, &bc_3, &de_2, &a_2);
			b = (uint8_t)(bc_3 >> 8);
			z80_block(28);
			t9 = a_2;
			a_2 = a_alt;
			a_alt = t9;
			a_2 -= 8u;
			bc_3 = ((uint32_t)b << 8) | c;
			fm_operator_level_step(hl_2, &bc_3, &de_2, &a_2);
			b = (uint8_t)(bc_3 >> 8);
			z80_block(28);
			t10 = a_2;
			a_2 = a_alt;
			a_alt = t10;
			a_2 -= 8u;
			bc_3 = ((uint32_t)b << 8) | c;
			fm_operator_level_step(hl_2, &bc_3, &de_2, &a_2);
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
			wait_ready_and_write_value(bc_2, hl_2, &de_2, &a_2);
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
				wait_ready_and_write_value(bc_2, hl_2, &de_2, &a_2);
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
					wait_ready_and_write_value(bc_2, hl_2, &de_2, &a_2);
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
						wait_ready_and_write_value(bc_2, hl_2, &de_2, &a_2);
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

/* Reads the voice number that follows the track's command byte and writes that FM voice's operator
   settings (connection, detune/multiple, attack, decay, release and total levels) into the record of the
   YM2151 channel the track plays on, so its notes sound with that voice. */
uint16_t load_fm_voice(uint16_t bc, uint16_t de, uint16_t hl, uint16_t channel)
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
	a = fm_chip_byte_write(bc_2, de_2, hl_2, a);
	z80_block(58);
	t1 = a;
	a = a_alt & 0x3Fu;
	CHANNEL(channel)->unk_28 = a;
	t2 = a;
	a_alt = t2;
	a = t1 + 0x20u;
	fm_voice_write_byte(de_2, hl_2, &bc_2, &a);
	z80_block(47);
	CHANNEL(channel)->unk_2C = a;
	t3 = a;
	a = a_alt;
	a_alt = t3;
	a += 0x40u;
	apply_next_voice_byte(de_2, hl_2, &bc_2, &a);
	z80_block(24);
	a += 0x20u;
	apply_next_voice_byte(de_2, hl_2, &bc_2, &a);
	z80_block(24);
	a += 0x20u;
	fm_voice_write_byte(de_2, hl_2, &bc_2, &a);
	z80_block(47);
	CHANNEL(channel)->unk_08 = a;
	t4 = a;
	a = a_alt;
	a_alt = t4;
	a -= 0x70u;
	fm_voice_write_byte(de_2, hl_2, &bc_2, &a);
	z80_block(47);
	CHANNEL(channel)->unk_2A = a;
	t5 = a;
	a = a_alt;
	a_alt = t5;
	a += 0x40u;
	apply_next_voice_byte(de_2, hl_2, &bc_2, &a);
	z80_block(24);
	a += 0x20u;
	apply_next_voice_byte(de_2, hl_2, &bc_2, &a);
	z80_block(24);
	a += 0x20u;
	fm_voice_write_byte(de_2, hl_2, &bc_2, &a);
	z80_block(47);
	CHANNEL(channel)->unk_09 = a;
	t6 = a;
	a = a_alt;
	a_alt = t6;
	a += 0x78u;
	fm_voice_write_byte(de_2, hl_2, &bc_2, &a);
	z80_block(47);
	CHANNEL(channel)->unk_2B = a;
	t7 = a;
	a = a_alt;
	a_alt = t7;
	a += 0x40u;
	apply_next_voice_byte(de_2, hl_2, &bc_2, &a);
	z80_block(24);
	a += 0x20u;
	apply_next_voice_byte(de_2, hl_2, &bc_2, &a);
	z80_block(24);
	a += 0x20u;
	fm_voice_write_byte(de_2, hl_2, &bc_2, &a);
	z80_block(47);
	CHANNEL(channel)->unk_0A = a;
	t8 = a;
	a = a_alt;
	a_alt = t8;
	a -= 0x70u;
	fm_voice_write_byte(de_2, hl_2, &bc_2, &a);
	z80_block(47);
	CHANNEL(channel)->unk_29 = a;
	t9 = a;
	a = a_alt;
	a_alt = t9;
	a += 0x40u;
	apply_next_voice_byte(de_2, hl_2, &bc_2, &a);
	z80_block(24);
	a += 0x20u;
	apply_next_voice_byte(de_2, hl_2, &bc_2, &a);
	z80_block(24);
	a += 0x20u;
	fm_voice_write_byte(de_2, hl_2, &bc_2, &a);
	z80_block(33);
	CHANNEL(channel)->unk_0B = a;
	bc_alt = bc_2;
	t10 = de_2;
	de_2 = de_alt;
	de_alt = t10;
	hl_alt = hl_2;
	return de_2;
}

/* Slides a channel's pitch by a fixed step every time the channel's interval expires, reloading that
   interval, which is how a track bends or wavers a note at its own rate. */
void advance_channel_pitch(uint16_t channel, uint16_t *p_de, uint16_t *p_hl)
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

/* Counts a channel's tick down and, when it runs out, sets the ticks from the given value and writes two
   random bytes, chosen by the channel's mask, into the channel's parameter, so the parameter drifts
   randomly. */
void random_modulation_step(uint16_t channel, uint8_t a, uint16_t *p_de, uint16_t *p_hl)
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

/* Reads the next delta from a channel's track, skipping loop and repeat markers and stepping back on the
   end marker, then returns it with the delta multiplied by the channel's repeat count. */
void next_track_delta(uint16_t bc, uint16_t channel, uint16_t *p_de, uint16_t *p_hl)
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

/* Sets a channel's release attenuation step to its gentlest value and hands the effect command's
   arguments on to the release handler, so the voice fades out slowly. */
void begin_slow_release(uint16_t channel, uint8_t a, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl)
{
	uint16_t bc = (uint16_t)*p_bc;
	uint16_t de = (uint16_t)*p_de;
	uint16_t hl = (uint16_t)*p_hl;

	z80_block(19);
	CHANNEL(channel)->unk_5D = 1u;
	*p_bc = bc;
	*p_de = de;
	*p_hl = hl;
	ramp_channel_value(channel, a, p_bc, p_de, p_hl);
}

/* Moves a channel's stored value one step toward a target value with a signed shift-and-add, clearing
   the channel's busy flag once it arrives. */
void ramp_channel_value(uint16_t channel, uint8_t a, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl)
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

/* It sets an effect's voice volume by writing the level to the FM operators the voice's algorithm routes
   to the output, taking the algorithm from the voice's data and the operators from the effect's carrier
   mask. */
void set_fx_operator_level(uint16_t channel, uint8_t a, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl)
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
		bc_3 = fm_write_register_and_clear(bc_3, hl_2, a_2);
		z80_block(24);
		a_2 -= 8u;
		bc_3 = fm_write_register_and_clear(bc_3, hl_2, a_2);
		z80_block(24);
		a_2 -= 8u;
		bc_3 = fm_write_register_and_clear(bc_3, hl_2, a_2);
		z80_block(24);
		a_2 -= 8u;
		bc_3 = fm_write_register_and_clear(bc_3, hl_2, a_2);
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
			fm_operator_level_step(hl_2, &bc_3, &de_2, &a_2);
			b = (uint8_t)(bc_3 >> 8);
			z80_block(28);
			t13 = a_2;
			a_2 = a_alt;
			a_alt = t13;
			a_2 -= 8u;
			bc_3 = ((uint32_t)b << 8) | c;
			fm_operator_level_step(hl_2, &bc_3, &de_2, &a_2);
			b = (uint8_t)(bc_3 >> 8);
			z80_block(28);
			t14 = a_2;
			a_2 = a_alt;
			a_alt = t14;
			a_2 -= 8u;
			bc_3 = ((uint32_t)b << 8) | c;
			fm_operator_level_step(hl_2, &bc_3, &de_2, &a_2);
			b = (uint8_t)(bc_3 >> 8);
			z80_block(28);
			t15 = a_2;
			a_2 = a_alt;
			a_alt = t15;
			a_2 -= 8u;
			bc_3 = ((uint32_t)b << 8) | c;
			fm_operator_level_step(hl_2, &bc_3, &de_2, &a_2);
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
			wait_ready_and_write_value(bc_2, hl_2, &de_2, &a_2);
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
				wait_ready_and_write_value(bc_2, hl_2, &de_2, &a_2);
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
					wait_ready_and_write_value(bc_2, hl_2, &de_2, &a_2);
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
						wait_ready_and_write_value(bc_2, hl_2, &de_2, &a_2);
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

/* Reads the voice number a track's pointer names, looks it up in the effects' FM voice table and applies
   it to the effect's FM channel, writing the operators' settings to the chip and to the channel's
   record. */
void apply_track_fm_voice(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl)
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
	a = fm_voice_write_register(bc_2, de_2, hl_2, a);
	z80_block(58);
	t1 = a;
	a = a_alt & 0x3Fu;
	CHANNEL(channel)->unk_2F = a;
	t2 = a;
	a_alt = t2;
	a = t1 + 0x20u;
	fm_voice_write_byte(de_2, hl_2, &bc_2, &a);
	z80_block(47);
	CHANNEL(channel)->unk_33 = a;
	t3 = a;
	a = a_alt;
	a_alt = t3;
	a += 0x40u;
	apply_next_voice_byte(de_2, hl_2, &bc_2, &a);
	z80_block(24);
	a += 0x20u;
	apply_next_voice_byte(de_2, hl_2, &bc_2, &a);
	z80_block(24);
	a += 0x20u;
	fm_voice_write_byte(de_2, hl_2, &bc_2, &a);
	z80_block(47);
	CHANNEL(channel)->unk_40 = a;
	t4 = a;
	a = a_alt;
	a_alt = t4;
	a -= 0x70u;
	fm_voice_write_byte(de_2, hl_2, &bc_2, &a);
	z80_block(47);
	CHANNEL(channel)->unk_31 = a;
	t5 = a;
	a = a_alt;
	a_alt = t5;
	a += 0x40u;
	apply_next_voice_byte(de_2, hl_2, &bc_2, &a);
	z80_block(24);
	a += 0x20u;
	apply_next_voice_byte(de_2, hl_2, &bc_2, &a);
	z80_block(24);
	a += 0x20u;
	fm_voice_write_byte(de_2, hl_2, &bc_2, &a);
	z80_block(47);
	CHANNEL(channel)->unk_41 = a;
	t6 = a;
	a = a_alt;
	a_alt = t6;
	a += 0x78u;
	fm_voice_write_byte(de_2, hl_2, &bc_2, &a);
	z80_block(47);
	CHANNEL(channel)->unk_32 = a;
	t7 = a;
	a = a_alt;
	a_alt = t7;
	a += 0x40u;
	apply_next_voice_byte(de_2, hl_2, &bc_2, &a);
	z80_block(24);
	a += 0x20u;
	apply_next_voice_byte(de_2, hl_2, &bc_2, &a);
	z80_block(24);
	a += 0x20u;
	fm_voice_write_byte(de_2, hl_2, &bc_2, &a);
	z80_block(47);
	CHANNEL(channel)->unk_42 = a;
	t8 = a;
	a = a_alt;
	a_alt = t8;
	a -= 0x70u;
	fm_voice_write_byte(de_2, hl_2, &bc_2, &a);
	z80_block(47);
	CHANNEL(channel)->unk_30 = a;
	t9 = a;
	a = a_alt;
	a_alt = t9;
	a += 0x40u;
	apply_next_voice_byte(de_2, hl_2, &bc_2, &a);
	z80_block(24);
	a += 0x20u;
	apply_next_voice_byte(de_2, hl_2, &bc_2, &a);
	z80_block(24);
	a += 0x20u;
	fm_voice_write_byte(de_2, hl_2, &bc_2, &a);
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
