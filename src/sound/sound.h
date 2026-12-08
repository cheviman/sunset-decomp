/**
 *    Name:        sound.h
 *    Description: the sound program's ports, variables, tables, structures and functions
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the Z80 sound program decompiled into C by
 *    tools/decompile_sound.py, with the names of sound_symbols.txt.
 */
#ifndef SSRIDERS_SOUND_H
#define SSRIDERS_SOUND_H

#include "sound/support.h"

/* registers the whole program keeps (sound_symbols.txt's register lines; defined in tables.c) */
extern uint16_t bc_alt;
extern uint16_t de_alt;
extern uint16_t hl_alt;
extern uint8_t a_alt;

/* the sound program's variables and channel records, in the Z80's RAM (F000-F7FF) */
#define FM_0 0xF000u
#define FM_1 0xF080u
#define FM_2 0xF100u
#define FM_3 0xF180u
#define FM_4 0xF200u
#define FM_5 0xF280u
#define FM_6 0xF300u
#define FM_7 0xF380u
#define PCM_0 0xF400u
#define PCM_1 0xF480u
#define PCM_2 0xF500u
#define PCM_3 0xF580u
#define PCM_SOUND_CHANNEL 0xF600u
#define unk_F000_ADDRESS 0xF000u
#define unk_F000 SOUND_RAM16(unk_F000_ADDRESS)
#define unk_F002_ADDRESS 0xF002u
#define unk_F002 SOUND_RAM8(unk_F002_ADDRESS)
#define unk_F008_ADDRESS 0xF008u
#define unk_F008 SOUND_RAM8(unk_F008_ADDRESS)
#define unk_F009_ADDRESS 0xF009u
#define unk_F009 SOUND_RAM8(unk_F009_ADDRESS)
#define unk_F00A_ADDRESS 0xF00Au
#define unk_F00A SOUND_RAM8(unk_F00A_ADDRESS)
#define unk_F00B_ADDRESS 0xF00Bu
#define unk_F00B SOUND_RAM8(unk_F00B_ADDRESS)
#define unk_F080_ADDRESS 0xF080u
#define unk_F080 SOUND_RAM16(unk_F080_ADDRESS)
#define unk_F088_ADDRESS 0xF088u
#define unk_F088 SOUND_RAM8(unk_F088_ADDRESS)
#define unk_F089_ADDRESS 0xF089u
#define unk_F089 SOUND_RAM8(unk_F089_ADDRESS)
#define unk_F08A_ADDRESS 0xF08Au
#define unk_F08A SOUND_RAM8(unk_F08A_ADDRESS)
#define unk_F08B_ADDRESS 0xF08Bu
#define unk_F08B SOUND_RAM8(unk_F08B_ADDRESS)
#define unk_F100_ADDRESS 0xF100u
#define unk_F100 SOUND_RAM16(unk_F100_ADDRESS)
#define unk_F108_ADDRESS 0xF108u
#define unk_F108 SOUND_RAM8(unk_F108_ADDRESS)
#define unk_F109_ADDRESS 0xF109u
#define unk_F109 SOUND_RAM8(unk_F109_ADDRESS)
#define unk_F10A_ADDRESS 0xF10Au
#define unk_F10A SOUND_RAM8(unk_F10A_ADDRESS)
#define unk_F10B_ADDRESS 0xF10Bu
#define unk_F10B SOUND_RAM8(unk_F10B_ADDRESS)
#define unk_F180_ADDRESS 0xF180u
#define unk_F180 SOUND_RAM16(unk_F180_ADDRESS)
#define unk_F188_ADDRESS 0xF188u
#define unk_F188 SOUND_RAM8(unk_F188_ADDRESS)
#define unk_F189_ADDRESS 0xF189u
#define unk_F189 SOUND_RAM8(unk_F189_ADDRESS)
#define unk_F18A_ADDRESS 0xF18Au
#define unk_F18A SOUND_RAM8(unk_F18A_ADDRESS)
#define unk_F18B_ADDRESS 0xF18Bu
#define unk_F18B SOUND_RAM8(unk_F18B_ADDRESS)
#define unk_F200_ADDRESS 0xF200u
#define unk_F200 SOUND_RAM16(unk_F200_ADDRESS)
#define unk_F208_ADDRESS 0xF208u
#define unk_F208 SOUND_RAM8(unk_F208_ADDRESS)
#define unk_F209_ADDRESS 0xF209u
#define unk_F209 SOUND_RAM8(unk_F209_ADDRESS)
#define unk_F20A_ADDRESS 0xF20Au
#define unk_F20A SOUND_RAM8(unk_F20A_ADDRESS)
#define unk_F20B_ADDRESS 0xF20Bu
#define unk_F20B SOUND_RAM8(unk_F20B_ADDRESS)
#define unk_F280_ADDRESS 0xF280u
#define unk_F280 SOUND_RAM16(unk_F280_ADDRESS)
#define unk_F288_ADDRESS 0xF288u
#define unk_F288 SOUND_RAM8(unk_F288_ADDRESS)
#define unk_F289_ADDRESS 0xF289u
#define unk_F289 SOUND_RAM8(unk_F289_ADDRESS)
#define unk_F28A_ADDRESS 0xF28Au
#define unk_F28A SOUND_RAM8(unk_F28A_ADDRESS)
#define unk_F28B_ADDRESS 0xF28Bu
#define unk_F28B SOUND_RAM8(unk_F28B_ADDRESS)
#define unk_F300_ADDRESS 0xF300u
#define unk_F300 SOUND_RAM8(unk_F300_ADDRESS)
#define unk_F301_ADDRESS 0xF301u
#define unk_F301 SOUND_RAM8(unk_F301_ADDRESS)
#define unk_F308_ADDRESS 0xF308u
#define unk_F308 SOUND_RAM8(unk_F308_ADDRESS)
#define unk_F309_ADDRESS 0xF309u
#define unk_F309 SOUND_RAM8(unk_F309_ADDRESS)
#define unk_F30A_ADDRESS 0xF30Au
#define unk_F30A SOUND_RAM8(unk_F30A_ADDRESS)
#define unk_F30B_ADDRESS 0xF30Bu
#define unk_F30B SOUND_RAM8(unk_F30B_ADDRESS)
#define unk_F380_ADDRESS 0xF380u
#define unk_F380 SOUND_RAM8(unk_F380_ADDRESS)
#define unk_F381_ADDRESS 0xF381u
#define unk_F381 SOUND_RAM8(unk_F381_ADDRESS)
#define unk_F388_ADDRESS 0xF388u
#define unk_F388 SOUND_RAM8(unk_F388_ADDRESS)
#define unk_F389_ADDRESS 0xF389u
#define unk_F389 SOUND_RAM8(unk_F389_ADDRESS)
#define unk_F38A_ADDRESS 0xF38Au
#define unk_F38A SOUND_RAM8(unk_F38A_ADDRESS)
#define unk_F38B_ADDRESS 0xF38Bu
#define unk_F38B SOUND_RAM8(unk_F38B_ADDRESS)
#define unk_F400_ADDRESS 0xF400u
#define unk_F400 SOUND_RAM16(unk_F400_ADDRESS)
#define unk_F480_ADDRESS 0xF480u
#define unk_F480 SOUND_RAM16(unk_F480_ADDRESS)
#define unk_F500_ADDRESS 0xF500u
#define unk_F500 SOUND_RAM16(unk_F500_ADDRESS)
#define unk_F502_ADDRESS 0xF502u
#define unk_F502 SOUND_RAM8(unk_F502_ADDRESS)
#define unk_F580_ADDRESS 0xF580u
#define unk_F580 SOUND_RAM8(unk_F580_ADDRESS)
#define unk_F581_ADDRESS 0xF581u
#define unk_F581 SOUND_RAM8(unk_F581_ADDRESS)
#define unk_F582_ADDRESS 0xF582u
#define unk_F582 SOUND_RAM8(unk_F582_ADDRESS)
#define unk_F600_ADDRESS 0xF600u
#define unk_F600 SOUND_RAM8(unk_F600_ADDRESS)
#define unk_F601_ADDRESS 0xF601u
#define unk_F601 SOUND_RAM8(unk_F601_ADDRESS)
#define unk_F680_ADDRESS 0xF680u
#define unk_F680 SOUND_RAM8(unk_F680_ADDRESS)
#define unk_F681_ADDRESS 0xF681u
#define unk_F681 SOUND_RAM8(unk_F681_ADDRESS)
#define unk_F682_ADDRESS 0xF682u
#define unk_F682 SOUND_RAM8(unk_F682_ADDRESS)
#define unk_F683_ADDRESS 0xF683u
#define unk_F683 SOUND_RAM8(unk_F683_ADDRESS)
#define unk_F684_ADDRESS 0xF684u
#define unk_F684 SOUND_RAM8(unk_F684_ADDRESS)
#define unk_F685_ADDRESS 0xF685u
#define unk_F685 SOUND_RAM8(unk_F685_ADDRESS)
#define unk_F687_ADDRESS 0xF687u
#define unk_F687 SOUND_RAM8(unk_F687_ADDRESS)
#define unk_F688_ADDRESS 0xF688u
#define unk_F688 SOUND_RAM8(unk_F688_ADDRESS)
#define unk_F68B_ADDRESS 0xF68Bu
#define unk_F68B SOUND_RAM16(unk_F68B_ADDRESS)
#define unk_F68D_ADDRESS 0xF68Du
#define unk_F68D SOUND_RAM8(unk_F68D_ADDRESS)
#define unk_F68E_ADDRESS 0xF68Eu
#define unk_F68E SOUND_RAM8(unk_F68E_ADDRESS)
#define unk_F68F_ADDRESS 0xF68Fu
#define unk_F68F SOUND_RAM8(unk_F68F_ADDRESS)
#define unk_F690_ADDRESS 0xF690u
#define unk_F690 SOUND_RAM8(unk_F690_ADDRESS)
#define unk_F691_ADDRESS 0xF691u
#define unk_F691 SOUND_RAM8(unk_F691_ADDRESS)
#define unk_F692_ADDRESS 0xF692u
#define unk_F692 SOUND_RAM8(unk_F692_ADDRESS)
#define unk_F693_ADDRESS 0xF693u
#define unk_F693 SOUND_RAM8(unk_F693_ADDRESS)
#define unk_F694_ADDRESS 0xF694u
#define unk_F694 SOUND_RAM8(unk_F694_ADDRESS)
#define unk_F695_ADDRESS 0xF695u
#define unk_F695 SOUND_RAM8(unk_F695_ADDRESS)
#define unk_F696_ADDRESS 0xF696u
#define unk_F696 SOUND_RAM8(unk_F696_ADDRESS)
#define unk_F697_ADDRESS 0xF697u
#define unk_F697 SOUND_RAM8(unk_F697_ADDRESS)
#define unk_F698_ADDRESS 0xF698u
#define unk_F698 SOUND_RAM8(unk_F698_ADDRESS)
#define unk_F699_ADDRESS 0xF699u
#define unk_F699 SOUND_RAM8(unk_F699_ADDRESS)
#define unk_F69A_ADDRESS 0xF69Au
#define unk_F69A SOUND_RAM8(unk_F69A_ADDRESS)
#define unk_F69C_ADDRESS 0xF69Cu
#define unk_F69C SOUND_RAM8(unk_F69C_ADDRESS)

/* data in the program ROM the code reads, which the game loads from its assets */
#define rom_161C_ADDRESS 0x161Cu
extern const void *rom_161C_data;
#define rom_161C ((const uint8_t *)rom_161C_data)
#define key_codes_ADDRESS 0x161Eu
extern const void *key_codes_data;
#define key_codes ((const uint8_t *)key_codes_data)
#define carrier_masks_ADDRESS 0x1B5Fu
extern const void *carrier_masks_data;
#define carrier_masks ((const uint8_t *)carrier_masks_data)
#define effect_carrier_masks_ADDRESS 0x251Bu
extern const void *effect_carrier_masks_data;
#define effect_carrier_masks ((const uint8_t *)effect_carrier_masks_data)

/* the board's registers on the Z80's bus: the YM2151, the K053260 with the ports between the two
   CPUs, and FC00 (the NMI's arming) */
#define FM_F800 0xF800u
#define PCM_FA00 0xFA00u
#define PCM_FA02 0xFA02u
#define PCM_FA03 0xFA03u
#define PCM_FA0C 0xFA0Cu
#define PCM_FA0D 0xFA0Du
#define PCM_FA0E 0xFA0Eu
#define PCM_FA28 0xFA28u
#define PCM_FA29 0xFA29u
#define PCM_FA2A 0xFA2Au
#define PCM_FA2E 0xFA2Eu
#define PCM_FA2F 0xFA2Fu
#define NMI_ARM_FC00 0xFC00u

/* data in the program ROM sound_symbols.txt labels */
#define random_bytes_ADDRESS 0x093Cu
#define command_kinds_ADDRESS 0x111Bu
#define volume_steps_ADDRESS 0x1697u
#define octave_steps_ADDRESS 0x195Du
#define track_commands_2_ADDRESS 0x1C05u
#define track_commands_ADDRESS 0x2417u
#define fm_voice_pointers_ADDRESS 0x25BBu
#define pcm_pitches_ADDRESS 0x460Fu
#define pcm_volume_steps_ADDRESS 0x482Cu
#define track_commands_3_ADDRESS 0x4C33u
#define pcm_sample_pointers_ADDRESS 0x4FD3u
#define pcm_drum_kits_ADDRESS 0x503Fu
#define pcm_drums_0_ADDRESS 0x5045u
#define pcm_drums_1_ADDRESS 0x505Fu
#define fm_shapes_ADDRESS 0x55B9u
#define pcm_shapes_60_ADDRESS 0x55D9u
#define pcm_shapes_5e_ADDRESS 0x55F9u
#define pcm_shapes_62_ADDRESS 0x5603u
#define unused_effect_track_5c03_ADDRESS 0x5C03u
#define unused_effect_track_5cae_ADDRESS 0x5CAEu
#define unused_effect_track_5cbb_ADDRESS 0x5CBBu
#define unused_effect_track_5cc8_ADDRESS 0x5CC8u
#define unused_effect_track_5cd5_ADDRESS 0x5CD5u
#define unused_effect_track_5d25_ADDRESS 0x5D25u
#define unused_effect_track_5d42_ADDRESS 0x5D42u
#define unused_effect_track_5d53_ADDRESS 0x5D53u
#define unused_effect_track_5d70_ADDRESS 0x5D70u
#define unused_effect_track_5da9_ADDRESS 0x5DA9u
#define unused_effect_track_5dac_ADDRESS 0x5DACu
#define unused_effect_track_5ebb_ADDRESS 0x5EBBu
#define unused_effect_track_5ecf_ADDRESS 0x5ECFu
#define unused_effect_track_615d_ADDRESS 0x615Du
#define unused_effect_track_6209_ADDRESS 0x6209u
#define unused_effect_track_622c_ADDRESS 0x622Cu
#define unused_effect_track_634e_ADDRESS 0x634Eu
#define unused_effect_track_6440_ADDRESS 0x6440u
#define unused_effect_track_6451_ADDRESS 0x6451u
#define unused_effect_track_6462_ADDRESS 0x6462u
#define unused_effect_track_647c_ADDRESS 0x647Cu
#define unused_effect_track_6497_ADDRESS 0x6497u
#define unused_effect_track_64e6_ADDRESS 0x64E6u
#define unused_effect_track_6515_ADDRESS 0x6515u
#define effect_fm_voice_pointers_ADDRESS 0x6531u
#define song_00_pcm_1_unreached_end_ADDRESS 0x765Cu
#define song_02_pcm_1_unreached_end_ADDRESS 0x854Bu
#define song_04_pcm_0_unreached_notes_ADDRESS 0xACB2u

/* the sound program's structures in the shared RAM */
#pragma pack(push, 1)
struct channel
{
	uint8_t unk_00;
	uint8_t unk_01;
	uint8_t unk_02;
	uint8_t unk_03;
	uint8_t unk_04;
	uint8_t unk_05;
	uint8_t unk_06;
	uint8_t unk_07;
	uint8_t unk_08;
	uint8_t unk_09;
	uint8_t unk_0A;
	uint8_t unk_0B;
	uint8_t unk_0C;
	uint8_t unk_0D;
	uint8_t unk_0E;
	uint8_t unk_0F;
	uint8_t unk_10;
	uint8_t unk_11;
	uint8_t unk_12;
	uint8_t unk_13;
	uint8_t unk_14;
	uint8_t unk_15;
	uint8_t unk_16;
	uint8_t unk_17;
	uint8_t unk_18;
	uint8_t unk_19;
	uint8_t unk_1A;
	uint8_t unk_1B;
	uint8_t unk_1C;
	uint16_t unk_1D;
	uint8_t unk_1F;
	uint16_t unk_20;
	uint8_t unk_22;
	uint16_t unk_23;
	uint8_t unk_25;
	uint16_t unk_26;
	uint8_t unk_28;
	uint8_t unk_29;
	uint8_t unk_2A;
	uint8_t unk_2B;
	uint8_t unk_2C;
	uint8_t unk_2D;
	uint8_t unk_2E;
	uint8_t unk_2F;
	uint8_t unk_30;
	uint8_t unk_31;
	uint8_t unk_32;
	uint8_t unk_33;
	uint8_t unk_34;
	uint16_t unk_35;
	uint8_t unk_37;
	uint8_t unk_38;
	uint8_t unk_39;
	uint8_t unk_3A;
	uint8_t unk_3B;
	uint8_t unk_3C;
	uint8_t unk_3D;
	uint8_t unk_3E;
	uint8_t unk_3F;
	uint8_t unk_40;
	uint8_t unk_41;
	uint8_t unk_42;
	uint8_t unk_43;
	uint8_t unk_44;
	uint8_t unk_45;
	uint8_t unk_46;
	uint8_t unk_47;
	uint16_t unk_48;
	uint8_t unk_4A;
	uint8_t unk_4B;
	uint8_t unk_4C;
	uint8_t unk_4D;
	uint8_t unk_4E;
	uint8_t unk_4F;
	uint8_t unk_50;
	uint8_t unk_51;
	uint16_t unk_52;
	uint16_t unk_54;
	uint8_t unk_56;
	uint8_t unk_57;
	uint8_t unk_58;
	uint8_t unk_59;
	uint8_t unk_5A;
	uint16_t unk_5B;
	uint8_t unk_5D;
	uint16_t unk_5E;
	uint16_t unk_60;
	uint16_t unk_62;
	uint8_t unk_64;
	uint8_t unk_65;
	uint8_t unk_66;
	uint8_t unk_67;
	uint8_t unk_68;
	uint8_t unk_69;
	uint8_t pad_6A[0x16];
};

struct fm_voice
{
	uint8_t connection;
	uint8_t m1_detune_multiple;
	uint8_t m1_total_level;
	uint8_t m1_attack;
	uint8_t m1_decay_1;
	uint8_t m1_decay_2;
	uint8_t m1_release;
	uint8_t c1_detune_multiple;
	uint8_t c1_total_level;
	uint8_t c1_attack;
	uint8_t c1_decay_1;
	uint8_t c1_decay_2;
	uint8_t c1_release;
	uint8_t m2_detune_multiple;
	uint8_t m2_total_level;
	uint8_t m2_attack;
	uint8_t m2_decay_1;
	uint8_t m2_decay_2;
	uint8_t m2_release;
	uint8_t c2_detune_multiple;
	uint8_t c2_total_level;
	uint8_t c2_attack;
	uint8_t c2_decay_1;
	uint8_t c2_decay_2;
	uint8_t c2_release;
};

struct pcm_sample
{
	uint8_t flags;
	uint16_t length;
	uint16_t start;
	uint8_t bank;
	uint8_t volume;
	uint8_t hold;
	uint8_t release;
	uint8_t pan;
};

struct pcm_sound
{
	uint16_t pitch;
	uint8_t pitch_shape;
	uint8_t flags;
	uint16_t length;
	uint16_t start;
	uint8_t bank;
	uint8_t volume;
	uint16_t hold;
	uint8_t release;
	uint8_t pan;
};

#pragma pack(pop)

_Static_assert(sizeof(struct channel) == 0x80, "struct channel has the size of the game's blocks");
_Static_assert(sizeof(struct fm_voice) == 0x19, "struct fm_voice has the size of the program ROM's records");
_Static_assert(sizeof(struct pcm_sample) == 0xA, "struct pcm_sample has the size of the program ROM's records");
_Static_assert(sizeof(struct pcm_sound) == 0xE, "struct pcm_sound has the size of the program ROM's records");

#define CHANNEL(address) ((struct channel *)sound_ram_at(address))
#define FM_VOICE(address) ((const struct fm_voice *)sound_rom_at(address))
#define PCM_SAMPLE(address) ((const struct pcm_sample *)sound_rom_at(address))
#define PCM_SOUND(address) ((const struct pcm_sound *)sound_rom_at(address))
#define SHAPE(address) ((const uint8_t *)sound_rom_at(address))
#define FM_EFFECT_TRACK(address) ((const uint8_t *)sound_rom_at(address))
#define PCM_TRACK(address) ((const uint8_t *)sound_rom_at(address))
#define CHANNEL_ADDRESS(n) (0xF000u + (n) * 0x80u)    /* the 13 of them, from 0 */

/* chips.c: the YM2151's register writes, each after the chip's busy flag, and the voices' operators */
void write_when_ready(uint8_t bc, uint16_t de, uint16_t hl, uint8_t a);
void short_wait(void);
void write_register_fast_release(uint16_t bc, uint16_t hl, uint16_t *p_de, uint8_t *p_a);
void write_fm_register(uint8_t bc, uint16_t de, uint16_t hl, uint8_t a);
uint16_t track_store_pair_after_run(uint16_t bc, uint16_t hl, uint8_t a);
void write_byte_when_ready(uint16_t de, uint16_t hl, uint16_t *p_bc, uint8_t *p_a);
void apply_next_voice_byte(uint16_t de, uint16_t hl, uint16_t *p_bc, uint8_t *p_a);
uint8_t fm_voice_write_register(uint16_t bc, uint16_t de, uint16_t hl, uint8_t a);
void advance_fm_voice_byte(uint16_t bc, uint16_t de, uint16_t hl, uint8_t a);
uint8_t fm_chip_byte_write(uint16_t bc, uint16_t de, uint16_t hl, uint8_t a);
void fm_voice_write_byte(uint16_t de, uint16_t hl, uint16_t *p_bc, uint8_t *p_a);
void write_fm_chip_when_ready(uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a);
void fm_write_when_ready(uint16_t de, uint16_t hl, uint16_t *p_bc, uint8_t *p_a);
uint8_t write_when_chip_ready(uint16_t bc, uint16_t hl, uint8_t a);
void wait_ready_and_write_value(uint8_t bc, uint16_t hl, uint16_t *p_de, uint8_t *p_a);
void fm_operator_level_step(uint16_t hl, uint16_t *p_bc, uint16_t *p_de, uint8_t *p_a);
uint16_t fm_write_register_and_clear(uint16_t bc, uint16_t hl, uint8_t a);

/* commands.c: the 68000's sound commands: their dispatch and the starts of the music's and the effects' tracks */
void sound_command(uint8_t a, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_ix);
void silence_fm_channel(uint16_t hl, uint16_t *p_bc, uint16_t *p_de);
uint16_t start_channel_track(uint8_t bc, uint16_t de, uint16_t channel, uint16_t channel_2);
void init_channel_record(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_ix);
void pcm_note_start(uint16_t bc, uint16_t channel, uint16_t *p_de, uint16_t *p_channel_2);
void command_kind_plus_15(uint8_t bc, uint16_t de, uint16_t hl, uint8_t a);

/* main.c: the program's frame: the reset, the interrupts, sound_main and its main loop, the silence of every channel */
void sound_reset(void);
void BOARD_ORIGINAL(sound_reset)(void);
void sound_interrupt(void);
void sound_nmi(void);
void sound_main(uint16_t *p_bc, uint16_t *p_de);
void BOARD_ORIGINAL(sound_main)(uint16_t *p_bc, uint16_t *p_de);
void stop_everything(uint16_t *p_bc, uint16_t *p_de);
uint16_t silence_all_channels(void);
void sound_main_loop(void);

/* music.c: the FM channels' tracks: their notes, commands, voices, volumes, pitch slides and random modulation */
uint16_t run_fm_channel(uint16_t de, uint16_t channel, uint16_t channel_2, uint8_t a);
void copy_fm_voice_release_rates(uint8_t bc, uint16_t de, uint16_t hl, uint16_t ix);
void channel_next_note(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl);
void sound_channel_note_on(uint16_t bc, uint16_t channel, uint8_t a, uint16_t *p_de, uint16_t *p_hl);
void scale_signed_difference(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a);
void set_channel_operator_volume(uint16_t channel, uint8_t a, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl);
uint16_t load_fm_voice(uint16_t bc, uint16_t de, uint16_t hl, uint16_t channel);
void advance_channel_pitch(uint16_t channel, uint16_t *p_de, uint16_t *p_hl);
void random_modulation_step(uint16_t channel, uint8_t a, uint16_t *p_de, uint16_t *p_hl);
void next_track_delta(uint16_t bc, uint16_t channel, uint16_t *p_de, uint16_t *p_hl);
void begin_slow_release(uint16_t channel, uint8_t a, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl);
void ramp_channel_value(uint16_t channel, uint8_t a, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl);
void set_fx_operator_level(uint16_t channel, uint8_t a, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl);
void apply_track_fm_voice(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl);

/* pcm.c: the K053260's voices: their tracks, samples, and volume, pitch and pan shapes, and the PCM sound */
uint16_t pcm_voice_update(uint16_t de, uint16_t channel, uint16_t channel_2, uint16_t iy);
void voice_pitch_end_and_key_on(uint16_t hl, uint16_t ix, uint16_t iy);
void voice_countdown(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a);
void step_pcm_volume_shape(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a);
void pcm_track_next_note(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a);
void wait_channel_delay(uint16_t bc, uint16_t channel, uint16_t *p_de, uint16_t *p_hl);
void advance_channel_step(uint16_t bc, uint16_t channel, uint16_t *p_de, uint16_t *p_hl);
void pcm_pitch_shape_fetch(uint8_t bc, uint16_t channel, uint8_t a, uint16_t *p_de, uint16_t *p_hl);
void fm_track_read_step(uint8_t bc, uint16_t channel, uint8_t a, uint16_t *p_de, uint16_t *p_hl);
void pcm_voice_key_on(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a);
void channel_delta_scale(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a);
void channel_wait_step(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a);
void pcm_advance_pan_shape(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a);
void track_next_event(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a);
void set_pcm_voice_pan(uint16_t bc, uint8_t a, uint16_t *p_de, uint16_t *p_hl);
void pcm_load_sample(uint16_t channel, uint16_t *p_bc, uint16_t *p_de);
void pcm_track_random_pitch_offset(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a);
void pcm_sound_next_channel(uint16_t de, uint16_t channel, uint16_t ix, uint16_t iy);
uint16_t pcm_sound_key_on(uint16_t de, uint16_t channel, uint16_t ix, uint16_t iy);
uint16_t start_pcm_sound(uint16_t hl, uint16_t channel, uint16_t iy);
uint16_t pcm_sound_update(uint16_t de, uint16_t channel, uint16_t channel_2, uint16_t iy);
void pcm_set_pitch_shape(uint16_t channel, uint8_t a, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl);
void pcm_apply_pitch_shape(uint16_t channel, uint16_t iy, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl);
void set_pcm_volume_shape(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a);
void pcm_set_pan_shape(uint16_t channel, uint16_t *p_bc, uint16_t *p_de, uint16_t *p_hl, uint8_t *p_a);
uint16_t pcm_sample_voice_setup(uint16_t bc, uint16_t de, uint16_t channel, uint16_t channel_2, uint8_t a);

#endif
