/**
 *    Name:        pcm.c
 *    Description: the K053260's voices: their tracks, samples, and volume, pitch and pan shapes, and the PCM sound
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the Z80 sound program decompiled into C by
 *    tools/decompile_sound.py, with the names of sound_symbols.txt.
 */
#include "sound.h"

/* Plays a K053260 voice's PCM track for one pass: it reads the track's next note or command (pitch,
   volume, pan, hold, release and the shapes they pick), keys the voice and writes its registers, and
   sends a voice in its effect mode to the PCM sound player. */
uint16_t pcm_voice_update(uint16_t de, uint16_t channel, uint16_t channel_2, uint16_t iy)
{
	bool note_byte_reached = false;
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
		return pcm_sound_key_on(de, channel, channel_2, iy);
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
			return pcm_sound_update(de, channel, channel_2, iy);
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
			channel_delta_scale(channel_2, &bc, &de_2, &channel, &a);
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
			wait_channel_delay(bc, channel_2, &de_2, &channel);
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
			voice_countdown(channel_2, &bc, &de_2, &hl, &a);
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
			channel_wait_step(channel_2, &bc, &de_2, &hl, &a);
			b = (uint8_t)(bc >> 8);
			c = (uint8_t)bc;
		}
		z80_block(17);
		bc = ((uint32_t)b << 8) | c;
		set_pcm_voice_pan(bc, a, &de_2, &hl);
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
			note_byte_reached = true;
		}
		if (note_byte_reached)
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
			pcm_load_sample(channel_2, &bc, &de_2);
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
			pcm_load_sample(channel_2, &bc, &de_2);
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
	if (!note_byte_reached)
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
		return start_pcm_sound(hl, channel_2, iy);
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
		pcm_voice_key_on(channel_2, &bc, &de_2, &hl, &a);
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
		wait_channel_delay(bc, channel_2, &de_2, &hl);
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
		voice_countdown(channel_2, &bc, &de_2, &hl, &a);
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
		channel_wait_step(channel_2, &bc, &de_2, &hl, &a);
		b = (uint8_t)(bc >> 8);
		c = (uint8_t)bc;
	}
	z80_block(17);
	bc = ((uint32_t)b << 8) | c;
	set_pcm_voice_pan(bc, a, &de_2, &hl);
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

/* Unused: sets a K053260 voice's pitch and end from the two words after the pointer and keys that voice
   on the chip. */
void voice_pitch_end_and_key_on(uint16_t hl, uint16_t ix, uint16_t iy)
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

/* Counts a voice's ticks down and, when they run out, reloads the count from the voice's step interval
   and moves the voice on to its next step. */
void voice_countdown(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a)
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
		step_pcm_volume_shape(channel, &bc, &de, &hl, &a);
	}
	*p_bc = bc;
	*p_de = de;
	*p_hl = hl;
	*p_a = a;
}

/* Advances the volume shape of a PCM channel: it reads the shape byte the channel's volume pointer names
   and lets the shared shape reader turn it into the channel's volume. */
void step_pcm_volume_shape(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a)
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
	pcm_track_next_note(channel, p_bc, p_de, p_hl, p_a);
}

/* Fetches the next event of a PCM channel's track, returning a note byte with its key-on bit set when
   the track gives a note, handling the track's loop markers and step-back byte otherwise, and handing
   the loop's state to the track command handler when the loop's count is reached. */
void pcm_track_next_note(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a)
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
		step_pcm_volume_shape(channel, &bc_2, &de_2, &hl_2, &a_2);
		break;
	}
	*p_bc = bc_2;
	*p_de = de_2;
	*p_hl = hl_2;
	*p_a = a_2;
}

/* Waits out a channel's delay, then continues processing that channel's track. */
void wait_channel_delay(uint16_t bc, uint16_t channel, uint16_t *p_de, uint16_t *p_hl)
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
	advance_channel_step(bc, channel, p_de, p_hl);
}

/* Counts down one channel's tick delay and, when it runs out, reloads the delay from the channel's own
   period and moves the channel on to the next step of its sequence. */
void advance_channel_step(uint16_t bc, uint16_t channel, uint16_t *p_de, uint16_t *p_hl)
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
		pcm_pitch_shape_fetch(bc_2, channel, a, &de, &hl);
	}
	*p_de = de;
	*p_hl = hl;
}

/* Fetches the pitch shape a PCM voice is following and hands it to the routine that applies that shape
   to the voice's pitch. */
void pcm_pitch_shape_fetch(uint8_t bc, uint16_t channel, uint8_t a, uint16_t *p_de, uint16_t *p_hl)
{
	uint16_t de = 0, hl = 0;

	z80_block(38);
	hl = CHANNEL(channel)->unk_60;
	*p_de = de;
	*p_hl = hl;
	fm_track_read_step(bc, channel, a, p_de, p_hl);
}

/* Reads one step of an FM channel's track: a note (whose length the channel's tempo setting scales into
   the tick the note ends at) or a repeat command that keeps the channel counting its own loop, and moves
   the track position and counters along, releasing the note when the loop ends. */
void fm_track_read_step(uint8_t bc, uint16_t channel, uint8_t a, uint16_t *p_de, uint16_t *p_hl)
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
					pcm_pitch_shape_fetch(bc, channel, a_2, &de, &hl_2);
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

/* Marks a PCM channel as keyed on and starts its voice. */
void pcm_voice_key_on(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a)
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
	channel_delta_scale(channel, p_bc, p_de, p_hl, p_a);
}

/* Scales the difference between a channel's two values by an 8-bit factor into a signed step, and clears
   the channel's flag when the two values match. */
void channel_delta_scale(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a)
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

/* Counts down the wait a channel is serving and, when it runs out, reloads that wait from the channel's
   stored value and moves the channel on to its next step. */
void channel_wait_step(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a)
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
		pcm_advance_pan_shape(channel, &bc, &de, &hl, &a);
	}
	*p_bc = bc;
	*p_de = de;
	*p_hl = hl;
	*p_a = a;
}

/* Takes the next step of a PCM channel's pan shape, so the sound's pan moves the way its track's shape
   says. */
void pcm_advance_pan_shape(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a)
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
	track_next_event(channel, p_bc, p_de, p_hl, p_a);
}

/* Reads the next event of a channel's track, handling a note (whose high nibble gives the volume step
   count and low nibble the pan), the volume-setting bytes, the repeat marker and the end mark, and
   returns the event's duration, volume step and pan along with the updated track pointer. */
void track_next_event(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a)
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
				pcm_advance_pan_shape(channel, &bc, &de, &hl_2, &a_2);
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

/* Writes one PCM voice's pan into the K053260, updating only the left or right half of the pair (chosen
   by the sound program's flag) and keeping the program's own copy of the pan value. */
void set_pcm_voice_pan(uint16_t bc, uint8_t a, uint16_t *p_de, uint16_t *p_hl)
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

/* Loads the PCM sample the argument picks from the sample table into a K053260 voice's record: its
   flags, length, start, bank, volume, hold, release and pan, plus the volume and pan shapes the sample
   points at, and sets the voices' keys from its reverse and KADPCM bits. */
void pcm_load_sample(uint16_t channel, uint16_t *p_bc, uint16_t *p_de)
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

/* Computes a random modulation offset for a PCM channel by summing its stored values and the random
   bytes, clamping the sum and subtracting it from the base value. */
void pcm_track_random_pitch_offset(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a)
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

/* Moves the PCM sound record's sound on to the next channel when the channel it was given is in use, and
   does nothing when that channel is free. */
void pcm_sound_next_channel(uint16_t de, uint16_t channel, uint16_t ix, uint16_t iy)
{
	z80_block(16);
	if (CHANNEL(channel - 0x1u)->unk_01 == 0u)
	{
		z80_cycles(6);
		return;
	}
	z80_block(6);
	channel++;
	pcm_sound_key_on(de, channel, ix, iy);
}

/* Clears the PCM sound voice's key flag in the K053260, marks the record as playing and hands the
   sound's pitch to the routine that loads the voice's registers, so the record the PCM sound channel
   holds starts; a record whose voice is already playing goes to its release instead. */
uint16_t pcm_sound_key_on(uint16_t de, uint16_t channel, uint16_t ix, uint16_t iy)
{
	uint8_t a = 0;
	uint16_t hl = 0;

	z80_block(22);
	if (((CHANNEL(channel - 0x2u)->unk_02 >> 4) & 1u) != 0u)
		return pcm_sound_update(de, channel, ix, iy);
	z80_block(134);
	CHANNEL(channel - 0x2u)->unk_02 |= 0x10u;
	a = unk_F687 & ~(unk_F684 & 0xFu);
	unk_F687 = a;
	z80_write8(PCM_FA28, a);
	channel += 4u;
	hl = (CHANNEL(channel - 0x6u)->unk_06 | ((uint32_t)CHANNEL(channel - 0x6u)->unk_07 << 8u));
	return start_pcm_sound(hl, ix, iy);
}

/* Starts the PCM sound a fourteen-byte record describes on one of the K053260's four voices, taking its
   pitch and pitch shape, sample flags, length, start and bank, volume and volume shape, hold, release
   and pan, keying the voice on and clearing its release step counter. */
uint16_t start_pcm_sound(uint16_t hl, uint16_t channel, uint16_t iy)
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
		pcm_set_pitch_shape(channel, a, &bc, &de, &hl);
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
		set_pcm_volume_shape(channel, &bc, &de, &hl_2, &a);
		b = (uint8_t)(bc >> 8);
		c = (uint8_t)bc;
	}
	z80_block(30);
	if (((CHANNEL(channel)->unk_02 >> 1) & 1u) != 0u)
	{
		z80_cycles(7);
		bc = ((uint32_t)b << 8) | c;
		pcm_track_random_pitch_offset(channel, &bc, &de, &hl_2, &a);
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
		pcm_set_pan_shape(channel, &bc, &de, &hl_2, &a);
		b = (uint8_t)(bc >> 8);
		c = (uint8_t)bc;
	}
	z80_block(17);
	bc = ((uint32_t)b << 8) | c;
	set_pcm_voice_pan(bc, a, &de, &hl_2);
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

/* Runs one tick of a PCM sound on its K053260 voice: counts the hold down, steps the release's
   attenuation and the volume, pitch and pan shapes, and writes the sound's pitch, length, start and
   volume to the voice, silencing it once its volume has run out. */
uint16_t pcm_sound_update(uint16_t de, uint16_t channel, uint16_t channel_2, uint16_t iy)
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
		voice_countdown(channel_2, &bc, &de, &channel, &a);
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
		pcm_track_random_pitch_offset(channel_2, &bc, &de, &channel, &a);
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
		pcm_apply_pitch_shape(channel_2, iy, &bc, &de, &channel);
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
		de = pcm_sample_voice_setup(bc, de, channel, channel_2, a);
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

/* Sets a PCM channel's pitch shape from the shape table picked by the argument's low seven bits and
   applies the shape's first step to that voice's pitch. */
void pcm_set_pitch_shape(uint16_t channel, uint8_t a, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl)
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
	fm_track_read_step((uint8_t)bc_2, channel, a_2, &de_2, &hl_2);
	z80_block(48);
	bc_2 = CHANNEL(channel)->unk_23;
	*p_bc = bc_2;
	*p_de = de_2;
	*p_hl = hl_2;
}

/* Steps a PCM sound's pitch shape and writes the voice's pitch as the record's base pitch plus the
   shape's offset. */
void pcm_apply_pitch_shape(uint16_t channel, uint16_t iy, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl)
{
	uint16_t bc = (uint16_t)*p_bc;
	uint16_t de = (uint16_t)*p_de;
	uint16_t hl = (uint16_t)*p_hl;
	uint16_t bc_2 = 0, hl_2 = 0;

	z80_block(17);
	advance_channel_step(bc, channel, &de, &hl);
	z80_block(135);
	bc_2 = CHANNEL(channel)->unk_23;
	hl_2 = CHANNEL(channel)->unk_1D + bc_2;
	z80_write16(iy, hl_2);
	*p_bc = bc_2;
	*p_de = de;
	*p_hl = hl_2;
}

/* Picks a PCM channel's volume shape from the shape table by the low bits of its volume byte, keeps it
   in the channel and runs it one step, which sets the voice's volume from the shape. */
void set_pcm_volume_shape(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a)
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
	pcm_track_next_note(channel, &bc_2, &de_2, &hl_2, &a_2);
	z80_block(10);
	*p_bc = bc_2;
	*p_de = de_2;
	*p_hl = hl_2;
	*p_a = a_2;
}

/* Picks the pan shape a PCM voice's pan byte names, keeps its pointer in that voice's channel record and
   reads the shape's first value, so the voice's pan follows the shape. */
void pcm_set_pan_shape(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a)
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
	track_next_event(channel, &bc_2, &de_3, &hl_2, &a_2);
	z80_block(10);
	*p_bc = bc_2;
	*p_de = de_3;
	*p_hl = hl_2;
	*p_a = a_2;
}

/* Sets up a K053260 voice from a PCM sample's fields and writes that sample's pan for it. */
uint16_t pcm_sample_voice_setup(uint16_t bc, uint16_t de, uint16_t channel, uint16_t channel_2, uint8_t a)
{
	z80_block(17);
	channel_wait_step(channel_2, &bc, &de, &channel, &a);
	z80_block(10);
	set_pcm_voice_pan(bc, a, &de, &channel);
	return de;
}
