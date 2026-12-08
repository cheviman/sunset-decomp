/**
 *    Name:        commands.c
 *    Description: the 68000's sound commands: their dispatch and the starts of the music's and the effects' tracks
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the Z80 sound program decompiled into C by
 *    tools/decompile_sound.py, with the names of sound_symbols.txt.
 */
#include "sound.h"

/* Handles a command of the 68000: 0 stops everything (stop_everything); 01-71 start a sound, the music's
   or an effect's, on the channel its kind names (FM or PCM), unless one of a higher priority is playing
   there; 72-7F do nothing; FA clears the flag at F68E and FB sets it; FC waits and starts the program
   again (sound_main); FD and up are handled further on. */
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
						pcm_note_start(bc_2, channel, &de, &ix);
					}
					break;
				case 0x000E4Fu:
					z80_block(34);
					channel = PCM_2;
					bc_2 = ((uint32_t)b << 8) | c;
					pcm_note_start(bc_2, channel, &de, &ix);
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
						pcm_note_start(bc_2, channel, &de, &ix);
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
							pcm_note_start(bc_2, channel, &de, &ix);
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
								pcm_note_start(bc_2, channel, &de, &ix);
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
									pcm_note_start(bc_2, channel, &de, &ix);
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
										pcm_note_start(bc_2, channel, &de, &ix);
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
											pcm_note_start(bc_2, channel, &de, &ix);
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
					pcm_note_start(bc_2, channel, &de, &ignored16);
					z80_block(20);
					channel = PCM_3;
					bc_2 = ((uint32_t)b << 8) | c;
					pcm_note_start(bc_2, channel, &de, &ix);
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
						init_channel_record(channel, &bc_2, &de, &ix);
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
							init_channel_record(channel, &bc_2, &de, &ix);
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
								init_channel_record(channel, &bc_2, &de, &ix);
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
									init_channel_record(channel, &bc_2, &de, &ix);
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
										init_channel_record(channel, &bc_2, &de, &ix);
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
					init_channel_record(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(20);
					channel = PCM_3;
					bc_2 = ((uint32_t)b << 8) | c;
					pcm_note_start(bc_2, channel, &de, &ix);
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
					init_channel_record(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(20);
					channel = saved_hl;
					bc_2 = ((uint32_t)b << 8) | c;
					pcm_note_start(bc_2, channel, &de, &ix);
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
					init_channel_record(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = PCM_SOUND_CHANNEL;
					bc_2 = ((uint32_t)b << 8) | c;
					pcm_note_start(bc_2, channel, &de, &ignored16);
					z80_block(20);
					channel = PCM_3;
					bc_2 = ((uint32_t)b << 8) | c;
					pcm_note_start(bc_2, channel, &de, &ix);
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
							init_channel_record(channel, &bc_2, &de, &ix);
							break;
						}
						z80_cycles(5);
						z80_block(17);
						bc_2 = ((uint32_t)b << 8) | c;
						init_channel_record(channel, &bc_2, &de, &ix);
						b = (uint8_t)(bc_2 >> 8);
						c = (uint8_t)bc_2;
						z80_block(20);
						channel = FM_7;
						bc_2 = ((uint32_t)b << 8) | c;
						init_channel_record(channel, &bc_2, &de, &ix);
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
							init_channel_record(channel, &bc_2, &de, &ix);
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
					init_channel_record(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = FM_7;
					bc_2 = ((uint32_t)b << 8) | c;
					init_channel_record(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(20);
					channel = PCM_3;
					bc_2 = ((uint32_t)b << 8) | c;
					pcm_note_start(bc_2, channel, &de, &ix);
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
					init_channel_record(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = FM_7;
					bc_2 = ((uint32_t)b << 8) | c;
					init_channel_record(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(20);
					channel = saved_hl;
					bc_2 = ((uint32_t)b << 8) | c;
					pcm_note_start(bc_2, channel, &de, &ix);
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
					init_channel_record(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = FM_7;
					bc_2 = ((uint32_t)b << 8) | c;
					init_channel_record(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = PCM_SOUND_CHANNEL;
					bc_2 = ((uint32_t)b << 8) | c;
					pcm_note_start(bc_2, channel, &de, &ignored16);
					z80_block(20);
					channel = PCM_3;
					bc_2 = ((uint32_t)b << 8) | c;
					pcm_note_start(bc_2, channel, &de, &ix);
					break;
				case 0x000FC6u:
					z80_block(27);
					channel = FM_0;
					bc_2 = ((uint32_t)b << 8) | c;
					init_channel_record(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = FM_1;
					bc_2 = ((uint32_t)b << 8) | c;
					init_channel_record(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = FM_2;
					bc_2 = ((uint32_t)b << 8) | c;
					init_channel_record(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = FM_3;
					bc_2 = ((uint32_t)b << 8) | c;
					init_channel_record(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = FM_4;
					bc_2 = ((uint32_t)b << 8) | c;
					init_channel_record(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = FM_5;
					bc_2 = ((uint32_t)b << 8) | c;
					init_channel_record(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = FM_6;
					bc_2 = ((uint32_t)b << 8) | c;
					init_channel_record(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = FM_7;
					bc_2 = ((uint32_t)b << 8) | c;
					init_channel_record(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
				case 0x000FF6u:
					z80_block(27);
					channel = PCM_0;
					bc_2 = ((uint32_t)b << 8) | c;
					pcm_note_start(bc_2, channel, &de, &ignored16);
					z80_block(27);
					channel = PCM_1;
					bc_2 = ((uint32_t)b << 8) | c;
					pcm_note_start(bc_2, channel, &de, &ignored16);
					z80_block(27);
					channel = PCM_2;
					bc_2 = ((uint32_t)b << 8) | c;
					pcm_note_start(bc_2, channel, &de, &ignored16);
					z80_block(20);
					channel = PCM_3;
					bc_2 = ((uint32_t)b << 8) | c;
					pcm_note_start(bc_2, channel, &de, &ix);
					break;
				case 0x00100Eu:
					z80_block(27);
					channel = FM_0;
					bc_2 = ((uint32_t)b << 8) | c;
					init_channel_record(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = FM_1;
					bc_2 = ((uint32_t)b << 8) | c;
					init_channel_record(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = FM_2;
					bc_2 = ((uint32_t)b << 8) | c;
					init_channel_record(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = FM_3;
					bc_2 = ((uint32_t)b << 8) | c;
					init_channel_record(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = FM_4;
					bc_2 = ((uint32_t)b << 8) | c;
					init_channel_record(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = FM_5;
					bc_2 = ((uint32_t)b << 8) | c;
					init_channel_record(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(27);
					channel = FM_6;
					bc_2 = ((uint32_t)b << 8) | c;
					init_channel_record(channel, &bc_2, &de, &ix);
					b = (uint8_t)(bc_2 >> 8);
					c = (uint8_t)bc_2;
					z80_block(20);
					channel = FM_7;
					bc_2 = ((uint32_t)b << 8) | c;
					init_channel_record(channel, &bc_2, &de, &ix);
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
									write_fm_register(bc_3, de, hl, a_2);
									z80_block(21);
									c++;
									bc_3 = c;
									write_fm_register(bc_3, de, hl, a_2);
									z80_block(21);
									c++;
									bc_3 = c;
									write_fm_register(bc_3, de, hl, a_2);
									z80_block(21);
									c++;
									bc_3 = c;
									write_fm_register(bc_3, de, hl, a_2);
									z80_block(21);
									c++;
									bc_3 = c;
									write_fm_register(bc_3, de, hl, a_2);
									z80_block(21);
									c++;
									bc_3 = c;
									write_fm_register(bc_3, de, hl, a_2);
									z80_block(21);
									c++;
									bc_3 = c;
									write_fm_register(bc_3, de, hl, a_2);
									z80_block(21);
									bc_3 = (uint8_t)(c + 1u);
									write_fm_register(bc_3, de, hl, a_2);
									z80_block(37);
									a_2 = CHANNEL(FM_0)->unk_08;
									bc_2 = 0xDF00u;
									fm_write_when_ready(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_0)->unk_09;
									fm_write_when_ready(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_0)->unk_0A;
									fm_write_when_ready(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_0)->unk_0B;
									fm_write_when_ready(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_1)->unk_08;
									fm_write_when_ready(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_1)->unk_09;
									fm_write_when_ready(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_1)->unk_0A;
									fm_write_when_ready(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_1)->unk_0B;
									fm_write_when_ready(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_2)->unk_08;
									fm_write_when_ready(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_2)->unk_09;
									fm_write_when_ready(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_2)->unk_0A;
									fm_write_when_ready(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_2)->unk_0B;
									fm_write_when_ready(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_3)->unk_08;
									fm_write_when_ready(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_3)->unk_09;
									fm_write_when_ready(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_3)->unk_0A;
									fm_write_when_ready(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_3)->unk_0B;
									fm_write_when_ready(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_4)->unk_08;
									fm_write_when_ready(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_4)->unk_09;
									fm_write_when_ready(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_4)->unk_0A;
									fm_write_when_ready(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_4)->unk_0B;
									fm_write_when_ready(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_5)->unk_08;
									fm_write_when_ready(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_5)->unk_09;
									fm_write_when_ready(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_5)->unk_0A;
									fm_write_when_ready(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_5)->unk_0B;
									fm_write_when_ready(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_6)->unk_08;
									fm_write_when_ready(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_6)->unk_09;
									fm_write_when_ready(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_6)->unk_0A;
									fm_write_when_ready(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_6)->unk_0B;
									fm_write_when_ready(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_7)->unk_08;
									fm_write_when_ready(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_7)->unk_09;
									fm_write_when_ready(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_7)->unk_0A;
									fm_write_when_ready(de, hl, &bc_2, &a_2);
									z80_block(30);
									a_2 = CHANNEL(FM_7)->unk_0B;
									fm_write_when_ready(de, hl, &bc_2, &a_2);
									b = (uint8_t)(bc_2 >> 8);
									z80_block(31);
									a_2 = 0x38u;
									c = 0u;
									bc_3 = 0u;
									write_fm_register(bc_3, de, hl, a_2);
									z80_block(21);
									a_2++;
									bc_3 = c;
									write_fm_register(bc_3, de, hl, a_2);
									z80_block(21);
									a_2++;
									bc_3 = c;
									write_fm_register(bc_3, de, hl, a_2);
									z80_block(21);
									a_2++;
									bc_3 = c;
									write_fm_register(bc_3, de, hl, a_2);
									z80_block(21);
									a_2++;
									bc_3 = c;
									write_fm_register(bc_3, de, hl, a_2);
									z80_block(21);
									a_2++;
									bc_3 = c;
									write_fm_register(bc_3, de, hl, a_2);
									z80_block(21);
									a_2++;
									bc_3 = c;
									write_fm_register(bc_3, de, hl, a_2);
									z80_block(21);
									a_2++;
									bc_3 = c;
									write_fm_register(bc_3, de, hl, a_2);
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
														silence_fm_channel(hl, &bc_2, &de);
														c = (uint8_t)bc_2;
														z80_block(34);
														hl = 0xF081u;
														bc_2 = 0x100u | c;
														silence_fm_channel(hl, &bc_2, &de);
														c = (uint8_t)bc_2;
														z80_block(34);
														hl = 0xF101u;
														bc_2 = 0x200u | c;
														silence_fm_channel(hl, &bc_2, &de);
														c = (uint8_t)bc_2;
														z80_block(34);
														hl = 0xF181u;
														bc_2 = 0x300u | c;
														silence_fm_channel(hl, &bc_2, &de);
														c = (uint8_t)bc_2;
														z80_block(34);
														hl = 0xF201u;
														bc_2 = 0x400u | c;
														silence_fm_channel(hl, &bc_2, &de);
														c = (uint8_t)bc_2;
														z80_block(34);
														hl = 0xF281u;
														bc_2 = 0x500u | c;
														silence_fm_channel(hl, &bc_2, &de);
														c = (uint8_t)bc_2;
														z80_block(34);
														hl = unk_F301_ADDRESS;
														bc_2 = 0x600u | c;
														silence_fm_channel(hl, &bc_2, &de);
														c = (uint8_t)bc_2;
														z80_block(34);
														hl = unk_F381_ADDRESS;
														bc_2 = 0x700u | c;
														silence_fm_channel(hl, &bc_2, &de);
														c = (uint8_t)bc_2;
														z80_block(34);
														channel = 0xF401u;
														de = start_channel_track((uint8_t)bc_2, de, channel, ix);
														z80_block(34);
														channel = 0xF481u;
														de = start_channel_track((uint8_t)bc_2, de, channel, ix);
														z80_block(34);
														channel = 0xF501u;
														de = start_channel_track((uint8_t)bc_2, de, channel, ix);
														z80_block(27);
														channel = unk_F581_ADDRESS;
														bc_2 = 0x300u | c;
														de = start_channel_track((uint8_t)bc_2, de, channel, ix);
													}
												}
												else
												{
													z80_block(34);
													hl = 0xF001u;
													bc_2 = c;
													silence_fm_channel(hl, &bc_2, &de);
													c = (uint8_t)bc_2;
													z80_block(34);
													hl = 0xF081u;
													bc_2 = 0x100u | c;
													silence_fm_channel(hl, &bc_2, &de);
													c = (uint8_t)bc_2;
													z80_block(34);
													hl = 0xF101u;
													bc_2 = 0x200u | c;
													silence_fm_channel(hl, &bc_2, &de);
													c = (uint8_t)bc_2;
													z80_block(34);
													hl = 0xF181u;
													bc_2 = 0x300u | c;
													silence_fm_channel(hl, &bc_2, &de);
													c = (uint8_t)bc_2;
													z80_block(34);
													hl = 0xF201u;
													bc_2 = 0x400u | c;
													silence_fm_channel(hl, &bc_2, &de);
													c = (uint8_t)bc_2;
													z80_block(34);
													hl = 0xF281u;
													bc_2 = 0x500u | c;
													silence_fm_channel(hl, &bc_2, &de);
													c = (uint8_t)bc_2;
													z80_block(34);
													hl = unk_F301_ADDRESS;
													bc_2 = 0x600u | c;
													silence_fm_channel(hl, &bc_2, &de);
													c = (uint8_t)bc_2;
													z80_block(34);
													hl = unk_F381_ADDRESS;
													bc_2 = 0x700u | c;
													silence_fm_channel(hl, &bc_2, &de);
													c = (uint8_t)bc_2;
													z80_block(34);
													channel = 0xF401u;
													de = start_channel_track((uint8_t)bc_2, de, channel, ix);
													z80_block(34);
													channel = 0xF481u;
													de = start_channel_track((uint8_t)bc_2, de, channel, ix);
													z80_block(27);
													channel = 0xF501u;
													bc_2 = 0x200u | c;
													de = start_channel_track((uint8_t)bc_2, de, channel, ix);
												}
											}
											else
											{
												z80_block(34);
												hl = 0xF001u;
												bc_2 = c;
												silence_fm_channel(hl, &bc_2, &de);
												c = (uint8_t)bc_2;
												z80_block(34);
												hl = 0xF081u;
												bc_2 = 0x100u | c;
												silence_fm_channel(hl, &bc_2, &de);
												c = (uint8_t)bc_2;
												z80_block(34);
												hl = 0xF101u;
												bc_2 = 0x200u | c;
												silence_fm_channel(hl, &bc_2, &de);
												c = (uint8_t)bc_2;
												z80_block(34);
												hl = 0xF181u;
												bc_2 = 0x300u | c;
												silence_fm_channel(hl, &bc_2, &de);
												c = (uint8_t)bc_2;
												z80_block(34);
												hl = 0xF201u;
												bc_2 = 0x400u | c;
												silence_fm_channel(hl, &bc_2, &de);
												c = (uint8_t)bc_2;
												z80_block(34);
												hl = 0xF281u;
												bc_2 = 0x500u | c;
												silence_fm_channel(hl, &bc_2, &de);
												c = (uint8_t)bc_2;
												z80_block(34);
												hl = unk_F301_ADDRESS;
												bc_2 = 0x600u | c;
												silence_fm_channel(hl, &bc_2, &de);
												c = (uint8_t)bc_2;
												z80_block(34);
												channel = 0xF401u;
												de = start_channel_track((uint8_t)bc_2, de, channel, ix);
												z80_block(34);
												channel = 0xF481u;
												de = start_channel_track((uint8_t)bc_2, de, channel, ix);
												z80_block(27);
												channel = 0xF501u;
												bc_2 = 0x200u | c;
												de = start_channel_track((uint8_t)bc_2, de, channel, ix);
											}
										}
										else
										{
											z80_block(34);
											hl = 0xF001u;
											bc_2 = c;
											silence_fm_channel(hl, &bc_2, &de);
											c = (uint8_t)bc_2;
											z80_block(34);
											hl = 0xF081u;
											bc_2 = 0x100u | c;
											silence_fm_channel(hl, &bc_2, &de);
											c = (uint8_t)bc_2;
											z80_block(34);
											hl = 0xF101u;
											bc_2 = 0x200u | c;
											silence_fm_channel(hl, &bc_2, &de);
											c = (uint8_t)bc_2;
											z80_block(34);
											hl = 0xF181u;
											bc_2 = 0x300u | c;
											silence_fm_channel(hl, &bc_2, &de);
											c = (uint8_t)bc_2;
											z80_block(34);
											hl = 0xF201u;
											bc_2 = 0x400u | c;
											silence_fm_channel(hl, &bc_2, &de);
											c = (uint8_t)bc_2;
											z80_block(34);
											hl = 0xF281u;
											bc_2 = 0x500u | c;
											silence_fm_channel(hl, &bc_2, &de);
											c = (uint8_t)bc_2;
											z80_block(48);
											channel_2 = PCM_0;
											channel = 0xF401u;
											de = start_channel_track((uint8_t)bc_2, de, channel, channel_2);
											z80_block(41);
											ix = PCM_1;
											channel = 0xF481u;
											bc_2 = 0x100u | c;
											de = start_channel_track((uint8_t)bc_2, de, channel, ix);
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

/* Silences an FM channel: sets the four operators' release values and clears the channel record so its
   track stops playing. */
void silence_fm_channel(uint16_t hl, uint16_t *p_bc, uint16_t *p_de)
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
	write_fm_register((uint8_t)bc_2, de_2, hl_2, a);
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
	write_fm_register((uint8_t)bc_2, de_2, hl_2, a);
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
	write_fm_chip_when_ready(&bc_2, &de_2, &hl_2, &a);
	z80_block(24);
	a += 0x10u;
	write_fm_chip_when_ready(&bc_2, &de_2, &hl_2, &a);
	z80_block(24);
	a -= 8u;
	write_fm_chip_when_ready(&bc_2, &de_2, &hl_2, &a);
	z80_block(24);
	a += 0x10u;
	write_fm_chip_when_ready(&bc_2, &de_2, &hl_2, &a);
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

/* Starts a track on a channel: marks the channel active, stores the track pointer read from the given
   table entry, clears the channel's registers and the second channel's pan override, and returns the
   pointer just past the entry it read. */
uint16_t start_channel_track(uint8_t bc, uint16_t de, uint16_t channel, uint16_t channel_2)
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

/* Initializes a channel record for a new track, clearing its state, setting its track pointer and flags,
   and issuing the play command when the channel is the first one. */
void init_channel_record(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_ix)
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
	write_fm_register((uint8_t)bc_2, de_2, hl, a);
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

/* Starts a note on one of the effects' PCM channels, keeping the note and the sound's data in the
   channel and leaving it alone when the same note is already playing there. */
void pcm_note_start(uint16_t bc, uint16_t channel, uint16_t *p_de, uint16_t *p_channel_2)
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

/* Unused: adds fifteen to the command kind taken from a record's first byte and runs straight into the
   shared routine that follows, so that routine handles the command under a kind fifteen higher. */
void command_kind_plus_15(uint8_t bc, uint16_t de, uint16_t hl, uint8_t a)
{
	z80_block(7);
	a += 0xFu;
	write_when_ready(bc, de, hl, a);
}
