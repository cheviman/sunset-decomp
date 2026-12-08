/**
 *    Name:        game_27.c
 *    Description: the game's functions, part 27 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Resets the boss's scroll state and spawns a group of riders or guards, then fetches scroll tile lines
   to check screen boundaries and layer data before proceeding with stage transitions. */
void update_boss_scroll_layer(uint32_t *p_scroll_flags, uint32_t *p_action_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_boss, uint32_t *p_source_data, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	uint32_t scroll_flags = *p_scroll_flags;
	uint32_t map_base = *p_map_base;
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t tile_position = *p_tile_position;
	uint32_t boss = *p_boss;
	uint32_t carry = *p_carry;
	bool L_051168 = false, L_051180 = false, L_0511A0 = false, L_0511D6 = false, L_05123C = false, L_051292 = false, L_051296 = false, L_0512AA = false, L_0512C4 = false;
	uint32_t stack = 0, stack_8 = 0;
	uint8_t t4 = 0, t7 = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t5 = 0, t6 = 0, t8 = 0, t9 = 0;

	io_write16(boss + 0x76u, 0u);
	io_write8(boss + 0xFEu, 0u);
	io_write16(boss + 0xEAu, io_read16(boss + 0x36u));
	io_write8(boss + 0xC0u, io_read8(boss + 0xC0u) & 0x7Fu);
	io_write16(boss + 0x36u, io_read16(boss + 0x36u) & 0xC000u);
	process_horse_rider_action(&scroll_flags, p_action_flags, &map_base, p_tile_index, p_tile_offset, &boss, p_source_data, p_tile_data_table, p_tile_pattern_table);
	if (io_read8(boss + 0x2Cu) != 4u)
	{
		if ((io_read8(boss + 0x23u) & 8u) != 0u)
		{
			scroll_offset = 0u;
			r84 = 0u;
			tile_position = (tile_position & ~0xFFFFu) | io_read16(boss + 0xAEu);
			r82 = 0u;
			check_screen_boundary(boss, &map_base, p_tile_offset, &scroll_offset, &tile_position, &carry);
			io_write16(boss + 0x36u, io_read16(boss + 0x36u) | map_base);
			L_0512C4 = true;
		}
		else if ((io_read8(boss + 0x36u) & 0x10u) == 0u && io_read8(boss + 0xFEu) == 0u)
		{
			scroll_flags &= ~0xFFu;
			scroll_offset = 0u;
			r84 = 0u;
			if ((io_read8(boss + 0x23u) & 0x40u) == 0u)
			{
				tile_position = (tile_position & ~0xFFFFu) | io_read16(boss + 0xAEu);
				fetch_scroll_line_full_scroll_layer(boss, &scroll_flags, &map_base, p_tile_index, p_tile_offset, &scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, &carry);
				L_0511D6 = carry;
				if (!L_0511D6)
				{
					io_write16(boss + 0x76u, tile_position);
					tile_position = (tile_position & ~0xFFFFu) | io_read16(boss + 0xEAu);
					tile_position = tile_position & ~0xF7FFu;
					map_base = (map_base & ~0xFFFFu) | (((map_base & ~0xFF00u) | (r74 & 0xFF00u)) & 0xF7FFu);
					map_base = map_base | (uint16_t)tile_position;
					r74 = map_base;
					tile_position = (tile_position & ~0xFFFFu) | io_read16(boss + 0x22u);
					t1 = ((scroll_flags & ~0xFF00u) | (r65 & 0xFF00u)) & 0x4C02u;
					scroll_flags = (scroll_flags & ~0xFFFFu) | t1;
					r65 = scroll_flags;
					if (t1 != 0u)
						L_051168 = true;
					else
					{
						tile_position = (tile_position & ~0xFFFFu) | io_read16(boss + 0xEAu);
						tile_position = tile_position & ~0xFFF8u;
						tile_position = (tile_position & ~0xFFFFu) | (uint16_t)(tile_position - 1u);
						L_051296 = (uint16_t)tile_position < 2u;
						if (!L_051296)
							L_051168 = true;
					}
					if (!L_051296)
					{
						if (L_051168)
						{
							io_write16(boss + 0x76u, 0u);
							io_write16(boss + 0x36u, io_read16(boss + 0x36u) | map_base);
							L_051180 = true;
						}
					}
				}
			}
			if (L_0511D6 || !L_051296)
			{
				if (L_0511D6 || !L_051180)
				{
					if (!L_0511D6)
					{
						tile_position = (tile_position & ~0xFFFFu) | 0xFFACu;
						fetch_scroll_line_full_scroll_layer(boss, &scroll_flags, &map_base, p_tile_index, p_tile_offset, &scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, &carry);
						tile_position &= ~0xFFFFu;
					}
					io_write16(boss + 0x36u, io_read16(boss + 0x36u) | (map_base & ~0xFF00u) | (r74 & 0xFF00u));
					map_base = map_base & ~0xF8u;
					if ((uint8_t)map_base != 5u)
					{
						if ((uint8_t)map_base != 3u)
						{
							scroll_flags = (scroll_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
							scroll_flags = scroll_flags & ~0xB7FDu;
							r65 = scroll_flags;
							if ((uint16_t)scroll_flags == 2u)
							{
								L_051292 = unk_104300 == 1u || (io_read8(boss + 0xB6u) & 8u) != 0u || (r74 & 0x800u) == 0u;
								if (!L_051292)
								{
									L_0512AA = (r74 & 0x400u) != 0u;
									if (!L_0512AA)
									{
										io_write16(boss + 0x76u, tile_position);
										L_0512AA = (unk_106119 & 0x10u) != 0u;
										if (!L_0512AA)
										{
											scroll_offset = 0u;
											r84 = 0u;
											tile_position = (tile_position & ~0xFFFFu) | io_read16(boss + 0xAEu);
											tile_position = (tile_position & ~0xFFFFu) | (uint16_t)(tile_position - 8u);
											fetch_scroll_line_full_scroll_layer(boss, &scroll_flags, &map_base, p_tile_index, p_tile_offset, &scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, &carry);
											L_0512AA = carry == 0u;
											if (!L_0512AA)
												L_051296 = true;
										}
									}
								}
							}
							if (!L_051292)
							{
								if (!L_0512AA)
								{
									if (!L_0512AA)
									{
										if (!L_0512AA)
										{
											if (!L_051296)
											{
												if (unk_104300 != 0u)
													L_05123C = true;
												else
												{
													scroll_offset = (scroll_offset & ~0xFFFFu) | unk_106032;
													scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(scroll_offset - 0x5F8u);
													L_051292 = (uint16_t)scroll_offset < 0xB9u;
													if (!L_051292)
														L_05123C = true;
												}
												if (!L_051292)
												{
													if (L_05123C)
													{
														L_051292 = io_read8(boss + 0x13u) == 0u;
														if (!L_051292)
														{
															io_write8(boss + 0x32u, 6u);
															L_0512AA = (r74 & 0x400u) != 0u;
															if (!L_0512AA)
															{
																io_write8(boss + 0x32u, 0u);
																L_051292 = true;
															}
														}
													}
												}
											}
										}
									}
								}
							}
						}
						if (!L_051292)
						{
							if (!L_0512AA)
							{
								if (!L_0512AA)
								{
									if (!L_0512AA)
									{
										if (!L_051296)
										{
											if (!L_051292)
											{
												if (!L_051292)
												{
													if (!L_0512AA)
													{
														if (!L_051292)
														{
															L_051180 = io_read8(boss + 0xE5u) != 0u;
															if (!L_051180)
															{
																scroll_offset = 0u;
																r84 = 0u;
																tile_position = (tile_position & ~0xFFFFu) | io_read16(boss + 0xAEu);
																tile_position = (tile_position & ~0xFFFFu) | (uint16_t)(tile_position + 8u);
																fetch_scroll_line_full_scroll_layer(boss, &scroll_flags, &map_base, p_tile_index, p_tile_offset, &scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, &carry);
																L_051180 = carry == 0u;
																if (!L_051180)
																{
																	map_base = map_base & ~0xF8u;
																	L_051180 = (uint8_t)map_base == 3u;
																	if (!L_051180)
																	{
																		io_write16(boss + 0x54u, io_read16(boss + 0x54u) + 8u);
																		L_051292 = true;
																	}
																}
															}
														}
													}
												}
											}
										}
									}
								}
							}
						}
					}
				}
			}
			if (!L_051296 && !L_051292 && !L_0512AA && !L_0512AA && !L_0512AA && !L_051296 && !L_051292 && !L_051292 && !L_0512AA && !L_051292 && !L_051292 && (io_read8(boss + 0x31u) == 5u || unk_104300 != 4u))
				L_0511A0 = true;
			else
			{
				if (!L_051296)
				{
					if (!L_051292)
					{
						if (!L_0512AA)
						{
							if (!L_0512AA)
							{
								if (!L_0512AA)
								{
									if (!L_051296)
									{
										if (!L_051292)
										{
											if (!L_051292)
											{
												if (!L_0512AA)
												{
													if (!L_051292)
													{
														if (!L_051292)
														{
															tile_position = (tile_position & ~0xFFFFu) | io_read16(boss + 0x54u);
															tile_position = (tile_position & ~0xFFFFu) | (uint16_t)(tile_position + io_read16(boss + 0xAEu));
															t2 = tile_position;
															tile_position = (tile_position & ~0xFFFFu) | (uint16_t)(t2 - 8u);
															L_0511A0 = (int16_t)t2 > 8;
														}
													}
												}
											}
										}
									}
								}
							}
						}
					}
				}
				if (L_051296 || L_051292 || L_0512AA || L_0512AA || L_0512AA || L_051296 || L_051292 || L_051292 || L_0512AA || L_051292 || L_051292 || !L_0511A0)
				{
					if (L_051296 || L_051292 || !L_0512AA)
					{
						if (L_051296 || L_051292 || !L_0512AA)
						{
							if (L_051296 || L_051292 || !L_0512AA)
							{
								if (L_051296 || L_051292 || L_051296 || L_051292 || L_051292 || !L_0512AA)
								{
									if (!L_051296)
									{
										if (L_051292 || !L_051296)
										{
											if (!L_051292)
											{
												if (!L_051292)
												{
													if (!L_051292)
													{
														if (!L_051292)
														{
															if (!L_051292)
															{
																io_write8(boss + 2u, io_read8(boss + 2u) | 0x30u);
																tile_position = (tile_position & ~0xFFFFu) | (uint16_t)(0u - tile_position);
																io_write8(boss + 0x24u, 0u);
																io_write8(boss + 0xFu, 1u);
																if (io_read8(boss + 0x13u) != 0u)
																	io_write8(boss + 0xFu, 2u);
															}
														}
													}
												}
											}
											io_write16(boss + 0x76u, tile_position);
										}
									}
									io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x40u);
									scroll_flags = (scroll_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
									t3 = scroll_flags & 0x4C72u;
									scroll_flags = (scroll_flags & ~0xFFFFu) | t3;
									r65 = scroll_flags;
									if (t3 == 0u)
										tile_position = horse_rider_adjust_speed(tile_position, boss);
								}
							}
						}
					}
					L_0512C4 = io_read8(boss + 0x24u) == 0u;
				}
			}
			if (L_0511A0)
			{
				boss_reset_and_spawn_group(boss, &scroll_flags, p_action_flags, p_tile_index, &scroll_offset, &tile_position, p_source_data, p_tile_data_table, p_tile_pattern_table, &carry);
				L_0512C4 = io_read8(boss + 0x24u) == 0u;
			}
		}
		if (L_0512C4)
		{
			map_base = (map_base & ~0xFFFFu) | io_read16(boss + 0x36u);
			r74 = map_base;
			scroll_flags = 1u;
			r65 = 1u;
			if ((map_base & 0x100u) != 0u)
				scroll_flags = (uint8_t)(scroll_flags + 1u);
			io_write8(boss + 0x38u, scroll_flags);
			if ((io_read8(boss + 0x37u) & 0x40u) != 0u)
			{
				io_write8(boss + 3u, io_read8(boss + 3u) & 0xCFu);
				scroll_flags = 0x20u;
				scroll_offset = (scroll_offset & ~0xFFu) | 0x10u;
				if ((map_base & 0x800u) != 0u)
				{
					scroll_flags = 8u;
					scroll_offset = (scroll_offset & ~0xFFu) | 0x20u;
				}
				if ((io_read8(boss + 3u) & 8u) == 0u && io_read8(boss + 0x2Cu) != 4u)
				{
					io_write8(boss + 6u, scroll_flags);
					io_write8(boss + 0x83u, io_read8(boss + 0x83u) & ~8u);
					io_write8(boss + 0x103u, io_read8(boss + 0x103u) & ~8u);
					io_write8(boss + 0x183u, io_read8(boss + 0x183u) & ~8u);
					io_write8(boss + 0x203u, io_read8(boss + 0x203u) & ~8u);
					io_write8(boss + 0x283u, io_read8(boss + 0x283u) & ~8u);
				}
				io_write8(boss + 3u, io_read8(boss + 3u) | scroll_offset);
			}
		}
	}
	scroll_offset = (scroll_offset & ~0xFFFFu) | io_read16(boss + 0xB0u);
	r82 = scroll_offset;
	fetch_scroll_line_with_sprite_check(boss, &map_base, p_tile_index, p_tile_offset, &scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, &carry);
	if (carry)
	{
		t4 = map_base & 0xFu;
		map_base = (map_base & ~0xFFu) | t4;
		if (t4 != 0u || (unk_104300 != 4u && (r74 & 0x800u) != 0u))
		{
			boss_update_stage_transition(boss, &scroll_flags, p_action_flags, &map_base, p_tile_index, p_tile_offset, p_source_data, p_tile_data_table, p_tile_pattern_table, &carry);
			if (carry)
				io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x10u);
			else if ((uint8_t)map_base == 3u)
			{
				scroll_flags = (scroll_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
				scroll_flags = scroll_flags & ~0xB7FDu;
				r65 = scroll_flags;
				if ((uint16_t)scroll_flags != 2u || (io_read8(boss + 0xB6u) & 8u) != 0u)
					io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x10u);
				else
				{
					t5 = r74 & 0x800u;
					map_base = (map_base & ~0xFFFFu) | t5;
					r74 = map_base;
					if (t5 == 0u)
						io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x10u);
				}
			}
		}
		else
		{
			scroll_flags = (scroll_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
			t6 = scroll_flags & 0x402u;
			scroll_flags = (scroll_flags & ~0xFFFFu) | t6;
			r65 = scroll_flags;
			if (t6 == 0u || (io_read8(boss + 0x37u) & 0x40u) != 0u)
			{
				boss_update_stage_transition(boss, &scroll_flags, p_action_flags, &map_base, p_tile_index, p_tile_offset, p_source_data, p_tile_data_table, p_tile_pattern_table, &carry);
				if (carry)
					io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x10u);
				else if ((uint8_t)map_base == 3u)
				{
					scroll_flags = (scroll_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
					scroll_flags = scroll_flags & ~0xB7FDu;
					r65 = scroll_flags;
					if ((uint16_t)scroll_flags != 2u || (io_read8(boss + 0xB6u) & 8u) != 0u)
						io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x10u);
					else
					{
						t5 = r74 & 0x800u;
						map_base = (map_base & ~0xFFFFu) | t5;
						r74 = map_base;
						if (t5 == 0u)
							io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x10u);
					}
				}
			}
			else
			{
				stack_8 = (map_base & ~0xFF00u) | (r74 & 0xFF00u);
				stack = tile_position;
				scroll_offset = (scroll_offset & ~0xFFFFu) | io_read16(boss + 0xB0u);
				scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(scroll_offset - 8u);
				r82 = scroll_offset;
				tile_position = io_read16(boss + 0xAEu);
				scroll_flags &= ~0xFFFFu;
				r65 = scroll_flags;
				fetch_scroll_line_scroll_layer((uint8_t)scroll_flags, boss, &map_base, p_tile_index, p_tile_offset, &scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, &carry);
				map_base = stack_8;
				r74 = map_base;
				tile_position = stack;
				if (carry || io_read16(boss + 0x78u) == 0u || (int16_t)io_read16(boss + 0x78u) < 0)
				{
					boss_update_stage_transition(boss, &scroll_flags, p_action_flags, &map_base, p_tile_index, p_tile_offset, p_source_data, p_tile_data_table, p_tile_pattern_table, &carry);
					if (carry)
						io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x10u);
					else if ((uint8_t)map_base == 3u)
					{
						scroll_flags = (scroll_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
						scroll_flags = scroll_flags & ~0xB7FDu;
						r65 = scroll_flags;
						if ((uint16_t)scroll_flags != 2u || (io_read8(boss + 0xB6u) & 8u) != 0u)
							io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x10u);
						else
						{
							t5 = r74 & 0x800u;
							map_base = (map_base & ~0xFFFFu) | t5;
							r74 = map_base;
							if (t5 == 0u)
								io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x10u);
						}
					}
				}
				else
					io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x10u);
			}
		}
	}
	scroll_offset = (scroll_offset & ~0xFFFFu) | io_read16(boss + 0xB0u);
	scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(0u - scroll_offset);
	r82 = scroll_offset;
	fetch_scroll_line_with_sprite_check(boss, &map_base, p_tile_index, p_tile_offset, &scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, &carry);
	if (carry)
	{
		t7 = map_base & 0xFu;
		map_base = (map_base & ~0xFFu) | t7;
		if (t7 != 0u || (unk_104300 != 4u && (r74 & 0x800u) != 0u))
		{
			boss_handle_riding_transition(boss, &scroll_flags, p_action_flags, &map_base, p_tile_index, p_tile_offset, &scroll_offset, &tile_position, p_source_data, p_tile_data_table, p_tile_pattern_table, &carry);
			if (carry)
			{
				carry = 0u;
				io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x20u);
			}
			else
			{
				carry = (uint8_t)map_base < 3u;
				if ((uint8_t)map_base == 3u)
				{
					scroll_flags = (scroll_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
					scroll_flags = scroll_flags & ~0xB7FDu;
					r65 = scroll_flags;
					if ((uint16_t)scroll_flags != 2u || (io_read8(boss + 0xB6u) & 8u) != 0u)
					{
						carry = 0u;
						io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x20u);
					}
					else
					{
						t8 = r74 & 0x800u;
						carry = 0u;
						map_base = (map_base & ~0xFFFFu) | t8;
						r74 = map_base;
						if (t8 == 0u)
						{
							carry = 0u;
							io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x20u);
						}
					}
				}
			}
		}
		else
		{
			scroll_flags = (scroll_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
			t9 = scroll_flags & 0x402u;
			scroll_flags = (scroll_flags & ~0xFFFFu) | t9;
			r65 = scroll_flags;
			if (t9 == 0u || (io_read8(boss + 0x37u) & 0x40u) != 0u)
			{
				boss_handle_riding_transition(boss, &scroll_flags, p_action_flags, &map_base, p_tile_index, p_tile_offset, &scroll_offset, &tile_position, p_source_data, p_tile_data_table, p_tile_pattern_table, &carry);
				if (carry)
				{
					carry = 0u;
					io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x20u);
				}
				else
				{
					carry = (uint8_t)map_base < 3u;
					if ((uint8_t)map_base == 3u)
					{
						scroll_flags = (scroll_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
						scroll_flags = scroll_flags & ~0xB7FDu;
						r65 = scroll_flags;
						if ((uint16_t)scroll_flags != 2u || (io_read8(boss + 0xB6u) & 8u) != 0u)
						{
							carry = 0u;
							io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x20u);
						}
						else
						{
							t8 = r74 & 0x800u;
							carry = 0u;
							map_base = (map_base & ~0xFFFFu) | t8;
							r74 = map_base;
							if (t8 == 0u)
							{
								carry = 0u;
								io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x20u);
							}
						}
					}
				}
			}
			else
			{
				stack_8 = (map_base & ~0xFF00u) | (r74 & 0xFF00u);
				stack = tile_position;
				scroll_offset = (scroll_offset & ~0xFFFFu) | io_read16(boss + 0xB0u);
				scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(scroll_offset + 8u);
				r82 = scroll_offset;
				tile_position = io_read16(boss + 0xAEu);
				scroll_flags &= ~0xFFFFu;
				r65 = scroll_flags;
				fetch_scroll_line_scroll_layer((uint8_t)scroll_flags, boss, &map_base, p_tile_index, p_tile_offset, &scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, &carry);
				map_base = stack_8;
				r74 = map_base;
				tile_position = stack;
				if (carry || (int16_t)io_read16(boss + 0x78u) >= 0)
				{
					boss_handle_riding_transition(boss, &scroll_flags, p_action_flags, &map_base, p_tile_index, p_tile_offset, &scroll_offset, &tile_position, p_source_data, p_tile_data_table, p_tile_pattern_table, &carry);
					if (carry)
					{
						carry = 0u;
						io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x20u);
					}
					else
					{
						carry = (uint8_t)map_base < 3u;
						if ((uint8_t)map_base == 3u)
						{
							scroll_flags = (scroll_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
							scroll_flags = scroll_flags & ~0xB7FDu;
							r65 = scroll_flags;
							if ((uint16_t)scroll_flags != 2u || (io_read8(boss + 0xB6u) & 8u) != 0u)
							{
								carry = 0u;
								io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x20u);
							}
							else
							{
								t8 = r74 & 0x800u;
								carry = 0u;
								map_base = (map_base & ~0xFFFFu) | t8;
								r74 = map_base;
								if (t8 == 0u)
								{
									carry = 0u;
									io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x20u);
								}
							}
						}
					}
				}
				else
				{
					carry = 0u;
					io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x20u);
				}
			}
		}
	}
	*p_scroll_flags = scroll_flags;
	*p_map_base = map_base;
	*p_scroll_offset = scroll_offset;
	*p_tile_position = tile_position;
	*p_boss = boss;
	*p_carry = carry;
}

/* Fetches the background scroll tile line for the boss, optionally searching for the closest active
   sprite first and adjusting the flags when one is found. */
void fetch_scroll_line_with_sprite_check(uint32_t boss, uint32_t *p_flags, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	uint32_t flags = *p_flags;
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t tile_position = *p_tile_position;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t scroll_flags = 0;
	uint32_t stack = 0, stack_8 = 0;

	tile_position = (tile_position & ~0xFFFFu) | io_read16(boss + 0xAEu);
	if ((io_read8(boss + 0x23u) & 0x20u) != 0u)
		tile_position = (tile_position & ~0xFFFFu) | (uint16_t)(tile_position + 0x2Cu);
	if (unk_105852 == 0u)
	{
		scroll_flags = 0u;
		r65 = 0u;
		fetch_scroll_line_scroll_layer(scroll_flags, boss, &flags, p_tile_index, p_tile_offset, &scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, &carry);
	}
	else
	{
		stack_8 = (scroll_offset & 0xFF00u) | (r82 & 0xFFu) | (r84 & ~0xFFFFu);
		stack = tile_position;
		tile_position = (uint16_t)(tile_position + 1u);
		scroll_offset = (scroll_offset & ~0xFFu) | (r82 & 0xFFu);
		find_closest_sprite_to_point((uint16_t)scroll_offset, (uint16_t)tile_position, boss, &flags, p_tile_offset, p_tile_data_table, &carry);
		scroll_offset = stack_8;
		r82 = scroll_offset;
		r84 = scroll_offset;
		tile_position = stack;
		if (carry && (uint8_t)flags == 3u)
		{
			flags = (flags & ~0xFFFFu) | (uint16_t)((flags & ~0xFF00u) | (r74 & 0xFF00u) | 0x800u);
			r74 = flags;
			carry = 0u;
			tile_position &= ~0xFFFFu;
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		}
		else
		{
			scroll_flags = 0u;
			r65 = 0u;
			fetch_scroll_line_scroll_layer(scroll_flags, boss, &flags, p_tile_index, p_tile_offset, &scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, &carry);
		}
	}
	*p_flags = flags;
	*p_scroll_offset = scroll_offset;
	*p_tile_position = tile_position;
	*p_carry = carry;
}

/* Updates the boss's stage state, either forcing a transition or fetching the scroll tile line and
   spawning or initializing the next boss stage. */
void boss_update_stage_transition(uint32_t boss, uint32_t *p_result_flags, uint32_t *p_sprite_index, uint32_t *p_state_flags, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_source_data, uint32_t *p_tile_pattern_table, uint32_t *p_tile_data_table, uint32_t *p_carry)
{
	uint32_t result_flags = *p_result_flags;
	uint32_t state_flags = *p_state_flags;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0;

	if ((uint8_t)state_flags != 6u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	else if ((io_read8(boss + 0x23u) & 4u) != 0u || (io_read8(boss + 0x22u) & 0x40u) != 0u || (io_read8(boss + 0xBu) & 0x10u) != 0u || io_read8(boss + 0x31u) == 4u)
	{
		state_flags = (state_flags & ~0xFFFFu) | 3u;
		r74 = state_flags;
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	}
	else
	{
		result_flags = (result_flags & ~0xFFu) | io_read8(boss + 0xC0u);
		result_flags = result_flags & ~0xFCu;
		if ((uint8_t)result_flags == 0u || ((uint8_t)result_flags == 1u && (int16_t)io_read16(boss + 0x7Cu) < 0))
		{
			d6 = io_read16(boss + 0xB0u);
			r82 = d6;
			fetch_scroll_line_offset_position(boss, &state_flags, p_tile_index, p_tile_offset, &d6, &ignored, p_tile_pattern_table, p_tile_data_table, &carry);
			if (carry == 0u)
			{
				state_flags = (state_flags & ~0xFFFFu) | 3u;
				r74 = state_flags;
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			}
			else
			{
				io_write8(boss + 0xC0u, io_read8(boss + 0xC0u) | 0x80u);
				if ((io_read8(boss + 0x37u) & 0x40u) != 0u)
					boss_check_riding_spawn(boss, &result_flags, p_sprite_index, &state_flags, p_tile_index, &ignored_2, &ignored, p_source_data, p_tile_pattern_table, p_tile_data_table, &carry);
				else
				{
					carry = 0u;
					io_write8(boss + 0xBu, 0u);
					boss_try_init_stage_two(boss, &result_flags, p_sprite_index, &state_flags, p_tile_index, &ignored_2, &ignored, p_source_data, p_tile_pattern_table, p_tile_data_table, &carry);
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				}
			}
		}
		else
		{
			state_flags = (state_flags & ~0xFFFFu) | 3u;
			r74 = state_flags;
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		}
	}
	*p_result_flags = result_flags;
	*p_state_flags = state_flags;
	*p_carry = carry;
}

/* When the boss's riding flag is set, clears its movement state and spawns it with facing using
   boss_spawn_with_facing, then stores the result. */
void boss_check_riding_spawn(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_result_flags, uint32_t *p_sprite_attributes, uint32_t *p_d6, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t result_flags = *p_result_flags;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;

	if ((io_read8(boss + 0x23u) & 0x20u) != 0u)
	{
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0xA0u);
		io_write16(boss + 0x7Cu, 0u);
		boss_spawn_with_facing(boss, p_spawn_flags, p_sprite_index, &result_flags, p_sprite_attributes, p_d6, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	}
	result_flags = (result_flags & ~0xFFFFu) | 3u;
	r74 = result_flags;
	carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	*p_result_flags = result_flags;
	*p_carry = carry;
}

/* Checks the boss's riding state, fetches the scroll line to decide if the boss can dismount, and either
   spawns the boss with facing or initializes the second stage. */
void boss_handle_riding_transition(uint32_t boss, uint32_t *p_facing_flags, uint32_t *p_spawn_flags, uint32_t *p_state_flags, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_source_data, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	uint32_t facing_flags = *p_facing_flags;
	uint32_t state_flags = *p_state_flags;
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;

	if ((uint8_t)state_flags != 6u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	else if ((io_read8(boss + 0x23u) & 4u) != 0u || (io_read8(boss + 0x22u) & 0x40u) != 0u || (io_read8(boss + 0xBu) & 0x10u) == 0u || io_read8(boss + 0x31u) == 4u)
	{
		state_flags = (state_flags & ~0xFFFFu) | 3u;
		r74 = state_flags;
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	}
	else
	{
		facing_flags = (facing_flags & ~0xFFu) | io_read8(boss + 0xC0u);
		facing_flags = facing_flags & ~0xFCu;
		if ((uint8_t)facing_flags == 0u || ((uint8_t)facing_flags == 1u && (int16_t)io_read16(boss + 0x7Cu) < 0))
		{
			scroll_offset = (scroll_offset & ~0xFFFFu) | io_read16(boss + 0xB0u);
			scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(0u - scroll_offset);
			r82 = scroll_offset;
			fetch_scroll_line_offset_position(boss, &state_flags, p_tile_index, p_tile_offset, &scroll_offset, p_tile_position, p_tile_data_table, p_tile_pattern_table, &carry);
			if (carry == 0u)
			{
				state_flags = (state_flags & ~0xFFFFu) | 3u;
				r74 = state_flags;
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			}
			else
			{
				io_write8(boss + 0xC0u, io_read8(boss + 0xC0u) | 0x80u);
				if ((io_read8(boss + 0x37u) & 0x40u) != 0u)
					boss_check_riding_spawn(boss, &facing_flags, p_spawn_flags, &state_flags, p_tile_index, &scroll_offset, p_tile_position, p_source_data, p_tile_data_table, p_tile_pattern_table, &carry);
				else
				{
					carry = 0u;
					io_write8(boss + 0xBu, 0x10u);
					boss_try_init_stage_two(boss, &facing_flags, p_spawn_flags, &state_flags, p_tile_index, &scroll_offset, p_tile_position, p_source_data, p_tile_data_table, p_tile_pattern_table, &carry);
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				}
			}
		}
		else
		{
			state_flags = (state_flags & ~0xFFFFu) | 3u;
			r74 = state_flags;
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		}
	}
	*p_facing_flags = facing_flags;
	*p_state_flags = state_flags;
	*p_scroll_offset = scroll_offset;
	*p_carry = carry;
}

/* Fetches the background scroll tile line for the boss using a position offset from the boss's stored
   coordinate, and sets the carry flag based on the resulting tile flags. */
void fetch_scroll_line_offset_position(uint32_t boss, uint32_t *p_flags, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t scroll_flags = 0;
	uint32_t tile_position = 0;

	tile_position = (uint16_t)(io_read16(boss + 0xAEu) + 0x30u);
	scroll_flags = 0u;
	r65 = 0u;
	fetch_scroll_line_scroll_layer(scroll_flags, boss, p_flags, p_tile_index, p_tile_offset, &scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, &carry);
	if (carry)
	{
		carry = (uint8_t)*p_flags < 6u;
		if ((uint8_t)*p_flags != 6u)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		else
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	}
	*p_scroll_offset = (*p_scroll_offset & 0xFFFF0000u) | (scroll_offset & 0xFFFFu);
	*p_tile_position = (*p_tile_position & 0xFFFF0000u) | (tile_position & 0xFFFFu);
	*p_carry = carry;
}

/* Processes the horse rider's action by finding the closest sprite and dispatching to the appropriate
   handler such as mount, dismount, charge, or spawn. */
void process_horse_rider_action(uint32_t *p_sprite_data, uint32_t *p_sprite_count, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_closest_distance, uint32_t *p_horse_rider, uint32_t *p_source_data, uint32_t *p_closest_sprite, uint32_t *p_source_data_2)
{
	uint32_t carry = 0;
	uint16_t d6 = 0, target_x = 0, target_y = 0;
	uint16_t t1 = 0;

	t1 = io_read16(*p_horse_rider + 0x22u) & 0x6802u;
	d6 = t1;
	if (t1 != 0u && (d6 & 0x2000u) == 0u && (int16_t)io_read16(*p_horse_rider + 0x7Cu) >= 0)
	{
		io_write8(*p_horse_rider + 0x23u, io_read8(*p_horse_rider + 0x23u) & 0xBFu);
		return;
	}
	target_x = 0u;
	r84 = 0u;
	if ((io_read8(*p_horse_rider + 0x23u) & 8u) != 0u)
	{
		target_x = 0x1Cu;
		r84 = 0x1Cu;
	}
	target_y = io_read16(*p_horse_rider + 0xAEu);
	if (io_read8(*p_horse_rider + 0x6Du) != 0u)
	{
		boss_update_combat_state(*p_horse_rider, p_sprite_data, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_closest_sprite, p_source_data_2);
		return;
	}
	find_closest_sprite_to_point(target_x, target_y, *p_horse_rider, p_sprite_flags, p_closest_distance, p_closest_sprite, &carry);
	if (carry == 0u)
	{
		io_write8(*p_horse_rider + 0x23u, io_read8(*p_horse_rider + 0x23u) & 0xBFu);
		return;
	}
	*p_sprite_flags = LINKED(*p_sprite_flags, *p_sprite_flags & 0xFu);
	*p_sprite_flags = LINKED(*p_sprite_flags, (uint16_t)(*p_sprite_flags << 2));
	switch ((uint16_t)*p_sprite_flags)
	{
	case 60:
		r74 = *p_sprite_flags;
		boss_check_attack_transition(p_sprite_data, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_closest_distance, p_horse_rider, p_source_data, p_closest_sprite, p_source_data_2);
		return;
	case 12:
		r74 = *p_sprite_flags;
		horse_rider_try_mount((uint16_t)*p_closest_distance, *p_horse_rider, *p_closest_sprite);
		return;
	case 24:
		r74 = *p_sprite_flags;
		*p_source_data_2 = horse_rider_charge_check(*p_horse_rider, *p_closest_sprite, *p_source_data_2);
		return;
	case 0:
	case 4:
	case 8:
	case 16:
	case 20:
	case 28:
		r74 = *p_sprite_flags;
		skip_horse_rider_action();
		return;
	case 32:
		*p_closest_distance = (*p_closest_distance & ~0xFFu) | (r79 & 0xFFu);
		r74 = *p_sprite_flags;
		mount_object((uint16_t)*p_closest_distance, *p_horse_rider, *p_closest_sprite);
		return;
	case 36:
		r74 = *p_sprite_flags;
		spawn_boss_group_on_signal(*p_horse_rider, p_sprite_data, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_closest_sprite, p_source_data_2);
		return;
	case 40:
		*p_closest_distance = (*p_closest_distance & ~0xFFu) | (r79 & 0xFFu);
		r74 = *p_sprite_flags;
		horse_rider_approach_target((uint16_t)*p_closest_distance, *p_horse_rider, *p_closest_sprite);
		return;
	case 44:
		*p_closest_distance = (*p_closest_distance & ~0xFFu) | (r79 & 0xFFu);
		r74 = *p_sprite_flags;
		horse_rider_dismount((uint16_t)*p_closest_distance, *p_horse_rider, *p_closest_sprite);
		return;
	case 48:
		r74 = *p_sprite_flags;
		horse_rider_check_mount((uint16_t)*p_closest_distance, *p_horse_rider, *p_closest_sprite);
		return;
	case 52:
		r74 = *p_sprite_flags;
		boss_update_riding_state(*p_horse_rider, p_sprite_data, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_closest_sprite, p_source_data_2);
		return;
	case 56:
		r74 = *p_sprite_flags;
		horse_rider_face_left(*p_horse_rider);
		return;
	}
}

/* Calls horse_rider_approach_target to check mounting only when the group is active and its flag at 0x80
   is set, otherwise does nothing. */
void horse_rider_try_mount(uint16_t sprite_flags, uint32_t horse_rider, uint32_t target)
{
	if (unk_104300 != 5u || (unk_104302 & 0x80u) == 0u)
	{
		skip_horse_rider_action();
		return;
	}
	sprite_flags = (uint16_t)((sprite_flags & ~0xFFu) | (r79 & 0xFFu));
	horse_rider_approach_target(sprite_flags, horse_rider, target);
}

/* Checks whether the horse rider should charge the player: verifies the rider is valid and facing the
   right way, resets combat state, and plays a charge sound. */
uint32_t horse_rider_charge_check(uint32_t horse_rider, uint32_t player, uint32_t sound_data)
{
	uint32_t zero = 0;
	uint8_t sound_byte = 0;

	if (io_read8(horse_rider + 0x31u) >= 4u || (io_read8(horse_rider + 0x22u) & 0x80u) != 0u || (io_read8(horse_rider + 0x60u) & 0x80u) == 0u)
	{
		io_write8(horse_rider + 0x23u, io_read8(horse_rider + 0x23u) & 0xBFu);
		return sound_data;
	}
	zero = check_horse_rider_facing(horse_rider, player);
	if (zero == 0u || (io_read8(horse_rider + 0xEBu) & 0x40u) == 0u)
	{
		io_write8(horse_rider + 0x23u, io_read8(horse_rider + 0x23u) & 0xBFu);
		return sound_data;
	}
	if (io_read8(player + 0x20u) != 0xC1u && io_read8(player + 0x20u) != 0xC0u)
	{
		io_write8(player + 0x60u, io_read8(player + 0x60u) & 0xEFu);
		io_write8(player + 0x31u, 0xFFu);
	}
	reset_object_combat(horse_rider);
	io_write8(horse_rider + 0x13u, 0u);
	sound_byte = 0x1Eu;
	sound_data = queue_or_play_sound(sound_byte, sound_data);
	io_write8(horse_rider + 0x37u, io_read8(horse_rider + 0x37u) | 0x40u);
	skip_horse_rider_action();
	return sound_data;
}

/* An empty function that does nothing. */
void skip_horse_rider_action(void)
{
}

/* Compares the horse rider's facing direction with the player's direction to decide whether the rider
   can shoot at the player, returning whether the shot is allowed. */
uint32_t check_horse_rider_facing(uint32_t horse_rider, uint32_t player)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint16_t d0 = 0;

	if (unk_104300 != 5u)
	{
		zero = (io_read8(horse_rider + 0xBu) & 0x10u) == 0u;
		return zero;
	}
	if ((io_read8(horse_rider + 0xBu) & 0x10u) != 0u)
	{
		d0 = io_read16(horse_rider + 0x50u);
		if (io_read16(player + 0x50u) <= d0)
		{
			zero = 1u;
			r65 = d0;
			return zero;
		}
		zero = ((((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFBu) >> 2) & 1u;
		r65 = d0;
		return zero;
	}
	d0 = io_read16(horse_rider + 0x50u);
	if (io_read16(player + 0x50u) <= d0)
	{
		zero = ((((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFBu) >> 2) & 1u;
		r65 = d0;
		return zero;
	}
	zero = 1u;
	r65 = d0;
	return zero;
}

/* Mounts the object onto a mount, sets its vertical speed, and flags the mount as active. */
void mount_object(uint16_t vertical_speed, uint32_t object, uint32_t mount_record)
{
	if ((io_read8(object + 0x23u) & 0x40u) == 0u)
		io_write8(object + 0x12u, 0u);
	io_write16(object + 0x54u, io_read16(object + 0x54u) + vertical_speed);
	io_write16(object + 0x56u, 0u);
	io_write8(object + 0x23u, io_read8(object + 0x23u) | 0x40u);
	io_write32(object + 0xDCu, mount_record);
	io_write8(object + 0x37u, io_read8(object + 0x37u) | 0x40u);
	skip_horse_rider_action();
}

/* When the boss is signalled to spawn, clears its combat state and spawns a boss group facing right,
   then adjusts scroll positions and clears velocities. */
void spawn_boss_group_on_signal(uint32_t boss, uint32_t *p_sprite_data, uint32_t *p_count_out, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data, uint32_t *p_sub_object, uint32_t *p_source_data_2)
{
	uint32_t sprite_data = *p_sprite_data;
	uint32_t sub_object = *p_sub_object;
	uint32_t carry = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint16_t t1 = 0;

	if (io_read8(boss + 0x31u) == 3u)
	{
		sprite_data = (sprite_data & ~0xFFFFu) | io_read16(boss + 0x22u);
		t1 = sprite_data & 0xCC76u;
		sprite_data = (sprite_data & ~0xFFFFu) | t1;
		r65 = sprite_data;
		if (t1 == 0u && io_read8(boss + 0x13u) == 0u && io_read8(boss + 0x2Eu) == 0u && (io_read8(boss + 0x22u) & 2u) == 0u)
		{
			carry = reset_object_combat_state(boss);
			io_write32(boss + 0xC4u, sub_object);
			io_write8(sub_object + 2u, io_read8(sub_object + 2u) & 0x7Fu);
			io_write8(sub_object + 0x82u, io_read8(sub_object + 0x82u) & 0x7Fu);
			io_write8(sub_object + 0x60u, io_read8(sub_object + 0x60u) & 0xEFu);
			io_write8(boss + 0x32u, 6u);
			count = 0x21u;
			r65 = 0x21u;
			spawn_boss_group_plain(boss, &count, p_count_out, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data_2);
			boss_group_spawn_facing_right(boss, &sprite_data, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, p_source_data, &sub_object, p_source_data_2, &carry);
			carry = advance_sprite_scroll(boss);
			io_write16(boss + 0x54u, io_read16(boss + 0x54u) - 0x14u);
			io_write16(boss + 0xAEu, io_read16(boss + 0xAEu) + 0x14u);
			io_write16(boss + 0x64u, 8u);
			io_write16(boss + 0x66u, 0xCu);
			io_write16(boss + 0x68u, 0u);
			io_write16(boss + 0x6Au, 0u);
			io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8000u);
			io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0x9278u);
			io_write8(boss + 0x35u, 0x10u);
			clear_object_velocities(boss);
		}
	}
	*p_sprite_data = sprite_data;
	*p_sub_object = sub_object;
}

/* Checks whether the horse rider is close enough to a target ahead of it to mount it, setting the mount
   flags and storing the target when the gap is large enough. */
void horse_rider_approach_target(uint16_t speed, uint32_t horse_rider, uint32_t target)
{
	uint16_t d0 = 0;
	uint16_t t1 = 0, t2 = 0;

	if ((io_read8(horse_rider + 0x36u) & 0x10u) != 0u)
	{
		horse_rider_mount(speed, horse_rider, target);
		return;
	}
	if (io_read16(target + 0x78u) == 0u)
	{
		t1 = io_read16(horse_rider + 0x50u);
		t2 = io_read16(target + 0x50u);
		d0 = (uint16_t)(t2 - t1);
		r65 = d0;
		if (t1 <= t2 && d0 >= 0x2Au)
		{
			io_write16(horse_rider + 0x36u, io_read16(horse_rider + 0x36u) | 0x40u);
			io_write8(horse_rider + 0xFEu, 1u);
			io_write16(horse_rider + 0x54u, io_read16(horse_rider + 0x54u) + speed);
			io_write16(horse_rider + 0x56u, 0u);
			io_write32(horse_rider + 0xDCu, target);
			io_write8(horse_rider + 3u, io_read8(horse_rider + 3u) & 0xCFu);
			io_write8(horse_rider + 3u, io_read8(horse_rider + 3u) | 0x10u);
			io_write8(horse_rider + 6u, 0x20u);
			return;
		}
	}
	io_write8(target + 0x35u, io_read8(target + 0x35u) + 1u);
	horse_rider_mount(speed, horse_rider, target);
}

/* Dismounts the horse rider by adjusting its position and speed, setting its target, and changing its
   animation state flags. */
void horse_rider_dismount(uint16_t speed, uint32_t horse_rider, uint32_t target)
{
	if (unk_104300 != 3u || (io_read8(horse_rider + 0x22u) & 0x40u) == 0u)
	{
		io_write16(horse_rider + 0x54u, io_read16(horse_rider + 0x54u) + speed);
		io_write16(horse_rider + 0x56u, 0u);
		io_write16(horse_rider + 0x54u, io_read16(horse_rider + 0x54u) - 4u);
		io_write32(horse_rider + 0xDCu, target);
		io_write16(horse_rider + 0x36u, io_read16(horse_rider + 0x36u) | 0x1840u);
		io_write8(horse_rider + 3u, io_read8(horse_rider + 3u) & 0xCFu);
		io_write8(horse_rider + 3u, io_read8(horse_rider + 3u) | 0x20u);
	}
}

/* If the game state or the rider's flags block mounting, it falls back to a normal mount; otherwise it
   sets the rider's offset-6 timer to initiate the mount sequence. */
void horse_rider_check_mount(uint16_t speed, uint32_t horse_rider, uint32_t target)
{
	if (unk_104300 == 5u || (io_read8(horse_rider + 0x22u) & 4u) == 0u || io_read8(horse_rider + 0x13u) == 0u || io_read16(target + 0x78u) == 0u)
	{
		speed = (uint16_t)((speed & ~0xFFu) | (r79 & 0xFFu));
		horse_rider_mount(speed, horse_rider, target);
		return;
	}
	io_write8(horse_rider + 6u, 0x40u);
}

/* Mounts the horse rider by adjusting its position and speed, setting its target, and changing its
   animation state flags. */
void horse_rider_mount(uint16_t speed, uint32_t horse_rider, uint32_t target)
{
	io_write16(horse_rider + 0x36u, io_read16(horse_rider + 0x36u) | 0x1040u);
	io_write16(horse_rider + 0x54u, io_read16(horse_rider + 0x54u) + speed);
	io_write16(horse_rider + 0x56u, 0u);
	io_write32(horse_rider + 0xDCu, target);
	io_write8(horse_rider + 3u, io_read8(horse_rider + 3u) & 0xCFu);
	io_write8(horse_rider + 3u, io_read8(horse_rider + 3u) | 0x10u);
	io_write8(horse_rider + 6u, 0x20u);
}

/* Handles the boss's riding state, checking for the dismount trigger or the facing direction, and
   updates the combat state or spawns the boss if dismounting. */
void boss_update_riding_state(uint32_t boss, uint32_t *p_action_word, uint32_t *p_sprite_word, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t source_data = *p_source_data_2;
	uint32_t carry = 0;
	uint32_t a5 = 0, ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	if (io_read8(boss + 0x31u) != 3u)
		return;
	if (unk_104300 == 3u)
	{
		if ((io_read8(boss + 0xEBu) & 0x40u) == 0u)
			return;
		io_write32(boss + 0xDCu, source_data);
		io_write8(source_data + 0x60u, 0u);
		io_write8(boss + 0x60u, 0u);
		io_write8(boss + 0x6Cu, 0u);
		io_write8(source_data + 0x42u, 1u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8000u);
		io_write8(boss + 0x35u, 0x36u);
		io_write8(boss + 0x31u, 5u);
		clear_object_velocities(boss);
		carry = reset_object_combat_state(boss);
		carry = advance_sprite_scroll(boss);
		*p_source_data_2 = a5;
		boss_spawn_with_facing(boss, p_action_word, p_sprite_word, p_sprite_flags, p_sprite_attributes, &ignored, &ignored_2, p_source_data, p_source_data_2, p_object_slot);
		return;
	}
	*p_action_word = (*p_action_word & ~0xFFFFu) | io_read16(boss + 0x22u);
	t1 = *p_action_word & 0x4C76u;
	*p_action_word = (*p_action_word & ~0xFFFFu) | t1;
	r65 = *p_action_word;
	if (t1 != 0u)
	{
		return;
	}
	*p_sprite_word = (*p_sprite_word & ~0xFFu) | io_read8(boss + 0x70u);
	*p_sprite_word = *p_sprite_word & ~0xF0u;
	if ((uint8_t)*p_sprite_word != 4u)
	{
		return;
	}
	io_write16(boss + 0x7Au, 0u);
	io_write16(boss + 0x78u, 0u);
	io_write16(boss + 0x7Eu, 0u);
	io_write16(boss + 0x7Cu, 0u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8000u);
	io_write8(boss + 0x6Du, 1u);
	io_write32(boss + 0xDCu, source_data);
	io_write8(source_data + 0x60u, 0u);
	io_write8(boss + 0x60u, 0u);
	io_write8(boss + 0x6Cu, 0u);
	io_write8(source_data + 0x42u, 1u);
	*p_source_data_2 = source_data;
	boss_update_combat_state(boss, p_action_word, p_sprite_word, p_sprite_flags, p_sprite_attributes, p_source_data, p_source_data_2, p_object_slot);
}

/* Reads the boss's action word and either spawns its first group via
   select_sprite_index_and_spawn_boss_groups or resets its combat state and timer when not ready to
   spawn. */
void boss_update_combat_state(uint32_t boss, uint32_t *p_action_word, uint32_t *p_sprite_word, uint32_t *p_sprite_flags, uint32_t *p_count_3, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t action_word = *p_action_word;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	action_word = (action_word & ~0xFFFFu) | io_read16(boss + 0x22u);
	action_word = action_word & ~0xEDFFu;
	if ((uint16_t)action_word == 0x200u)
		r65 = action_word;
	else if (io_read8(boss + 0x2Eu) != 0u)
		select_sprite_index_and_spawn_boss_groups(boss, &action_word, p_sprite_word, p_sprite_flags, p_count_3, &ignored, &ignored_2, p_source_data, p_source_data_2, p_object_slot, &carry);
	else
	{
		io_write8(boss + 0x6Du, 0u);
		io_write8(boss + 0x35u, 0u);
		io_write8(boss + 0x31u, 5u);
		carry = reset_object_combat_state(boss);
		r65 = action_word;
	}
	*p_action_word = action_word;
}

/* Sets the horse rider's facing direction to left and flags it for a direction change. */
void horse_rider_face_left(uint32_t horse_rider)
{
	io_write16(horse_rider + 0x50u, io_read16(horse_rider + 0x50u) - 4u);
	io_write16(horse_rider + 0x36u, io_read16(horse_rider + 0x36u) | 0x2000u);
}

/* Adds the horse rider's horizontal speed to its position, reading the speed from the object's own speed
   field. */
uint32_t horse_rider_adjust_speed(uint32_t speed, uint32_t horse_rider)
{
	speed = (speed & ~0xFFFFu) | io_read16(horse_rider + 0x76u);
	io_write16(horse_rider + 0x54u, io_read16(horse_rider + 0x54u) + speed);
	io_write16(horse_rider + 0x56u, 0u);
	return speed;
}

/* Counts down a dismount timer at offset 0x39 and resets the rider's animations when it reaches one, or
   resets animations when the dismount flag at offset 0x31 is active or the rider is facing away. */
void horse_rider_update_dismount_timer(uint32_t horse_rider)
{
	uint8_t t1 = 0;

	if (io_read8(horse_rider + 0x39u) != 0u)
	{
		t1 = io_read8(horse_rider + 0x39u);
		io_write8(horse_rider + 0x39u, t1 - 1u);
		if (t1 != 1u)
			return;
		horse_rider_reset_animations(horse_rider);
		return;
	}
	if (io_read8(horse_rider + 0x31u) == 4u)
		return;
	if ((io_read8(horse_rider + 3u) & 0x80u) != 0u)
	{
		horse_rider_reset_animations(horse_rider);
		return;
	}
}

/* Clears the horse rider's animation state flags across multiple animation slots and resets its facing
   direction. */
void horse_rider_reset_animations(uint32_t horse_rider)
{
	io_write8(horse_rider + 0x39u, 0u);
	io_write8(horse_rider + 3u, io_read8(horse_rider + 3u) & 0x7Fu);
	io_write8(horse_rider + 0x83u, io_read8(horse_rider + 0x83u) & 0x7Fu);
	io_write8(horse_rider + 0x103u, io_read8(horse_rider + 0x103u) & 0x7Fu);
	io_write8(horse_rider + 0x183u, io_read8(horse_rider + 0x183u) & 0x7Fu);
	io_write8(horse_rider + 0x203u, io_read8(horse_rider + 0x203u) & 0x7Fu);
	io_write8(horse_rider + 0x283u, io_read8(horse_rider + 0x283u) & 0x7Fu);
	if (io_read8(horse_rider + 0x6Cu) != 0u)
		io_write8(horse_rider + 0x60u, 0xC0u);
}

/* Spawns the boss's sprite groups when its spawn state has no active group left, advancing the scroll
   and resetting the combat state. */
void boss_spawn_on_clear(uint32_t boss, uint32_t *p_sprite_flags, uint32_t *p_animation_link, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_flags_2, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t animation_link = *p_animation_link;
	uint32_t carry = 0;
	uint8_t d2 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, sprite_index = 0;
	uint16_t t1 = 0, t2 = 0;

	if (io_read8(boss + 0xFAu) != 0u)
	{
		if (io_read8(boss + 0xFAu) == 1u)
		{
			io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8000u);
			io_write8(boss + 0x60u, 0u);
			io_write8(boss + 0x6Cu, 0u);
			io_write8(boss + 0x13u, 0u);
			sprite_flags = (sprite_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
			t1 = sprite_flags & 0x4C06u;
			sprite_flags = (sprite_flags & ~0xFFFFu) | t1;
			if (t1 == 0u)
			{
				if (io_read8(boss + 0x2Cu) == 4u)
				{
					io_write8(boss + 6u, io_read8(boss + 0xE4u));
					io_write8(boss + 0x83u, io_read8(boss + 0x83u) & ~8u);
					io_write8(boss + 0x103u, io_read8(boss + 0x103u) & ~8u);
					io_write8(boss + 0x183u, io_read8(boss + 0x183u) & ~8u);
					io_write8(boss + 0x203u, io_read8(boss + 0x203u) & ~8u);
					io_write8(boss + 0x283u, io_read8(boss + 0x283u) & ~8u);
				}
				if ((io_read8(boss + 0x23u) & 1u) != 0u)
					carry = advance_sprite_scroll(boss);
				if ((io_read8(boss + 3u) & 0x20u) != 0u)
					boss_stage_enter_left(boss, &sprite_flags, &animation_link, p_sprite_index, p_sprite_attributes, &ignored_2, p_sprite_flags_2, &ignored_4, p_source_data, p_source_data_2, &carry);
				else
				{
					io_write8(boss + 0x31u, 5u);
					io_write8(boss + 0x35u, 0x43u);
					sprite_index = 0xAu;
					boss_spawn_first_group(boss, &sprite_index, &animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
					sprite_flags = 9u;
					boss_spawn_followup_group(boss, &sprite_flags, &animation_link, p_sprite_index, p_sprite_attributes, &ignored_2, p_sprite_flags_2, &ignored_4, p_source_data, p_source_data_2, &carry);
					io_write16(boss + 0x78u, 0x200u);
					io_write8(boss + 0xBu, 0u);
					io_write8(boss + 0x26u, 0x40u);
					io_write8(boss + 0xCCu, 0x40u);
					carry = reset_object_combat_state(boss);
					io_write8(boss + 2u, io_read8(boss + 2u) | 2u);
				}
			}
		}
		else
		{
			io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8000u);
			io_write8(boss + 0x60u, 0u);
			io_write8(boss + 0x6Cu, 0u);
			io_write8(boss + 0x13u, 0u);
			sprite_flags = (sprite_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
			t2 = sprite_flags & 0x6C06u;
			sprite_flags = (sprite_flags & ~0xFFFFu) | t2;
			if (t2 == 0u)
			{
				if (io_read8(boss + 0x2Cu) == 4u)
				{
					io_write8(boss + 6u, io_read8(boss + 0xE4u));
					io_write8(boss + 0x83u, io_read8(boss + 0x83u) & ~8u);
					io_write8(boss + 0x103u, io_read8(boss + 0x103u) & ~8u);
					io_write8(boss + 0x183u, io_read8(boss + 0x183u) & ~8u);
					io_write8(boss + 0x203u, io_read8(boss + 0x203u) & ~8u);
					io_write8(boss + 0x283u, io_read8(boss + 0x283u) & ~8u);
				}
				if ((io_read8(boss + 0x23u) & 1u) != 0u)
					carry = advance_sprite_scroll(boss);
				if ((io_read8(boss + 3u) & 0x20u) != 0u)
					boss_stage_enter_left(boss, &sprite_flags, &animation_link, p_sprite_index, p_sprite_attributes, &ignored_2, p_sprite_flags_2, &ignored_4, p_source_data, p_source_data_2, &carry);
				else
				{
					io_write8(boss + 0x31u, 5u);
					sprite_flags = (sprite_flags & ~0xFFu) | 0x4Fu;
					animation_link = (animation_link & ~0xFFFFu) | 0xFE00u;
					d2 = 0x10u;
					r70 = (r70 & ~0xFFu) | 0x10u;
					if (io_read16(boss + 0x54u) < 0x50u)
					{
						io_write8(boss + 0xBu, d2);
						io_write8(boss + 0x35u, sprite_flags);
						io_write16(boss + 0x78u, animation_link);
						sprite_index = 0xAu;
						boss_spawn_first_group(boss, &sprite_index, &animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
						sprite_flags = 9u;
						boss_spawn_followup_group(boss, &sprite_flags, &animation_link, p_sprite_index, p_sprite_attributes, &ignored_2, p_sprite_flags_2, &ignored_4, p_source_data, p_source_data_2, &carry);
						carry = reset_object_combat_state(boss);
					}
					else
					{
						sprite_flags = (sprite_flags & ~0xFFu) | (uint8_t)(sprite_flags + 1u);
						animation_link = (animation_link & ~0xFFFFu) | (uint16_t)(0u - animation_link);
						d2 = 0u;
						r70 &= ~0xFFu;
						if (io_read16(boss + 0x54u) < 0x90u)
						{
							io_write8(boss + 0xBu, d2);
							io_write8(boss + 0x35u, sprite_flags);
							io_write16(boss + 0x78u, animation_link);
							sprite_index = 0xAu;
							boss_spawn_first_group(boss, &sprite_index, &animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
							sprite_flags = 9u;
							boss_spawn_followup_group(boss, &sprite_flags, &animation_link, p_sprite_index, p_sprite_attributes, &ignored_2, p_sprite_flags_2, &ignored_4, p_source_data, p_source_data_2, &carry);
							carry = reset_object_combat_state(boss);
						}
						else
						{
							io_write8(boss + 0x35u, 0x54u);
							carry = reset_object_combat_state(boss);
							r67 = (r67 & ~0xFFu) | (animation_link & 0xFFu);
						}
					}
				}
			}
		}
	}
	*p_sprite_flags = sprite_flags;
	*p_animation_link = animation_link;
}

/* Checks the boss's action flags and spawn conditions, then spawns the boss or resets its state when the
   action sequence finishes. */
void check_boss_spawn_ready(uint32_t boss, uint32_t *p_action_flags, uint32_t *p_sprite_flags, uint32_t *p_y_position, uint32_t *p_sprite_word, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t action_flags = *p_action_flags;
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0;

	if ((unk_106119 & 0x20u) != 0u)
	{
		action_flags = (action_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
		t1 = action_flags & 0x5E7Eu;
		action_flags = (action_flags & ~0xFFFFu) | t1;
		if (t1 == 0u)
		{
			io_write8(boss + 0x60u, 0u);
			io_write8(boss + 0x6Cu, 0u);
			io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8000u);
			io_write8(boss + 0x13u, 0u);
			if (io_read8(boss + 0x2Eu) != 0u)
				init_boss_from_spawn_params(boss, &action_flags, &sprite_flags, p_y_position, p_sprite_word, p_active_flag, p_source_data, p_source_data_2);
			else if ((io_read8(boss + 3u) & 0x20u) != 0u)
				boss_stage_enter_left(boss, &action_flags, &sprite_flags, p_y_position, p_sprite_word, &ignored, p_active_flag, &ignored_2, p_source_data, p_source_data_2, &carry);
			else
			{
				io_write8(boss + 0x31u, 5u);
				io_write8(boss + 0x6Cu, 0u);
				io_write8(boss + 0x35u, 0x57u);
			}
		}
	}
	else if ((unk_104302 & 0x80u) != 0u)
	{
		io_write8(boss + 0x60u, 0u);
		io_write8(boss + 0x6Cu, 0u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8000u);
		action_flags = (action_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
		sprite_flags = (sprite_flags & ~0xFFFFu) | (uint16_t)action_flags;
		t2 = sprite_flags & 0x402u;
		sprite_flags = (sprite_flags & ~0xFFFFu) | t2;
		r67 = sprite_flags;
		if (t2 != 0u)
		{
			sprite_flags = (sprite_flags & ~0xFFu) | 0x10u;
			r67 = (r67 & ~0xFFu) | (sprite_flags & 0xFFu);
			if ((int16_t)io_read16(boss + 0x78u) < 0)
				io_write8(boss + 0xBu, sprite_flags);
			else if (io_read16(boss + 0x78u) != 0u)
			{
				sprite_flags &= ~0xFFu;
				r67 &= ~0xFFu;
				io_write8(boss + 0xBu, sprite_flags);
			}
			if (unk_104300 == 5u && io_read16(boss + 0x78u) == 0u)
				io_write8(boss + 0xBu, 0u);
		}
		t3 = action_flags & 0x5E7Eu;
		action_flags = (action_flags & ~0xFFFFu) | t3;
		if (t3 == 0u)
			reset_boss_after_spawn(boss, &action_flags, &sprite_flags, p_y_position, p_sprite_word, p_active_flag, p_source_data, p_source_data_2);
	}
	else if ((unk_1060AD & 1u) != 0u)
	{
		if (unk_104318 == 0u)
			io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0x7FFFu);
		else
		{
			io_write8(boss + 0x60u, 0u);
			io_write8(boss + 0x6Cu, 0u);
			io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8000u);
			action_flags = (action_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
			sprite_flags = (sprite_flags & ~0xFFFFu) | (uint16_t)action_flags;
			t2 = sprite_flags & 0x402u;
			sprite_flags = (sprite_flags & ~0xFFFFu) | t2;
			r67 = sprite_flags;
			if (t2 != 0u)
			{
				sprite_flags = (sprite_flags & ~0xFFu) | 0x10u;
				r67 = (r67 & ~0xFFu) | (sprite_flags & 0xFFu);
				if ((int16_t)io_read16(boss + 0x78u) < 0)
					io_write8(boss + 0xBu, sprite_flags);
				else if (io_read16(boss + 0x78u) != 0u)
				{
					sprite_flags &= ~0xFFu;
					r67 &= ~0xFFu;
					io_write8(boss + 0xBu, sprite_flags);
				}
				if (unk_104300 == 5u && io_read16(boss + 0x78u) == 0u)
					io_write8(boss + 0xBu, 0u);
			}
			t3 = action_flags & 0x5E7Eu;
			action_flags = (action_flags & ~0xFFFFu) | t3;
			if (t3 == 0u)
				reset_boss_after_spawn(boss, &action_flags, &sprite_flags, p_y_position, p_sprite_word, p_active_flag, p_source_data, p_source_data_2);
		}
	}
	*p_action_flags = action_flags;
	*p_sprite_flags = sprite_flags;
}

/* Resets the boss's spawn flag and either spawns the initial group or sets the boss's action to idle. */
void reset_boss_after_spawn(uint32_t boss, uint32_t *p_action_flags, uint32_t *p_sprite_flags, uint32_t *p_y_position, uint32_t *p_sprite_word, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	io_write8(boss + 0x13u, 0u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8000u);
	if (io_read8(boss + 0x2Eu) != 0u)
		init_boss_from_spawn_params(boss, p_action_flags, p_sprite_flags, p_y_position, p_sprite_word, p_active_flag, p_source_data, p_source_data_2);
	else if ((io_read8(boss + 0x36u) & 4u) == 0u || (io_read8(boss + 3u) & 0x20u) == 0u)
	{
		io_write8(boss + 0x31u, 5u);
		io_write8(boss + 0x6Cu, 0u);
		io_write8(boss + 0x35u, 0x2Du);
	}
	else
		boss_stage_enter_left(boss, p_action_flags, p_sprite_flags, p_y_position, p_sprite_word, &ignored, p_active_flag, &ignored_2, p_source_data, p_source_data_2, &carry);
}

/* Spawns the boss's initial sprite group by calling select_sprite_index_and_spawn_boss_groups with the
   boss's action parameters. */
void init_boss_from_spawn_params(uint32_t boss, uint32_t *p_action_type, uint32_t *p_sprite_word, uint32_t *p_y_position, uint32_t *p_sprite_flags, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	select_sprite_index_and_spawn_boss_groups(boss, p_action_type, p_sprite_word, p_y_position, p_sprite_flags, &ignored, p_active_flag, &ignored_2, p_source_data, p_source_data_2, &carry);
}

/* Sets the object's word at offset 0x54 to a walk speed from a table, indexed by the object's direction
   at offset 0x20. */
void set_horse_walk_speed(uint32_t object)
{
	io_write16(object + 0x54u, mem_read16(TABLE32(data_067a76, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104300 << 2)) + (uint16_t)((io_read8(object + 0x20u) & 3u) << 1)));
}

/* Decrements the boss's timer each frame, plays a sound and returns when it reaches zero, otherwise
   ticks the boss's action. */
void decrement_boss_timer_and_tick(uint32_t boss, uint32_t *p_timer, uint32_t *p_sprite_flags, uint32_t *p_y_position, uint32_t *p_sprite_word, uint32_t *p_unused_data, uint32_t *p_unused_data_a3, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t timer = *p_timer;
	uint8_t sound_byte = 0;
	uint32_t a1 = 0;

	if ((uint8_t)timer == 0u)
	{
		a1 = io_read32(boss + 0xE6u);
		mem_write8(a1, mem_read8(a1) + 1u);
		sound_byte = 0x6Eu;
		*p_source_data_2 = queue_or_play_sound(sound_byte, *p_source_data_2);
		return;
	}
	timer = (timer & ~0xFFu) | (uint8_t)(timer - 1u);
	*p_timer = timer;
	horse_rider_leave_mount(boss, p_timer, p_sprite_flags, p_y_position, p_sprite_word, p_unused_data, p_unused_data_a3, p_source_data, p_source_data_2);
}

/* Dismounts a horse rider by type: spawns the dismount animation, plays the sound, sets the priority
   flags, and updates the rider's sprite and animation state. */
void horse_rider_leave_mount(uint32_t horse_rider, uint32_t *p_dismount_type, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_table, uint32_t *p_sprite_data, uint32_t *p_sound_handle)
{
	uint32_t dismount_type = *p_dismount_type;
	uint32_t sound_handle = *p_sound_handle;
	uint32_t carry = 0, extend = 0;
	uint8_t d6 = 0, score_flags = 0, sound_byte = 0;
	uint32_t a1 = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0;
	uint16_t t1 = 0;

	io_write8(horse_rider + 0x6Fu, 0u);
	if ((uint8_t)dismount_type < 2u)
	{
		stack = (dismount_type & ~0xFF00u) | (r65 & 0xFF00u);
		set_sprite_priority_flags(horse_rider);
		sound_byte = 0x5Du;
		sound_handle = queue_or_play_sound(sound_byte, sound_handle);
		dismount_type = stack;
		d6 = 6u;
		if ((uint8_t)dismount_type != 0u)
			d6 = 0xAu;
		dismount_type = (dismount_type & ~0xFFu) | io_read8(horse_rider + 0xFFu);
		dismount_type = dismount_type & ~0xFFFCu;
		r65 = dismount_type;
		carry = (uint8_t)(dismount_type + 4u) < (uint8_t)dismount_type;
		extend = carry;
		dismount_type = (dismount_type & ~0xFFu) | (uint8_t)(dismount_type + 4u);
		score_flags = (uint8_t)(m68k_shift(M68K_LSL, 1u, (uint8_t)dismount_type, extend, 8) + d6);
		update_bonus_score_display(score_flags, p_animation_link, p_sprite_flags, p_sprite_attributes, p_sprite_data, &sound_handle);
	}
	else if ((uint8_t)dismount_type != 2u)
	{
		if ((io_read8(horse_rider + 0x27u) & 2u) != 0u)
		{
			set_sprite_priority_flags(horse_rider);
			sound_byte = 0x18u;
			sound_handle = queue_or_play_sound(sound_byte, sound_handle);
			d6 = 9u;
			dismount_type = (dismount_type & ~0xFFu) | io_read8(horse_rider + 0xFFu);
			dismount_type = dismount_type & ~0xFFFCu;
			r65 = dismount_type;
			carry = (uint8_t)(dismount_type + 4u) < (uint8_t)dismount_type;
			extend = carry;
			dismount_type = (dismount_type & ~0xFFu) | (uint8_t)(dismount_type + 4u);
			score_flags = (uint8_t)(m68k_shift(M68K_LSL, 1u, (uint8_t)dismount_type, extend, 8) + d6);
			update_bonus_score_display(score_flags, p_animation_link, p_sprite_flags, p_sprite_attributes, p_sprite_data, &sound_handle);
		}
		else
		{
			io_write8(horse_rider + 0x27u, io_read8(horse_rider + 0x27u) | 2u);
			if (io_read8(horse_rider + 0x31u) != 5u && io_read8(horse_rider + 0x2Cu) != 0u && io_read8(horse_rider + 0x2Eu) == 0u && io_read8(horse_rider + 0x75u) != 5u)
			{
				dismount_type = (dismount_type & ~0xFFFFu) | io_read16(horse_rider + 0x22u);
				t1 = dismount_type & 0xF824u;
				dismount_type = (dismount_type & ~0xFFFFu) | t1;
				r65 = dismount_type;
				if (t1 == 0u)
					horse_rider_update_animation(horse_rider, &dismount_type, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored, &ignored_2, p_sprite_table, p_sprite_data, &sound_handle);
			}
			dismount_type = (dismount_type & ~0xFFu) | io_read8(horse_rider + 0x1Bu);
			dismount_type = (dismount_type & ~0xFFu) | (uint8_t)(dismount_type << 1);
			io_write8(horse_rider + 0x1Bu, dismount_type);
			a1 = io_read32(horse_rider + 0xE6u);
			mem_write8(a1 + 0x11u, io_read8(horse_rider + 0x27u));
			mem_write8(a1 + 0x14u, io_read8(horse_rider + 0x1Bu));
			set_sprite_priority_flags(horse_rider);
			sound_byte = 0x18u;
			sound_handle = queue_or_play_sound(sound_byte, sound_handle);
		}
	}
	else if ((io_read8(horse_rider + 0x27u) & 1u) != 0u)
	{
		set_sprite_priority_flags(horse_rider);
		sound_byte = 0x18u;
		sound_handle = queue_or_play_sound(sound_byte, sound_handle);
		d6 = 9u;
		dismount_type = (dismount_type & ~0xFFu) | io_read8(horse_rider + 0xFFu);
		dismount_type = dismount_type & ~0xFFFCu;
		r65 = dismount_type;
		carry = (uint8_t)(dismount_type + 4u) < (uint8_t)dismount_type;
		extend = carry;
		dismount_type = (dismount_type & ~0xFFu) | (uint8_t)(dismount_type + 4u);
		score_flags = (uint8_t)(m68k_shift(M68K_LSL, 1u, (uint8_t)dismount_type, extend, 8) + d6);
		update_bonus_score_display(score_flags, p_animation_link, p_sprite_flags, p_sprite_attributes, p_sprite_data, &sound_handle);
	}
	else
	{
		io_write8(horse_rider + 0x27u, io_read8(horse_rider + 0x27u) | 1u);
		a1 = io_read32(horse_rider + 0xE6u);
		mem_write8(a1 + 0x11u, io_read8(horse_rider + 0x27u));
		mem_write8(a1 + 0x14u, io_read8(horse_rider + 0x1Bu));
		set_sprite_priority_flags(horse_rider);
		sound_byte = 0x18u;
		sound_handle = queue_or_play_sound(sound_byte, sound_handle);
	}
	*p_dismount_type = dismount_type;
	*p_sound_handle = sound_handle;
}

/* Loads the horse rider's state byte and delegates to the common state machine runner to execute the
   current step. */
void run_horse_rider_state_step(uint32_t *p_action_word, uint32_t *p_sprite_count, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_closest_distance, uint32_t *p_source_data_2, uint32_t *p_horse_rider, uint32_t *p_source_data, uint32_t *p_object_slot)
{
	uint32_t carry = 0;
	uint32_t action_table = 0, ignored = 0, ignored_2 = 0;

	action_table = code_table_051f60_ADDRESS;
	*p_action_word = (*p_action_word & ~0xFFu) | io_read8(*p_horse_rider + 0x70u);
	run_object_action_dispatch(action_table, p_action_word, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_closest_distance, &ignored, p_source_data_2, p_horse_rider, &ignored_2, p_source_data, p_object_slot, &carry);
}

/* Updates the horse rider each frame, handling dismount, sprite loading, boss group spawning, scroll and
   mount animation. */
void handle_horse_rider_frame(uint32_t horse_rider, uint32_t *p_facing_direction, uint32_t *p_action_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_pointer, uint32_t *p_carry)
{
	uint32_t facing_direction = *p_facing_direction;
	uint32_t action_flags = *p_action_flags;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, sprite_index = 0;
	uint32_t stack = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	if (io_read8(horse_rider + 0x2Cu) == 4u)
	{
		facing_direction = (facing_direction & ~0xFFu) | io_read8(horse_rider + 0xBu);
		facing_direction = (facing_direction & ~0xFFu) | (uint8_t)(facing_direction + 8u);
		facing_direction = (facing_direction & ~0xFFu) | (uint8_t)(facing_direction << 3);
		clamp_horse_anim_frame((uint8_t)facing_direction, horse_rider);
		io_write8(horse_rider + 0x12u, 0u);
		io_write8(horse_rider + 0x32u, 0u);
		carry = apply_scroll_speed_offset(horse_rider);
	}
	else
	{
		facing_direction = (facing_direction & ~0xFFFFu) | io_read16(horse_rider + 0x22u);
		action_flags = (action_flags & ~0xFFFFu) | (uint16_t)facing_direction;
		r67 = action_flags;
		t1 = facing_direction & 0xE804u;
		carry = 0u;
		facing_direction = (facing_direction & ~0xFFFFu) | t1;
		r65 = facing_direction;
		if (t1 == 0u)
		{
			carry = 0u;
			facing_direction = (facing_direction & ~0xFFFFu) | (uint16_t)action_flags;
			r65 = facing_direction;
			if ((action_flags & 0x100u) != 0u)
			{
				if ((action_flags & 0x10u) != 0u)
					horse_rider_reset_dismount_timer(horse_rider, &facing_direction, &action_flags, p_sprite_flags, p_sprite_attributes, &sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_pointer, &carry);
				else
				{
					t2 = action_flags & 0x28u;
					carry = 0u;
					action_flags = (action_flags & ~0xFFFFu) | t2;
					r67 = action_flags;
					if (t2 == 0u)
					{
						carry = 0u;
						if (io_read8(horse_rider + 0x2Eu) == 0u)
						{
							carry = 0u;
							if (io_read8(horse_rider + 0x75u) == 0u)
							{
								t3 = io_read16(horse_rider + 0xD6u);
								carry = t3 == 0u;
								io_write16(horse_rider + 0xD6u, t3 - 1u);
								if (t3 == 1u)
								{
									io_write8(horse_rider + 0x75u, 7u);
									if (io_read8(horse_rider + 0x2Du) == 2u)
									{
										io_write8(horse_rider + 0x2Cu, io_read8(horse_rider + 0x2Du));
										io_write8(horse_rider + 0x75u, io_read8(horse_rider + 0x75u) + 1u);
										io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) | 0x1000u);
										horse_rider_load_sprites(horse_rider, &ignored_5, &sprite_count, &ignored_3, &ignored_4, &ignored_6);
										facing_direction = 0x11u;
										boss_spawn_next_wave(horse_rider, &facing_direction, &action_flags, p_sprite_flags, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_pointer, &carry);
									}
									else
									{
										horse_rider_load_sprites(horse_rider, &ignored_5, &sprite_count, &ignored_3, &ignored_4, &ignored_6);
										facing_direction = 0x25u;
										boss_spawn_followup_group(horse_rider, &facing_direction, &action_flags, p_sprite_flags, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_pointer, &carry);
									}
								}
							}
						}
					}
				}
			}
			else if ((action_flags & 8u) != 0u)
			{
				t4 = facing_direction & 0x402u;
				facing_direction = (facing_direction & ~0xFFFFu) | t4;
				r65 = facing_direction;
				if (t4 != 0u)
				{
					io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x81u);
					t5 = action_flags & 0x200u;
					carry = 0u;
					action_flags = (action_flags & ~0xFFFFu) | t5;
					r67 = action_flags;
					if (t5 == 0u)
					{
						io_write8(horse_rider + 0xCCu, 0x40u);
						spawn_boss_group_with_wraparound(horse_rider, p_sprite_attributes, p_active_flag, p_pointer);
						spawn_boss_group_with_sprite_data(horse_rider, &facing_direction, &action_flags, p_sprite_flags, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_pointer, &carry);
					}
				}
				else
				{
					if ((action_flags & 0x200u) == 0u)
					{
						io_write8(horse_rider + 0xCCu, 0x40u);
						spawn_boss_group_from_direction(horse_rider, p_sprite_attributes, p_active_flag, p_pointer);
						spawn_boss_group_with_sprite_data(horse_rider, &facing_direction, &action_flags, p_sprite_flags, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_pointer, &carry);
					}
					io_write16(horse_rider + 0x7Au, 0u);
					io_write16(horse_rider + 0x78u, 0u);
					carry = 0u;
					io_write16(horse_rider + 0x7Eu, 0u);
					io_write16(horse_rider + 0x7Cu, 0u);
				}
			}
			else if ((action_flags & 0x10u) != 0u)
			{
				if ((action_flags & 0x200u) == 0u)
				{
					io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) | 0x100u);
					carry = reset_object_combat_state(horse_rider);
					spawn_boss_group_from_timer(horse_rider, &facing_direction, &action_flags, p_sprite_flags, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_pointer);
					carry = advance_sprite_scroll(horse_rider);
					io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x81u);
					io_write16(horse_rider + 0x7Au, 0u);
					io_write16(horse_rider + 0x78u, 0u);
					carry = horse_rider_set_mount_anim(horse_rider);
				}
			}
			else
			{
				t6 = facing_direction & 0x402u;
				facing_direction = (facing_direction & ~0xFFFFu) | t6;
				r65 = facing_direction;
				if (t6 != 0u)
				{
					io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x81u);
					t7 = action_flags & 0x200u;
					carry = 0u;
					action_flags = (action_flags & ~0xFFFFu) | t7;
					r67 = action_flags;
					if (t7 == 0u)
					{
						if (io_read16(horse_rider + 0x78u) != 0u)
						{
							if ((int16_t)io_read16(horse_rider + 0x78u) >= 0)
							{
								facing_direction = (facing_direction & ~0xFFu) | io_read8(horse_rider + 0xCCu);
								if ((uint8_t)facing_direction >= 0x81u)
								{
									io_write8(horse_rider + 0x12u, 0u);
									io_write8(horse_rider + 0xCCu, 0u - io_read8(horse_rider + 0xCCu));
									facing_direction = (facing_direction & ~0xFFu) | io_read8(horse_rider + 0xCCu);
									action_flags |= (uint8_t)facing_direction;
									r67 |= action_flags & 0xFFu;
									io_write8(horse_rider + 0x26u, facing_direction);
									facing_direction = (facing_direction & ~0xFFu) | ((uint8_t)facing_direction >> 5);
									io_write8(horse_rider + 0x25u, facing_direction);
									io_write8(horse_rider + 0xBu, 0u);
									if ((uint8_t)action_flags >= 0x81u)
										io_write8(horse_rider + 0xBu, 0x10u);
								}
							}
							else
							{
								facing_direction = (facing_direction & ~0xFFu) | io_read8(horse_rider + 0xCCu);
								facing_direction = (facing_direction & ~0xFFu) | (uint8_t)(facing_direction - 1u);
								if ((uint8_t)facing_direction < 0x7Fu)
								{
									io_write8(horse_rider + 0x12u, 0u);
									io_write8(horse_rider + 0xCCu, 0u - io_read8(horse_rider + 0xCCu));
									facing_direction = (facing_direction & ~0xFFu) | io_read8(horse_rider + 0xCCu);
									action_flags |= (uint8_t)facing_direction;
									r67 |= action_flags & 0xFFu;
									io_write8(horse_rider + 0x26u, facing_direction);
									facing_direction = (facing_direction & ~0xFFu) | ((uint8_t)facing_direction >> 5);
									io_write8(horse_rider + 0x25u, facing_direction);
									io_write8(horse_rider + 0xBu, 0u);
									if ((uint8_t)action_flags >= 0x81u)
										io_write8(horse_rider + 0xBu, 0x10u);
								}
							}
						}
						facing_direction = (facing_direction & ~0xFFu) | io_read8(horse_rider + 0x25u);
						stack = facing_direction;
						carry = horse_rider_set_mount_anim(horse_rider);
						facing_direction = stack;
						r65 = facing_direction;
						carry = (uint8_t)facing_direction < 2u;
						if ((uint8_t)facing_direction != 2u)
						{
							carry = (uint8_t)facing_direction < 6u;
							if ((uint8_t)facing_direction != 6u)
								boss_group_spawner(horse_rider, &facing_direction, &action_flags, p_sprite_flags, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_pointer, &carry);
						}
					}
				}
				else if ((action_flags & 0x20u) != 0u)
				{
					io_write16(horse_rider + 0x7Eu, 0u);
					io_write16(horse_rider + 0x7Cu, 0u);
					carry = advance_sprite_scroll(horse_rider);
					io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x81u);
					io_write16(horse_rider + 0x7Au, 0u);
					io_write16(horse_rider + 0x78u, 0u);
					carry = horse_rider_set_mount_anim(horse_rider);
				}
				else
				{
					carry = 0u;
					if (io_read8(horse_rider + 0x2Eu) == 0u)
					{
						if ((action_flags & 0x200u) != 0u)
						{
							io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x80u);
							io_write16(horse_rider + 0x7Eu, 0u);
							io_write16(horse_rider + 0x7Cu, 0u);
							io_write16(horse_rider + 0x7Au, 0u);
							io_write16(horse_rider + 0x78u, 0u);
							if ((action_flags & 1u) != 0u)
								carry = reset_horse_anim_state(horse_rider);
							else
							{
								facing_direction = 1u;
								r65 = 1u;
								if (io_read8(horse_rider + 0x25u) == 0u)
								{
									facing_direction = 0x45u;
									r65 = 0x45u;
								}
								spawn_boss_group_plain(horse_rider, &facing_direction, &action_flags, p_sprite_flags, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_pointer);
								carry = reset_horse_anim_state(horse_rider);
							}
						}
						else
						{
							spawn_boss_group_with_facing(horse_rider, &facing_direction, &action_flags, p_sprite_flags, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_pointer);
							io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) | 0x100u);
							io_write16(horse_rider + 0x7Eu, 0u);
							io_write16(horse_rider + 0x7Cu, 0u);
							carry = advance_sprite_scroll(horse_rider);
							io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x81u);
							io_write16(horse_rider + 0x7Au, 0u);
							io_write16(horse_rider + 0x78u, 0u);
							carry = horse_rider_set_mount_anim(horse_rider);
						}
					}
					else if ((action_flags & 0x200u) == 0u)
					{
						sprite_index = 0x1Fu;
						boss_spawn_first_group(horse_rider, &sprite_index, &action_flags, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_pointer);
						boss_group_spawn_facing_right(horse_rider, &facing_direction, p_sprite_flags, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_pointer, &carry);
						io_write16(horse_rider + 0x64u, 6u);
						io_write16(horse_rider + 0x66u, 0x15u);
						io_write16(horse_rider + 0x68u, 0u);
						io_write16(horse_rider + 0x6Au, 0u);
						io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) | 0x100u);
						io_write16(horse_rider + 0x7Eu, 0u);
						io_write16(horse_rider + 0x7Cu, 0u);
						carry = advance_sprite_scroll(horse_rider);
						io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x81u);
						io_write16(horse_rider + 0x7Au, 0u);
						io_write16(horse_rider + 0x78u, 0u);
						carry = horse_rider_set_mount_anim(horse_rider);
					}
				}
			}
		}
	}
	*p_facing_direction = facing_direction;
	*p_action_flags = action_flags;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
	*p_carry = carry;
}

/* Derives the mount animation parameters from the rider's direction byte and resets the horse's
   animation state. */
uint32_t horse_rider_set_mount_anim(uint32_t horse_rider)
{
	io_write8(horse_rider + 0xCCu, (io_read8(horse_rider + 0xBu) + 8u) << 3);
	io_write8(horse_rider + 0x25u, (io_read8(horse_rider + 0xBu) >> 2) + 2u);
	return reset_horse_anim_state(horse_rider);
}

/* Resets the object's animation state by clearing its bytes at offsets 0x12, 0x32, and setting offset
   0x26 from a bit of the byte at offset 0x0B. */
uint32_t reset_horse_anim_state(uint32_t object)
{
	uint32_t carry = 0;

	io_write8(object + 0x12u, 0u);
	io_write8(object + 0x32u, 0u);
	carry = 0u;
	io_write8(object + 0x26u, ((io_read8(object + 0xBu) & 0x10u) + 8u) << 3);
	return carry;
}

/* Clamps the animation frame value stored at offset 0xF3 and the difference from offset 0xCC to a range
   of 0 to 4, writing the result to offset 0xF5. */
void clamp_horse_anim_frame(uint8_t frame, uint32_t object)
{
	uint8_t d1 = 0, d2 = 0;

	io_write8(object + 0xF3u, frame);
	d1 = io_read8(object + 0xCCu);
	d2 = (uint8_t)d1;
	d1 -= frame;
	frame -= d2;
	if (frame <= d1)
	{
		if (d1 >= 4u)
			d1 = 4u;
		io_write8(object + 0xF5u, d1);
		r70 = d2;
		return;
	}
	if (frame >= 4u)
		frame = 4u;
	io_write8(object + 0xF5u, 0u - frame);
	r70 = d2;
}

/* Spawns a boss group with fixed sprite data, sets the boss's facing direction and animation state, then
   clears the spawn signal. */
void spawn_boss_group_with_sprite_data(uint32_t boss, uint32_t *p_sprite_data, uint32_t *p_sprite_flags, uint32_t *p_count_out, uint32_t *p_sprite_attributes, uint32_t *p_count_3_2, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	*p_sprite_data = 0x1120101u;
	r65 = 0x1120101u;
	boss_group_spawn_with_direction(boss, p_sprite_data, p_sprite_flags, p_count_out, p_sprite_attributes, p_count_3_2, p_active_flag, p_source_data, p_object_slot, p_source_data_2, &carry);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x100u);
	io_write8(boss + 0x26u, 0x40u);
	io_write8(boss + 0x25u, 2u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x81u);
	io_write8(boss + 0x12u, 0u);
	carry = 0u;
	io_write8(boss + 0x32u, 0u);
	*p_carry = carry;
}

/* Updates the horse rider's state each frame, handling dismount, facing direction, spawn group
   selection, and animation transitions. */
void horse_rider_update_state(uint32_t horse_rider, uint32_t *p_direction_flags, uint32_t *p_state_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_source_data, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry_flag, uint32_t *p_carry)
{
	uint32_t direction_flags = *p_direction_flags;
	uint32_t state_flags = *p_state_flags;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = *p_carry;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint8_t t2 = 0, t3 = 0;
	uint16_t t1 = 0, t4 = 0, t5 = 0, t6 = 0;

	if (io_read8(horse_rider + 0x2Cu) == 4u)
	{
		direction_flags &= ~0xFFu;
		clamp_horse_anim_frame((uint8_t)direction_flags, horse_rider);
		io_write8(horse_rider + 0x12u, 1u);
		io_write8(horse_rider + 0x32u, 0u);
		carry = apply_scroll_speed_offset(horse_rider);
	}
	else
	{
		direction_flags = (direction_flags & ~0xFFFFu) | io_read16(horse_rider + 0x22u);
		state_flags = (state_flags & ~0xFFFFu) | (uint16_t)direction_flags;
		r67 = state_flags;
		t1 = direction_flags & 0xE804u;
		carry = 0u;
		direction_flags = (direction_flags & ~0xFFFFu) | t1;
		r65 = direction_flags;
		if (t1 == 0u)
		{
			if ((state_flags & 0x10u) != 0u)
			{
				if ((state_flags & 0x200u) == 0u)
				{
					t2 = io_read8(horse_rider + 0x12u);
					carry = t2 == 0u;
					if (t2 != 1u)
					{
						horse_rider_tick_if_dismounted(horse_rider, &direction_flags, &ignored_6, &ignored, p_sprite_flags, &sprite_count, p_source_data, &ignored_2, &ignored_3, &ignored_4, p_carry_flag, &carry);
						io_write8(horse_rider + 0x2Cu, io_read8(horse_rider + 0x2Du));
						direction_flags = (direction_flags & ~0xFFFFu) | 0x13Fu;
						r65 = direction_flags;
						spawn_boss_group_plain(horse_rider, &direction_flags, &ignored_6, &ignored, p_sprite_flags, p_source_data, &ignored_2, &ignored_3, &ignored_4, p_carry_flag);
						direction_flags = (direction_flags & ~0xFFFFu) | 0x140u;
						r65 = direction_flags;
						boss_group_spawn_facing_left(horse_rider, &direction_flags, &state_flags, p_sprite_attributes, p_sprite_flags, p_source_data, p_active_flag, p_object_slot, p_source_data_2, p_carry_flag);
						io_write8(horse_rider + 0x25u, 0u);
						carry = horse_rider_reset_after_mount(horse_rider);
						io_write16(horse_rider + 0x7Au, 0u);
						io_write16(horse_rider + 0x78u, 0u);
						carry = 0u;
						io_write16(horse_rider + 0x7Eu, 0u);
						io_write16(horse_rider + 0x7Cu, 0u);
					}
				}
			}
			else if ((state_flags & 0x20u) != 0u || (io_read8(horse_rider + 0xC0u) & 0x80u) != 0u)
				boss_turn_and_charge(horse_rider, &direction_flags, &state_flags, p_sprite_attributes, p_sprite_flags, p_source_data, p_active_flag, p_object_slot, p_source_data_2, p_carry_flag, &carry);
			else
			{
				t3 = io_read8(horse_rider + 0x12u);
				carry = t3 == 0u;
				if (t3 != 1u)
				{
					if ((state_flags & 8u) != 0u)
					{
						direction_flags = (direction_flags & ~0xFFFFu) | (uint16_t)state_flags;
						t4 = direction_flags & 0x402u;
						direction_flags = (direction_flags & ~0xFFFFu) | t4;
						r65 = direction_flags;
						if (t4 != 0u)
						{
							io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x180u);
							t5 = state_flags & 0x200u;
							carry = 0u;
							state_flags = (state_flags & ~0xFFFFu) | t5;
							r67 = state_flags;
							if (t5 == 0u)
							{
								io_write8(horse_rider + 0xCCu, 0u);
								spawn_boss_group_with_wraparound(horse_rider, p_sprite_flags, p_source_data, p_carry_flag);
								spawn_boss_group_alt_sprite(horse_rider, &direction_flags, &state_flags, p_sprite_attributes, p_sprite_flags, p_source_data, p_active_flag, p_object_slot, p_source_data_2, p_carry_flag, &carry);
							}
						}
						else if ((state_flags & 0x200u) != 0u)
						{
							io_write16(horse_rider + 0x7Au, 0u);
							io_write16(horse_rider + 0x78u, 0u);
							carry = 0u;
							io_write16(horse_rider + 0x7Eu, 0u);
							io_write16(horse_rider + 0x7Cu, 0u);
						}
						else
						{
							io_write8(horse_rider + 0xCCu, 0u);
							spawn_boss_group_from_direction(horse_rider, p_sprite_flags, p_source_data, p_carry_flag);
							spawn_boss_group_alt_sprite(horse_rider, &direction_flags, &state_flags, p_sprite_attributes, p_sprite_flags, p_source_data, p_active_flag, p_object_slot, p_source_data_2, p_carry_flag, &carry);
							io_write16(horse_rider + 0x7Au, 0u);
							io_write16(horse_rider + 0x78u, 0u);
							carry = 0u;
							io_write16(horse_rider + 0x7Eu, 0u);
							io_write16(horse_rider + 0x7Cu, 0u);
						}
					}
					else if (io_read8(horse_rider + 0x2Eu) != 0u)
					{
						if ((state_flags & 0x200u) != 0u)
						{
							io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x180u);
							io_write8(horse_rider + 0x32u, 0u);
							io_write8(horse_rider + 0x26u, 0u);
							io_write8(horse_rider + 0xCCu, 0u);
							carry = 0u;
							io_write8(horse_rider + 0x25u, 0u);
						}
						else
						{
							if ((state_flags & 0x402u) == 0u)
							{
								count = 1u;
								r65 = 1u;
								spawn_boss_group_plain(horse_rider, &count, &state_flags, &ignored, p_sprite_flags, p_source_data, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
								clear_horse_anim_fields(horse_rider);
							}
							else
							{
								count = 0x14u;
								r65 = 0x14u;
								spawn_boss_group_plain(horse_rider, &count, &state_flags, &ignored, p_sprite_flags, p_source_data, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
								set_object_scroll_position(horse_rider);
							}
							direction_flags = 0x2Eu;
							boss_spawn_followup_group(horse_rider, &direction_flags, &state_flags, p_sprite_attributes, p_sprite_flags, p_source_data, p_active_flag, p_object_slot, p_source_data_2, p_carry_flag, &carry);
							io_write8(horse_rider + 0x25u, 0u);
							carry = horse_rider_reset_after_mount(horse_rider);
						}
					}
					else if ((state_flags & 0x200u) != 0u)
					{
						t6 = state_flags & 0x402u;
						state_flags = (state_flags & ~0xFFFFu) | t6;
						r67 = state_flags;
						if (t6 == 0u)
						{
							clear_horse_anim_fields(horse_rider);
							io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x180u);
							io_write8(horse_rider + 0x32u, 0u);
							io_write8(horse_rider + 0x26u, 0u);
							io_write8(horse_rider + 0xCCu, 0u);
							carry = 0u;
							io_write8(horse_rider + 0x25u, 0u);
						}
						else
						{
							io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x180u);
							io_write8(horse_rider + 0x32u, 0u);
							io_write8(horse_rider + 0x26u, 0u);
							io_write8(horse_rider + 0xCCu, 0u);
							carry = 0u;
							io_write8(horse_rider + 0x25u, 0u);
						}
					}
					else if (io_read8(horse_rider + 0x2Cu) != 0u)
					{
						if ((state_flags & 0x402u) != 0u)
						{
							count = 0x46u;
							r65 = 0x46u;
							spawn_boss_group_plain(horse_rider, &count, &ignored_6, &ignored, p_sprite_flags, p_source_data, &ignored_2, &ignored_3, &ignored_4, p_carry_flag);
							set_object_scroll_position(horse_rider);
						}
						else
						{
							count = 0x45u;
							r65 = 0x45u;
							spawn_boss_group_plain(horse_rider, &count, &ignored_6, &ignored, p_sprite_flags, p_source_data, &ignored_2, &ignored_3, &ignored_4, p_carry_flag);
							clear_horse_anim_fields(horse_rider);
						}
						io_write8(horse_rider + 0x25u, 0u);
						direction_flags = 0x660042u;
						r65 = 0x660042u;
						boss_group_spawn_with_direction(horse_rider, &direction_flags, &state_flags, p_sprite_attributes, p_sprite_flags, p_source_data, p_active_flag, p_object_slot, p_source_data_2, p_carry_flag, &carry);
						horse_rider_tick_if_dismounted(horse_rider, &direction_flags, &state_flags, p_sprite_attributes, p_sprite_flags, &sprite_count, p_source_data, p_active_flag, p_object_slot, p_source_data_2, p_carry_flag, &carry);
						carry = horse_rider_reset_after_mount(horse_rider);
					}
					else
					{
						if ((state_flags & 0x402u) == 0u)
						{
							count = 1u;
							r65 = 1u;
							spawn_boss_group_plain(horse_rider, &count, &state_flags, &ignored, p_sprite_flags, p_source_data, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
							load_boss_sprites_set_state(horse_rider, &direction_flags, &state_flags, p_sprite_attributes, p_sprite_flags, &sprite_count, p_source_data, p_active_flag, p_object_slot, p_source_data_2, p_carry_flag);
							clear_horse_anim_fields(horse_rider);
						}
						else
						{
							count = 0x14u;
							r65 = 0x14u;
							spawn_boss_group_plain(horse_rider, &count, &state_flags, &ignored, p_sprite_flags, p_source_data, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
							load_boss_sprites_set_state(horse_rider, &direction_flags, &state_flags, p_sprite_attributes, p_sprite_flags, &sprite_count, p_source_data, p_active_flag, p_object_slot, p_source_data_2, p_carry_flag);
							set_object_scroll_position(horse_rider);
						}
						carry = advance_sprite_scroll(horse_rider);
						io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x181u);
						io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x180u);
						io_write8(horse_rider + 0x32u, 0u);
						io_write8(horse_rider + 0x26u, 0u);
						io_write8(horse_rider + 0xCCu, 0u);
						carry = 0u;
						io_write8(horse_rider + 0x25u, 0u);
					}
				}
			}
		}
	}
	*p_direction_flags = direction_flags;
	*p_state_flags = state_flags;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
	*p_carry = carry;
}

/* Advances the sprite scroll, then clears the rider's animation state, scroll source, and direction
   flags to prepare for the dismounted state. */
uint32_t horse_rider_reset_after_mount(uint32_t horse_rider)
{
	uint32_t carry = 0;

	carry = advance_sprite_scroll(horse_rider);
	io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x181u);
	io_write8(horse_rider + 0x12u, 1u);
	io_write8(horse_rider + 0xCCu, 0u);
	io_write8(horse_rider + 0x32u, 0u);
	carry = 0u;
	io_write8(horse_rider + 0x26u, 0u);
	return carry;
}

/* Spawns a boss group with alternate fixed sprite data, sets the boss's facing direction and animation
   state, then clears the spawn signal. */
void spawn_boss_group_alt_sprite(uint32_t boss, uint32_t *p_sprite_data, uint32_t *p_sprite_flags, uint32_t *p_count_out, uint32_t *p_sprite_attributes, uint32_t *p_count_3_2, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	*p_sprite_data = 0x10A00FBu;
	r65 = 0x10A00FBu;
	boss_group_spawn_with_direction(boss, p_sprite_data, p_sprite_flags, p_count_out, p_sprite_attributes, p_count_3_2, p_active_flag, p_source_data, p_object_slot, p_source_data_2, &carry);
	io_write8(boss + 0x26u, 0u);
	io_write8(boss + 0x25u, 0u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x181u);
	io_write8(boss + 0x12u, 1u);
	carry = 0u;
	io_write8(boss + 0x32u, 0u);
	*p_carry = carry;
}

/* Advances the boss's riding animation, then either turns him to face right and spawn a charge group or
   turns him to face left and resets his riding state. */
void boss_turn_and_charge(uint32_t boss, uint32_t *p_frame_index, uint32_t *p_animation_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint16_t d0 = 0;

	if (io_read8(boss + 0x25u) != 0u)
		boss_handle_riding_frame(boss, p_frame_index, p_animation_index, p_sprite_flags, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_source_data_2, p_object_slot);
	carry = check_horse_facing_right(boss);
	if (carry)
	{
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0xA0u);
		d0 = 0x200u;
		if ((io_read8(boss + 0xBu) & 0x10u) != 0u)
			d0 = (uint16_t)(0u - d0);
		io_write16(boss + 0x78u, d0);
		io_write16(boss + 0x7Au, 0u);
		io_write8(boss + 0x32u, 0u);
		io_write32(boss + 0xE0u, io_read32(boss + 0x54u));
		io_write16(boss + 0xB6u, io_read16(boss + 0x36u));
		io_write8(boss + 0x26u, 0x40u);
		io_write8(boss + 0xCCu, 0x40u);
		io_write8(boss + 0x25u, 2u);
		boss_spawn_group_with_sound(boss, p_frame_index, p_animation_index, p_sprite_flags, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_source_data_2, p_object_slot, &carry);
	}
	else
	{
		io_write16(boss + 0x7Cu, 0x180u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0xEFFFu);
		io_write8(boss + 0x25u, 0u);
		io_write8(boss + 0x12u, 1u);
		io_write8(boss + 0xCCu, 0u);
		io_write8(boss + 0x32u, 0u);
		carry = 0u;
		io_write8(boss + 0x26u, 0u);
	}
	*p_carry = carry;
}

/* Reads the boss's frame counter and either initializes the second wave or sets the horse animation
   sequence based on the frame index. */
void boss_handle_riding_frame(uint32_t boss, uint32_t *p_frame_index, uint32_t *p_animation_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t frame_index = *p_frame_index;
	uint32_t animation_index = *p_animation_index;
	uint32_t table = 0;

	frame_index = (frame_index & ~0xFFFFu) | io_read16(boss + 0xECu);
	frame_index = (frame_index & ~0xFFFFu) | (uint16_t)(frame_index - 0x3Bu);
	if ((uint8_t)frame_index >= 4u)
		init_boss_second_wave(boss, &frame_index, &animation_index, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	else
	{
		animation_index = (animation_index & ~0xFFFFu) | io_read16(boss + 0x54u);
		animation_index = animation_index & ~0xF8u;
		animation_index = (animation_index & ~0xFFu) | (uint8_t)(animation_index - 8u);
		animation_index = (animation_index & ~0xFFu) | (uint8_t)(0u - animation_index);
		io_write8(boss + 0xAu, animation_index);
		table = steve_scripts_29_ADDRESS;
		r67 = (r67 & ~0xFFu) | (animation_index & 0xFFu);
		set_horse_anim_sequence((uint16_t)frame_index, boss, table);
	}
	*p_frame_index = frame_index;
	*p_animation_index = animation_index;
}

/* Initializes the boss's second wave by calling boss_init_stage_two with the boss and its spawn
   parameters. */
void init_boss_second_wave(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t carry = 0;

	boss_init_stage_two(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
}

/* Reads the boss's frame counter in reverse and either initializes the second wave or sets the horse
   animation sequence based on the frame index. */
void boss_handle_riding_frame_reverse(uint32_t boss, uint32_t *p_frame_index, uint32_t *p_animation_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t frame_index = *p_frame_index;
	uint32_t animation_index = *p_animation_index;
	uint32_t table = 0;

	frame_index = (frame_index & ~0xFFFFu) | io_read16(boss + 0xECu);
	frame_index = (frame_index & ~0xFFFFu) | (uint16_t)(frame_index - 0x3Eu);
	frame_index = (frame_index & ~0xFFFFu) | (uint16_t)(0u - frame_index);
	if ((uint16_t)frame_index >= 4u)
		init_boss_second_wave(boss, &frame_index, &animation_index, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	else
	{
		animation_index = (animation_index & ~0xFFFFu) | io_read16(boss + 0x54u);
		animation_index = animation_index & ~0xF8u;
		animation_index = (animation_index & ~0xFFu) | (uint8_t)(animation_index + 1u);
		io_write8(boss + 0xAu, animation_index);
		table = steve_scripts_30_ADDRESS;
		r67 = (r67 & ~0xFFu) | (animation_index & 0xFFu);
		set_horse_anim_sequence((uint16_t)frame_index, boss, table);
	}
	*p_frame_index = frame_index;
	*p_animation_index = animation_index;
}

/* Sets the object's animation pointer at offset 0x48 from a table indexed by direction, and initialises
   the animation fields at offsets 0x64 through 0x6A. */
void set_horse_anim_sequence(uint16_t direction, uint32_t object, uint32_t table)
{
	direction = (uint16_t)(((direction + 1u) & 3u) << 2);
	io_write32(object + 0x48u, table + direction);
	io_write16(object + 0x64u, 6u);
	io_write16(object + 0x66u, 0x15u);
	io_write16(object + 0x68u, 0u);
	io_write16(object + 0x6Au, 0u);
	r65 = direction;
}

/* Returns whether the object is facing right by testing bit 7 of the byte at offset 0xC0. */
uint32_t check_horse_facing_right(uint32_t object)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;

	carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	if ((io_read8(object + 0xC0u) & 0x80u) == 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	return carry;
}

/* Clears the object's animation position and speed fields at offsets 0x78 through 0x7E, and resets the
   animation sequence fields at offsets 0x64 through 0x6A. */
void clear_horse_anim_fields(uint32_t object)
{
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
	io_write16(object + 0x64u, 6u);
	io_write16(object + 0x66u, 0x15u);
	io_write16(object + 0x68u, 0u);
	io_write16(object + 0x6Au, 0u);
}

/* Sets the object's scroll position to the given x, y coordinates by writing four 16-bit values at
   offsets 0x64 through 0x6A. */
void set_object_scroll_position(uint32_t object)
{
	io_write16(object + 0x64u, 6u);
	io_write16(object + 0x66u, 0x15u);
	io_write16(object + 0x68u, 0u);
	io_write16(object + 0x6Au, 0u);
}

/* Handles the boss horse rider's action state, spawning groups facing left or right, ticking the
   dismount timer, resetting facing and velocities, and transitioning to the next phase. */
void boss_horse_rider_action(uint32_t boss, uint32_t *p_direction, uint32_t *p_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_flags, uint32_t *p_timer, uint32_t *p_sprite_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t direction = *p_direction;
	uint32_t flags = *p_flags;
	uint32_t timer = *p_timer;
	uint32_t carry = *p_carry;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, sprite_index = 0;
	uint8_t t2 = 0, t3 = 0;
	uint16_t t1 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	if (io_read8(boss + 0x2Cu) == 4u)
	{
		direction = (direction & ~0xFFu) | 0x80u;
		clamp_horse_anim_frame((uint8_t)direction, boss);
		io_write8(boss + 0x12u, 5u);
		io_write8(boss + 0x32u, 0u);
		carry = apply_scroll_speed_offset(boss);
	}
	else
	{
		direction = (direction & ~0xFFFFu) | io_read16(boss + 0x22u);
		flags = (flags & ~0xFFFFu) | (uint16_t)direction;
		r67 = flags;
		t1 = direction & 0xE804u;
		carry = 0u;
		direction = (direction & ~0xFFFFu) | t1;
		r65 = direction;
		if (t1 == 0u)
		{
			if ((flags & 0x10u) != 0u)
			{
				if ((flags & 0x200u) == 0u)
				{
					t2 = io_read8(boss + 0x12u);
					carry = t2 < 5u;
					if (t2 != 5u)
					{
						horse_rider_tick_if_dismounted(boss, &direction, &ignored_6, &ignored, p_sprite_flags, &timer, p_sprite_count, &ignored_2, &ignored_3, &ignored_4, p_object_slot, &carry);
						io_write8(boss + 0x2Cu, io_read8(boss + 0x2Du));
						direction = (direction & ~0xFFFFu) | 0x14Fu;
						r65 = direction;
						spawn_boss_group_plain(boss, &direction, &ignored_6, &ignored, p_sprite_flags, p_sprite_count, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
						direction = (direction & ~0xFFFFu) | 0x150u;
						r65 = direction;
						boss_group_spawn_facing_left(boss, &direction, &flags, p_sprite_attributes, p_sprite_flags, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
						carry = reset_boss_rider_sprite(boss);
						io_write16(boss + 0x7Au, 0u);
						io_write16(boss + 0x78u, 0u);
						carry = 0u;
						io_write16(boss + 0x7Eu, 0u);
						io_write16(boss + 0x7Cu, 0u);
					}
				}
			}
			else if ((flags & 0x20u) != 0u)
				update_horse_rider_facing(boss, &direction, &flags, p_sprite_attributes, p_sprite_flags, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
			else
			{
				t3 = io_read8(boss + 0x12u);
				carry = t3 < 5u;
				if (t3 != 5u)
				{
					if ((flags & 8u) != 0u)
					{
						direction = (direction & ~0xFFFFu) | (uint16_t)flags;
						t4 = direction & 0x402u;
						direction = (direction & ~0xFFFFu) | t4;
						r65 = direction;
						if (t4 != 0u)
						{
							io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x180u);
							t5 = flags & 0x200u;
							carry = 0u;
							flags = (flags & ~0xFFFFu) | t5;
							r67 = flags;
							if (t5 == 0u)
							{
								io_write8(boss + 0xCCu, 0x80u);
								spawn_boss_group_with_wraparound(boss, p_sprite_flags, p_sprite_count, p_object_slot);
								direction = 0x11A0107u;
								r65 = 0x11A0107u;
								boss_group_spawn_with_direction(boss, &direction, &flags, p_sprite_attributes, p_sprite_flags, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
								io_write8(boss + 0x26u, 0x80u);
								io_write8(boss + 0x25u, 4u);
								carry = reset_object_facing(boss);
							}
						}
						else if ((flags & 0x200u) != 0u)
						{
							io_write16(boss + 0x7Au, 0u);
							io_write16(boss + 0x78u, 0u);
							carry = 0u;
							io_write16(boss + 0x7Eu, 0u);
							io_write16(boss + 0x7Cu, 0u);
						}
						else
						{
							spawn_boss_group_wrap_direction(boss, &direction, p_sprite_flags, p_sprite_count, p_object_slot);
							direction = (direction & ~0xFFFFu) | 0xECu;
							r65 = direction;
							boss_group_spawn_facing_left(boss, &direction, &flags, p_sprite_attributes, p_sprite_flags, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
							io_write8(boss + 0x26u, 0x80u);
							io_write8(boss + 0x25u, 4u);
							io_write8(boss + 0xCCu, 0x80u);
							io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x180u);
							io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 1u);
							carry = reset_object_facing(boss);
							io_write16(boss + 0x7Au, 0u);
							io_write16(boss + 0x78u, 0u);
							carry = 0u;
							io_write16(boss + 0x7Eu, 0u);
							io_write16(boss + 0x7Cu, 0u);
						}
					}
					else if (io_read8(boss + 0x2Eu) != 0u)
					{
						if ((flags & 0x200u) != 0u)
							carry = reset_boss_rider_sprite(boss);
						else
						{
							if ((flags & 0x402u) != 0u)
							{
								count = 0x14u;
								r65 = 0x14u;
								spawn_boss_group_plain(boss, &count, &flags, &ignored, p_sprite_flags, p_sprite_count, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
								io_write8(boss + 0x26u, 0x80u);
								io_write8(boss + 0xCCu, 0x80u);
								io_write8(boss + 0x25u, 4u);
								io_write16(boss + 0x64u, 6u);
								io_write16(boss + 0x66u, 0x15u);
								io_write16(boss + 0x68u, 0u);
								io_write16(boss + 0x6Au, 0u);
								direction = 0x2Eu;
								boss_spawn_followup_group(boss, &direction, &flags, p_sprite_attributes, p_sprite_flags, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
							}
							else
							{
								clear_object_velocities(boss);
								sprite_index = 0x30u;
								boss_spawn_first_group(boss, &sprite_index, &flags, &ignored, p_sprite_flags, p_sprite_count, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
								boss_group_spawn_facing_right(boss, &direction, p_sprite_attributes, p_sprite_flags, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
								io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 1u);
								io_write16(boss + 0x54u, io_read16(boss + 0x54u) - 8u);
								io_write16(boss + 0xAEu, io_read16(boss + 0xAEu) + 8u);
								io_write16(boss + 0x64u, 6u);
								io_write16(boss + 0x66u, 0x10u);
								io_write16(boss + 0x68u, 0u);
								io_write16(boss + 0x6Au, 0u);
								direction = (direction & ~0xFFu) | io_read8(boss + 0xBu);
								direction = (direction & ~0xFFu) | (uint8_t)(direction + 8u);
								direction = (direction & ~0xFFu) | (uint8_t)(direction << 3);
								io_write8(boss + 0x26u, direction);
								io_write8(boss + 0xCCu, direction);
								direction = (direction & ~0xFFu) | ((uint8_t)direction >> 5);
								io_write8(boss + 0x25u, direction);
							}
							io_write8(boss + 0x12u, 5u);
							io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x180u);
							carry = 0u;
							io_write8(boss + 0x32u, 0u);
						}
					}
					else if ((flags & 0x200u) != 0u)
					{
						t6 = flags & 0x402u;
						flags = (flags & ~0xFFFFu) | t6;
						r67 = flags;
						if (t6 != 0u)
						{
							io_write8(boss + 0x26u, 0x80u);
							io_write8(boss + 0x25u, 4u);
							io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x180u);
							carry = 0u;
							io_write8(boss + 0x32u, 0u);
						}
						else
						{
							direction = (direction & ~0xFFu) | io_read8(boss + 0xBu);
							direction = (direction & ~0xFFu) | (uint8_t)(direction + 8u);
							direction = (direction & ~0xFFu) | (uint8_t)(direction << 3);
							io_write8(boss + 0x26u, direction);
							direction = (direction & ~0xFFu) | ((uint8_t)direction >> 5);
							io_write8(boss + 0x25u, direction);
							io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x180u);
							carry = 0u;
							io_write8(boss + 0x32u, 0u);
						}
					}
					else if (io_read8(boss + 0x2Cu) != 0u)
					{
						t7 = flags & 0x402u;
						flags = (flags & ~0xFFFFu) | t7;
						r67 = flags;
						if (t7 != 0u)
						{
							if ((io_read8(boss + 0x22u) & 0x10u) != 0u)
							{
								io_write8(boss + 0x26u, 0x80u);
								io_write8(boss + 0x25u, 4u);
								io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x180u);
								carry = 0u;
								io_write8(boss + 0x32u, 0u);
							}
							else
							{
								count = 0x14u;
								r65 = 0x14u;
								spawn_boss_group_plain(boss, &count, &ignored_6, &ignored, p_sprite_flags, p_sprite_count, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
								direction = 0x76004Fu;
								r65 = 0x76004Fu;
								boss_group_spawn_with_direction(boss, &direction, &flags, p_sprite_attributes, p_sprite_flags, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
								io_write16(boss + 0x64u, 6u);
								io_write16(boss + 0x66u, 0x15u);
								io_write16(boss + 0x68u, 0u);
								io_write16(boss + 0x6Au, 0u);
								carry = reset_boss_rider_sprite(boss);
								horse_rider_tick_if_dismounted(boss, &direction, &flags, p_sprite_attributes, p_sprite_flags, &timer, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
							}
						}
						else
							boss_spawn_phase_transition(boss, &direction, &flags, p_sprite_attributes, p_sprite_flags, &timer, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
					}
					else if ((flags & 0x402u) == 0u)
						boss_spawn_phase_transition(boss, &direction, &flags, p_sprite_attributes, p_sprite_flags, &timer, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
					else
					{
						count = 0x14u;
						r65 = 0x14u;
						spawn_boss_group_plain(boss, &count, &flags, &ignored, p_sprite_flags, p_sprite_count, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
						load_boss_sprites_set_state(boss, &direction, &flags, p_sprite_attributes, p_sprite_flags, &timer, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
						set_object_scroll_position(boss);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x180u);
						carry = 0u;
						io_write8(boss + 0x32u, 0u);
					}
				}
			}
		}
	}
	*p_direction = direction;
	*p_flags = flags;
	*p_timer = (*p_timer & 0xFFFF0000u) | (timer & 0xFFFFu);
	*p_carry = carry;
}

/* Spawns the boss's second-phase members, sets the boss's sprite and animation state, adjusts its
   position, and ticks the horse rider. */
void boss_spawn_phase_transition(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = *p_carry;
	uint32_t d0 = 0;

	io_write8(boss + 0x2Cu, io_read8(boss + 0x2Du));
	spawn_boss_group_with_direction(boss, p_sprite_attributes, p_count, p_object_slot);
	io_write16(boss + 0x64u, 6u);
	io_write16(boss + 0x66u, 0xBu);
	io_write16(boss + 0x68u, 0u);
	io_write16(boss + 0x6Au, 0u);
	if ((io_read8(boss + 0x23u) & 1u) == 0u)
	{
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 1u);
		io_write16(boss + 0x7Au, 0u);
		io_write16(boss + 0x78u, 0u);
		io_write16(boss + 0x7Eu, 0u);
		io_write16(boss + 0x7Cu, 0u);
		io_write16(boss + 0x54u, io_read16(boss + 0x54u) - 0x10u);
		io_write16(boss + 0xAEu, io_read16(boss + 0xAEu) + 0x10u);
	}
	if ((unk_104300 != 5u || (unk_1060AD & 1u) != 0u) && (io_read8(boss + 0x36u) & 8u) == 0u)
	{
		d0 = 0x1850182u;
		r65 = 0x1850182u;
		boss_group_spawn_with_direction(boss, &d0, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
		d0 = (d0 & ~0xFFu) | io_read8(boss + 0xBu);
		d0 = d0 & ~0xEFu;
		d0 = (d0 & ~0xFFu) | (uint8_t)(d0 + 8u);
		d0 = (d0 & ~0xFFu) | (uint8_t)(d0 << 3);
	}
	else
	{
		d0 = 0x7D007Au;
		r65 = 0x7D007Au;
		boss_group_spawn_with_direction(boss, &d0, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
		d0 = (d0 & ~0xFFu) | 0x80u;
	}
	io_write8(boss + 0x26u, d0);
	io_write8(boss + 0xCCu, d0);
	d0 = (d0 & ~0xFFu) | ((uint8_t)d0 >> 5);
	io_write8(boss + 0x25u, d0);
	horse_rider_tick_if_dismounted(boss, &d0, p_animation_link, p_sprite_flags, p_sprite_attributes, &sprite_count, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
	io_write8(boss + 0x12u, 5u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x180u);
	carry = 0u;
	io_write8(boss + 0x32u, 0u);
	*p_sprite_index = d0;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
	*p_carry = carry;
}

/* Resets the object's animation frame, facing direction, and clears certain state flags, returning zero. */
uint32_t reset_boss_rider_sprite(uint32_t object)
{
	uint32_t carry = 0;

	io_write8(object + 0x26u, 0x80u);
	io_write8(object + 0xCCu, 0x80u);
	io_write8(object + 0x25u, 4u);
	io_write8(object + 0x12u, 5u);
	io_write16(object + 0x22u, io_read16(object + 0x22u) & ~0x180u);
	carry = 0u;
	io_write8(object + 0x32u, 0u);
	return carry;
}

/* Resets the object's facing direction and animation state to their initial values, returning zero. */
uint32_t reset_object_facing(uint32_t object)
{
	uint32_t carry = 0;

	io_write8(object + 0x12u, 5u);
	carry = 0u;
	io_write8(object + 0x32u, 0u);
	return carry;
}

/* Updates the boss's horse-rider facing direction, sets the mount animation and facing bit when right,
   or resets the facing state and spawns a group when left. */
void update_horse_rider_facing(uint32_t boss, uint32_t *p_frame_index, uint32_t *p_animation_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	if (io_read8(boss + 0x25u) != 4u)
		boss_handle_riding_frame_reverse(boss, p_frame_index, p_animation_index, p_sprite_flags, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_source_data_2, p_object_slot);
	carry = check_horse_facing_right(boss);
	if (carry)
	{
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0xA0u);
		carry = horse_rider_set_mount_anim(boss);
		boss_reset_and_spawn_group(boss, p_frame_index, p_animation_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_source_data_2, p_object_slot, &carry);
	}
	else
	{
		io_write16(boss + 0x7Cu, 0xFE80u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
		io_write8(boss + 0x26u, 0x80u);
		io_write8(boss + 0xCCu, 0x80u);
		io_write8(boss + 0x25u, 4u);
		carry = 0u;
		io_write8(boss + 0x12u, 5u);
	}
	*p_carry = carry;
}

/* Updates the boss rider's combat state each frame, handling spawning of groups, projectiles, dismounts,
   and scrolling based on the boss's action flags and position. */
void boss_rider_combat_update(uint32_t boss, uint32_t *p_state_word, uint32_t *p_action_word, uint32_t *p_direction, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t state_word = *p_state_word;
	uint32_t action_word = *p_action_word;
	uint32_t carry = *p_carry;
	uint8_t expected_direction = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0;

	if (io_read8(boss + 0x2Cu) == 4u)
	{
		state_word = (state_word & ~0xFFu) | 0x40u;
		clamp_horse_anim_frame((uint8_t)state_word, boss);
		io_write8(boss + 0x12u, 3u);
		io_write8(boss + 0x32u, 0u);
		carry = apply_scroll_speed_offset(boss);
	}
	else
	{
		state_word = (state_word & ~0xFFFFu) | io_read16(boss + 0x22u);
		action_word = (action_word & ~0xFFFFu) | (uint16_t)state_word;
		r67 = action_word;
		t1 = state_word & 0xE804u;
		carry = 0u;
		state_word = (state_word & ~0xFFFFu) | t1;
		r65 = state_word;
		if (t1 == 0u)
		{
			if ((action_word & 0x20u) != 0u)
			{
				io_write8(boss + 0x23u, io_read8(boss + 0x23u) & 0x7Fu);
				carry = 0u;
				io_write16(boss + 0x7Cu, 0u);
				if ((io_read8(boss + 0x37u) & 0x40u) != 0u && (io_read8(boss + 0xBu) & 0x10u) != 0u)
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x20u);
					action_word = (action_word & ~0xFFu) | (r67 & 0xFFu);
					boss_load_sprites_or_spawn(boss, &state_word, &action_word, p_direction, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2);
					spawn_boss_group_6e_phase(boss, &state_word, &action_word, p_direction, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2);
					io_write16(boss + 0x64u, 6u);
					io_write16(boss + 0x66u, 0x15u);
					io_write16(boss + 0x68u, 0u);
					io_write16(boss + 0x6Au, 0u);
					io_write8(boss + 0x32u, 4u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					state_word = (state_word & ~0xFFFFu) | 0x180u;
					r65 = state_word;
					boss_projectile_and_vertical_step((uint8_t)state_word, boss, &action_word, p_direction, p_sprite_flags, p_sprite_data, p_source_data_2, &carry);
					io_write8(boss + 0xBu, 0u);
					carry = advance_sprite_scroll(boss);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
					carry = set_object_direction_two(boss);
				}
			}
			else if ((action_word & 8u) != 0u)
			{
				state_word = (state_word & ~0xFFFFu) | (uint16_t)action_word;
				if ((state_word & 0x402u) != 0u)
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					if (io_read8(boss + 0x12u) != 3u)
					{
						t2 = action_word & 0x200u;
						action_word = (action_word & ~0xFFFFu) | t2;
						r67 = action_word;
						if (t2 == 0u)
						{
							io_write8(boss + 0xCCu, 0x40u);
							spawn_boss_group_with_wraparound(boss, p_sprite_flags, p_sprite_attributes, p_source_data_2);
							state_word = 0x1120101u;
							r65 = 0x1120101u;
							boss_group_spawn_with_direction(boss, &state_word, &action_word, p_direction, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2, &carry);
							io_write8(boss + 0x12u, 3u);
						}
					}
					io_write8(boss + 0x26u, 0x40u);
					io_write8(boss + 0x25u, 2u);
					io_write8(boss + 0x32u, 0u);
					carry = horse_rider_update_x_position(boss);
				}
				else
				{
					if (io_read8(boss + 0x12u) != 3u && (action_word & 0x200u) == 0u)
					{
						io_write8(boss + 0xCCu, 0x40u);
						spawn_boss_group_from_direction(boss, p_sprite_flags, p_sprite_attributes, p_source_data_2);
						state_word = 0x1120101u;
						r65 = 0x1120101u;
						boss_group_spawn_with_direction(boss, &state_word, &action_word, p_direction, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2, &carry);
						io_write8(boss + 0x12u, 3u);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
						io_write8(boss + 0x32u, 4u);
					}
					io_write8(boss + 0x26u, 0x40u);
					io_write8(boss + 0x25u, 2u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					state_word = (state_word & ~0xFFFFu) | 0x180u;
					r65 = state_word;
					boss_projectile_and_vertical_step((uint8_t)state_word, boss, &action_word, p_direction, p_sprite_flags, p_sprite_data, p_source_data_2, &carry);
				}
			}
			else
			{
				state_word = (state_word & ~0xFFFFu) | (uint16_t)action_word;
				t3 = state_word & 0x402u;
				carry = 0u;
				state_word = (state_word & ~0xFFFFu) | t3;
				r65 = state_word;
				if (t3 != 0u)
				{
					if (io_read8(boss + 0x12u) == 3u)
					{
						carry = horse_rider_update_x_position(boss);
						io_write8(boss + 0xBu, 0u);
						carry = advance_sprite_scroll(boss);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
						carry = set_object_direction_two(boss);
					}
					else if ((action_word & 0x200u) != 0u)
					{
						carry = horse_rider_update_x_position(boss);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
						io_write8(boss + 0x26u, 0x40u);
						carry = 0u;
						io_write8(boss + 0x25u, 2u);
					}
					else
					{
						state_word = 0x14u;
						r65 = 0x14u;
						spawn_boss_group_plain(boss, &state_word, &action_word, p_direction, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2);
						spawn_boss_group_6e_direction(boss, &state_word, &action_word, p_direction, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2);
						io_write16(boss + 0x64u, 6u);
						io_write16(boss + 0x66u, 0x15u);
						io_write16(boss + 0x68u, 0u);
						io_write16(boss + 0x6Au, 0u);
						carry = horse_rider_update_x_position(boss);
						io_write8(boss + 0xBu, 0u);
						carry = advance_sprite_scroll(boss);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
						carry = set_object_direction_two(boss);
					}
				}
				else if ((action_word & 0x10u) != 0u)
				{
					if ((action_word & 0x200u) == 0u)
					{
						draw_scroll_or_find_sprite(boss, p_direction, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_source_data, p_source_data_2, &carry);
						if (carry)
						{
							if ((io_read8(boss + 0x23u) & 0x80u) != 0u)
								horse_rider_reset_dismount_timer(boss, &state_word, &action_word, p_direction, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2, &carry);
							else
							{
								carry = reset_object_combat_state(boss);
								boss_spawn_rotating_group(boss, &state_word, &action_word, p_direction, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2);
								io_write16(boss + 0x78u, 0x100u);
								io_write16(boss + 0x64u, 6u);
								io_write16(boss + 0x66u, 0x15u);
								io_write16(boss + 0x68u, 0u);
								io_write16(boss + 0x6Au, 0u);
								io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
								io_write8(boss + 0xBu, 0u);
								carry = advance_sprite_scroll(boss);
								io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
								carry = set_object_direction_two(boss);
							}
						}
						else
						{
							io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x10u);
							boss_reset_and_spawn_group(boss, &state_word, &action_word, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2, &carry);
						}
					}
				}
				else if ((action_word & 0x40u) != 0u)
				{
					state_word = 0x40u;
					r65 = 0x40u;
					boss_enter_state_two((uint8_t)state_word, boss, &action_word, p_direction, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2, &carry);
				}
				else if (io_read8(boss + 0x12u) == 3u)
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					state_word = (state_word & ~0xFFFFu) | 0x180u;
					r65 = state_word;
					boss_projectile_and_vertical_step((uint8_t)state_word, boss, &action_word, p_direction, p_sprite_flags, p_sprite_data, p_source_data_2, &carry);
					io_write8(boss + 0xBu, 0u);
					carry = advance_sprite_scroll(boss);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
					carry = set_object_direction_two(boss);
				}
				else if ((action_word & 0x200u) != 0u)
				{
					r70 = 0u;
					expected_direction = 0u;
					*p_direction = check_direction_and_reset_timer(expected_direction, *p_direction, boss);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					io_write8(boss + 0x26u, 0x40u);
					carry = 0u;
					io_write8(boss + 0x25u, 2u);
				}
				else
				{
					action_word = (action_word & ~0xFFu) | (r67 & 0xFFu);
					boss_load_sprites_or_spawn(boss, &state_word, &action_word, p_direction, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2);
					spawn_boss_group_6e_phase(boss, &state_word, &action_word, p_direction, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2);
					io_write16(boss + 0x64u, 6u);
					io_write16(boss + 0x66u, 0x15u);
					io_write16(boss + 0x68u, 0u);
					io_write16(boss + 0x6Au, 0u);
					io_write8(boss + 0x32u, 4u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					state_word = (state_word & ~0xFFFFu) | 0x180u;
					r65 = state_word;
					boss_projectile_and_vertical_step((uint8_t)state_word, boss, &action_word, p_direction, p_sprite_flags, p_sprite_data, p_source_data_2, &carry);
					io_write8(boss + 0xBu, 0u);
					carry = advance_sprite_scroll(boss);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
					carry = set_object_direction_two(boss);
				}
			}
		}
	}
	*p_state_word = state_word;
	*p_action_word = action_word;
	*p_carry = carry;
}

/* Sets the object's facing direction and animation frame to a second variant, returning zero. */
uint32_t set_object_direction_two(uint32_t object)
{
	uint32_t carry = 0;

	io_write8(object + 0xCCu, 0x40u);
	io_write8(object + 0x12u, 3u);
	io_write8(object + 0x26u, 0x40u);
	carry = 0u;
	io_write8(object + 0x25u, 2u);
	return carry;
}

/* Reads the horse rider's x position and passes it through the clamped position setter to update its
   horizontal placement. */
uint32_t horse_rider_update_x_position(uint32_t horse_rider)
{
	uint16_t d0 = 0;

	d0 = io_read16(horse_rider + 0x78u);
	r65 = d0;
	return set_object_x_position(d0, horse_rider);
}

/* Sets the object's x position, clamping it to a maximum, but only if the object's timer at offset 0x35
   has not expired. */
uint32_t set_object_x_position(uint16_t x_position, uint32_t object)
{
	uint32_t carry = 0;
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x35u);
	carry = t1 < 0x1Fu;
	if (t1 == 0x1Fu)
		return carry;
	x_position = (uint16_t)(((x_position & ~0xFF00u) | (r65 & 0xFF00u)) + 0x60u);
	r65 = x_position;
	if ((int16_t)x_position > 0x200)
	{
		x_position = 0x200u;
		r65 = 0x200u;
	}
	carry = 0u;
	io_write16(object + 0x78u, x_position);
	return carry;
}

/* Transitions the boss to state 2, spawning its follow-up group and resetting its scroll and position if
   not already in that state. */
void boss_enter_state_two(uint8_t action_id, uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_followup_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, sprite_index = 0;
	uint32_t stack = 0, saved_r65 = 0;

	saved_r65 = r65;
	if ((io_read8(boss + 0x22u) & 2u) != 0u)
	{
		io_write16(boss + 0x7Au, 0u);
		io_write16(boss + 0x78u, 0u);
		carry = 0u;
		io_write16(boss + 0x7Eu, 0u);
		io_write16(boss + 0x7Cu, 0u);
		r65 = saved_r65;
	}
	else
	{
		if (io_read8(boss + 0x12u) != 3u)
		{
			stack = action_id;
			sprite_index = 9u;
			boss_spawn_first_group(boss, &sprite_index, p_sprite_index, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
			sprite_index = 0xAu;
			boss_spawn_followup_group(boss, &sprite_index, p_sprite_index, p_followup_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, &ignored_4, p_source_data_2, &carry);
			io_write16(boss + 0x64u, 6u);
			io_write16(boss + 0x66u, 0x15u);
			io_write16(boss + 0x68u, 0u);
			io_write16(boss + 0x6Au, 0u);
			*p_object_slot = io_read32(boss + 0xDCu);
			io_write16(boss + 0x78u, 0u - mem_read16(*p_object_slot + 0x78u) + 0x80u);
			carry = advance_sprite_scroll(boss);
			action_id = (uint8_t)stack;
		}
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
		io_write8(boss + 0x26u, action_id);
		io_write8(boss + 0xCCu, action_id);
		io_write8(boss + 0x25u, 2u);
		io_write8(boss + 0x12u, 3u);
		carry = 0u;
		io_write8(boss + 0xBu, 0u);
		r65 = saved_r65;
	}
	*p_carry = carry;
}

/* Runs the boss's state machine each frame, spawning groups, flipping direction, handling dismount, and
   firing projectiles based on the boss's current state and action flags. */
void boss_update_state_machine(uint32_t boss, uint32_t *p_direction, uint32_t *p_action_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t direction = *p_direction;
	uint32_t action_flags = *p_action_flags;
	uint32_t carry = *p_carry;
	uint8_t expected_direction = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0;

	if (io_read8(boss + 0x2Cu) == 4u)
	{
		direction = (direction & ~0xFFu) | 0xC0u;
		clamp_horse_anim_frame((uint8_t)direction, boss);
		io_write8(boss + 0x12u, 7u);
		io_write8(boss + 0x32u, 0u);
		carry = apply_scroll_speed_offset(boss);
	}
	else
	{
		direction = (direction & ~0xFFFFu) | io_read16(boss + 0x22u);
		action_flags = (action_flags & ~0xFFFFu) | (uint16_t)direction;
		r67 = action_flags;
		t1 = direction & 0xE804u;
		carry = 0u;
		direction = (direction & ~0xFFFFu) | t1;
		r65 = direction;
		if (t1 == 0u)
		{
			if ((action_flags & 0x20u) != 0u)
			{
				io_write8(boss + 0x23u, io_read8(boss + 0x23u) & 0x7Fu);
				carry = 0u;
				io_write16(boss + 0x7Cu, 0u);
				if ((io_read8(boss + 0x37u) & 0x40u) != 0u && (io_read8(boss + 0xBu) & 0x10u) == 0u)
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x20u);
					action_flags = (action_flags & ~0xFFu) | (r67 & 0xFFu);
					boss_load_sprites_or_spawn(boss, &direction, &action_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2);
					spawn_boss_group_6e_phase(boss, &direction, &action_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2);
					io_write16(boss + 0x64u, 6u);
					io_write16(boss + 0x66u, 0x15u);
					io_write16(boss + 0x68u, 0u);
					io_write16(boss + 0x6Au, 0u);
					io_write8(boss + 0x32u, 4u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					direction = (direction & ~0xFFFFu) | 0xFE80u;
					r65 = direction;
					boss_projectile_and_vertical_step((uint8_t)direction, boss, &action_flags, p_sprite_index, p_sprite_flags, p_sprite_data, p_source_data_2, &carry);
					io_write8(boss + 0xBu, 0x10u);
					carry = advance_sprite_scroll(boss);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
					carry = set_object_direction_three(boss);
				}
			}
			else if ((action_flags & 8u) != 0u)
			{
				direction = (direction & ~0xFFFFu) | (uint16_t)action_flags;
				if ((direction & 0x402u) != 0u)
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					if (io_read8(boss + 0x12u) != 7u)
					{
						t2 = action_flags & 0x200u;
						action_flags = (action_flags & ~0xFFFFu) | t2;
						r67 = action_flags;
						if (t2 == 0u)
						{
							io_write8(boss + 0xCCu, 0xC0u);
							spawn_boss_group_with_wraparound(boss, p_sprite_flags, p_sprite_attributes, p_source_data_2);
							direction = 0xF300E6u;
							r65 = 0xF300E6u;
							boss_group_spawn_with_direction(boss, &direction, &action_flags, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2, &carry);
							io_write8(boss + 0x12u, 7u);
						}
					}
					io_write8(boss + 0x26u, 0xC0u);
					io_write8(boss + 0x25u, 6u);
					io_write8(boss + 0x32u, 0u);
					carry = flip_object_x_velocity(boss);
				}
				else
				{
					if (io_read8(boss + 0x12u) != 7u && (action_flags & 0x200u) == 0u)
					{
						io_write8(boss + 0xCCu, 0xC0u);
						spawn_boss_group_from_direction(boss, p_sprite_flags, p_sprite_attributes, p_source_data_2);
						direction = 0xF300E6u;
						r65 = 0xF300E6u;
						boss_group_spawn_with_direction(boss, &direction, &action_flags, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2, &carry);
						io_write8(boss + 0x12u, 7u);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
						io_write8(boss + 0x32u, 4u);
					}
					io_write8(boss + 0x26u, 0xC0u);
					io_write8(boss + 0x25u, 6u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					direction = (direction & ~0xFFFFu) | 0xFE80u;
					r65 = direction;
					boss_projectile_and_vertical_step((uint8_t)direction, boss, &action_flags, p_sprite_index, p_sprite_flags, p_sprite_data, p_source_data_2, &carry);
				}
			}
			else
			{
				direction = (direction & ~0xFFFFu) | (uint16_t)action_flags;
				t3 = direction & 0x402u;
				carry = 0u;
				direction = (direction & ~0xFFFFu) | t3;
				r65 = direction;
				if (t3 != 0u)
				{
					if (io_read8(boss + 0x12u) == 7u)
					{
						carry = flip_object_x_velocity(boss);
						io_write8(boss + 0xBu, 0x10u);
						carry = advance_sprite_scroll(boss);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
						carry = set_object_direction_three(boss);
					}
					else if ((action_flags & 0x200u) != 0u)
					{
						carry = flip_object_x_velocity(boss);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
						io_write8(boss + 0x26u, 0xC0u);
						carry = 0u;
						io_write8(boss + 0x25u, 6u);
					}
					else
					{
						direction = 0x14u;
						r65 = 0x14u;
						spawn_boss_group_plain(boss, &direction, &action_flags, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2);
						spawn_boss_group_6e_direction(boss, &direction, &action_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2);
						io_write16(boss + 0x64u, 6u);
						io_write16(boss + 0x66u, 0x15u);
						io_write16(boss + 0x68u, 0u);
						io_write16(boss + 0x6Au, 0u);
						carry = flip_object_x_velocity(boss);
						io_write8(boss + 0xBu, 0x10u);
						carry = advance_sprite_scroll(boss);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
						carry = set_object_direction_three(boss);
					}
				}
				else if ((action_flags & 0x10u) != 0u)
				{
					if ((action_flags & 0x200u) == 0u)
					{
						draw_scroll_or_find_sprite(boss, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_source_data, p_source_data_2, &carry);
						if (carry)
						{
							if ((io_read8(boss + 0x23u) & 0x80u) != 0u)
								horse_rider_reset_dismount_timer(boss, &direction, &action_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2, &carry);
							else
							{
								carry = reset_object_combat_state(boss);
								boss_spawn_rotating_group(boss, &direction, &action_flags, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2);
								io_write16(boss + 0x78u, 0xFF00u);
								io_write16(boss + 0x64u, 6u);
								io_write16(boss + 0x66u, 0x15u);
								io_write16(boss + 0x68u, 0u);
								io_write16(boss + 0x6Au, 0u);
								io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
								io_write8(boss + 0xBu, 0x10u);
								carry = advance_sprite_scroll(boss);
								io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
								carry = set_object_direction_three(boss);
							}
						}
						else
						{
							io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x10u);
							boss_reset_and_spawn_group(boss, &direction, &action_flags, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2, &carry);
						}
					}
				}
				else if ((action_flags & 0x40u) != 0u)
				{
					direction = (direction & ~0xFFu) | 0xC0u;
					boss_enter_state_six((uint8_t)direction, boss, &action_flags, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2, &carry);
				}
				else if (io_read8(boss + 0x12u) == 7u)
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					direction = (direction & ~0xFFFFu) | 0xFE80u;
					r65 = direction;
					boss_projectile_and_vertical_step((uint8_t)direction, boss, &action_flags, p_sprite_index, p_sprite_flags, p_sprite_data, p_source_data_2, &carry);
					io_write8(boss + 0xBu, 0x10u);
					carry = advance_sprite_scroll(boss);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
					carry = set_object_direction_three(boss);
				}
				else if ((action_flags & 0x200u) != 0u)
				{
					r70 = 0x10u;
					expected_direction = 0x10u;
					*p_sprite_index = check_direction_and_reset_timer(expected_direction, *p_sprite_index, boss);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					io_write8(boss + 0x26u, 0x40u);
					carry = 0u;
					io_write8(boss + 0x25u, 2u);
				}
				else
				{
					action_flags = (action_flags & ~0xFFu) | (r67 & 0xFFu);
					boss_load_sprites_or_spawn(boss, &direction, &action_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2);
					spawn_boss_group_6e_phase(boss, &direction, &action_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2);
					io_write16(boss + 0x64u, 6u);
					io_write16(boss + 0x66u, 0x15u);
					io_write16(boss + 0x68u, 0u);
					io_write16(boss + 0x6Au, 0u);
					io_write8(boss + 0x32u, 4u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					direction = (direction & ~0xFFFFu) | 0xFE80u;
					r65 = direction;
					boss_projectile_and_vertical_step((uint8_t)direction, boss, &action_flags, p_sprite_index, p_sprite_flags, p_sprite_data, p_source_data_2, &carry);
					io_write8(boss + 0xBu, 0x10u);
					carry = advance_sprite_scroll(boss);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
					carry = set_object_direction_three(boss);
				}
			}
		}
	}
	*p_direction = direction;
	*p_action_flags = action_flags;
	*p_carry = carry;
}

/* Sets the object's facing direction and animation frame to a third variant, returning zero. */
uint32_t set_object_direction_three(uint32_t object)
{
	uint32_t carry = 0;

	io_write8(object + 0xCCu, 0xC0u);
	io_write8(object + 0x12u, 7u);
	io_write8(object + 0x26u, 0xC0u);
	carry = 0u;
	io_write8(object + 0x25u, 6u);
	return carry;
}

/* Negates the object's x velocity at offset 0x78 and repositions it using the new velocity. */
uint32_t flip_object_x_velocity(uint32_t object)
{
	uint32_t carry = 0;
	uint16_t d0 = 0;
	uint16_t t1 = 0;

	d0 = (uint16_t)(0u - io_read16(object + 0x78u));
	r65 = d0;
	carry = set_object_x_position(d0, object);
	t1 = io_read16(object + 0x78u);
	carry = t1 > 0u;
	io_write16(object + 0x78u, 0u - t1);
	return carry;
}

/* Transitions the boss to state 6, spawning its follow-up group and resetting its scroll and position if
   not already in that state. */
void boss_enter_state_six(uint8_t action_id, uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_followup_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, sprite_index = 0;
	uint32_t stack = 0, saved_r65 = 0;

	saved_r65 = r65;
	if ((io_read8(boss + 0x22u) & 2u) != 0u)
	{
		io_write16(boss + 0x7Au, 0u);
		io_write16(boss + 0x78u, 0u);
		carry = 0u;
		io_write16(boss + 0x7Eu, 0u);
		io_write16(boss + 0x7Cu, 0u);
		r65 = saved_r65;
	}
	else
	{
		if (io_read8(boss + 0x12u) != 7u)
		{
			stack = action_id;
			sprite_index = 9u;
			boss_spawn_first_group(boss, &sprite_index, p_sprite_index, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
			sprite_index = 0xAu;
			boss_spawn_followup_group(boss, &sprite_index, p_sprite_index, p_followup_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, &ignored_4, p_source_data_2, &carry);
			io_write16(boss + 0x64u, 6u);
			io_write16(boss + 0x66u, 0x15u);
			io_write16(boss + 0x68u, 0u);
			io_write16(boss + 0x6Au, 0u);
			*p_object_slot = io_read32(boss + 0xDCu);
			io_write16(boss + 0x78u, mem_read16(*p_object_slot + 0x78u) + 0x80u);
			carry = advance_sprite_scroll(boss);
			action_id = (uint8_t)stack;
		}
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
		io_write8(boss + 0x26u, action_id);
		io_write8(boss + 0xCCu, action_id);
		io_write8(boss + 0x25u, 6u);
		io_write8(boss + 0x12u, 7u);
		carry = 0u;
		io_write8(boss + 0xBu, 0x10u);
		r65 = saved_r65;
	}
	*p_carry = carry;
}

/* Reads the boss's timer field, adjusts it, then spawns a boss group facing right using the adjusted
   value as sprite data. */
void spawn_boss_group_from_timer(uint32_t boss, uint32_t *p_sprite_data, uint32_t *p_count_out, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint32_t carry = 0;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	d0 = (uint16_t)(io_read16(boss + 0xECu) - 0x22u);
	if (d0 >= 6u)
		d0 = 0u;
	d0 = (uint16_t)(d0 + 0x22u);
	r65 = d0;
	spawn_boss_group_plain(boss, &d0, p_count_out, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
	*p_sprite_data = d0;
	boss_group_spawn_facing_right(boss, p_sprite_data, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2, &carry);
}

/* Reads the boss's rotation angle, wraps it into a range, spawns two groups at offset angles, then
   spawns a group facing right. */
void boss_spawn_rotating_group(uint32_t boss, uint32_t *p_action_id, uint32_t *p_sprite_index, uint32_t *p_followup_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint32_t action_id = *p_action_id;
	uint32_t carry = 0;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, sprite_index = 0;
	uint32_t stack = 0;

	action_id = (action_id & ~0xFFFFu) | io_read16(boss + 0xECu);
	action_id = (action_id & ~0xFFFFu) | (uint16_t)(action_id - 0x22u);
	if ((uint16_t)action_id >= 6u)
		action_id = 0u;
	stack = action_id;
	sprite_index = 1u;
	boss_spawn_first_group(boss, &sprite_index, p_sprite_index, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
	d0 = (stack & ~0xFFFFu) | (uint16_t)(stack + 0x22u);
	r65 = d0;
	*p_sprite_index = 6u;
	r67 = 6u;
	spawn_boss_group(boss, &d0, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
	*p_action_id = d0;
	boss_group_spawn_facing_right(boss, p_action_id, p_followup_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2, &carry);
}

/* Updates the mounted boss each frame, handling dismount, group spawning, sprite loading, facing, and
   vertical movement based on its action flags. */
void boss_horse_rider_update(uint32_t boss, uint32_t *p_direction_flags, uint32_t *p_action_flags, uint32_t *p_facing_state, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t direction_flags = *p_direction_flags;
	uint32_t action_flags = *p_action_flags;
	uint32_t facing_state = *p_facing_state;
	uint32_t sprite_data = *p_sprite_data;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0, t3 = 0, t4 = 0;

	if (io_read8(boss + 0x2Cu) == 4u)
	{
		direction_flags = (direction_flags & ~0xFFu) | 0xE0u;
		clamp_horse_anim_frame((uint8_t)direction_flags, boss);
		io_write8(boss + 0x12u, 8u);
		io_write8(boss + 0x32u, 0u);
		carry = apply_scroll_speed_offset(boss);
	}
	else
	{
		direction_flags = (direction_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
		action_flags = (action_flags & ~0xFFFFu) | (uint16_t)direction_flags;
		r67 = action_flags;
		t1 = direction_flags & 0xE804u;
		carry = 0u;
		direction_flags = (direction_flags & ~0xFFFFu) | t1;
		r65 = direction_flags;
		if (t1 == 0u)
		{
			if ((action_flags & 0x20u) != 0u)
			{
				if ((io_read8(boss + 0x37u) & 0x40u) == 0u || (io_read8(boss + 0xBu) & 0x10u) != 0u)
					boss_turn_and_charge(boss, &direction_flags, &action_flags, &facing_state, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
				else
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x20u);
					direction_flags = 0u;
					boss_spawn_first_group(boss, &direction_flags, &action_flags, &facing_state, p_sprite_attributes, p_count_3, p_active_flag, &ignored, &ignored_2, p_object_slot);
					if (io_read8(boss + 0x2Cu) != 0u)
					{
						action_flags = (action_flags & ~0xFFu) | (r67 & 0xFFu);
						boss_load_sprites_or_spawn(boss, &direction_flags, &action_flags, &facing_state, p_sprite_attributes, &sprite_data, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
						spawn_boss_group_6a_phase(boss, &direction_flags, &action_flags, &facing_state, p_sprite_attributes, &sprite_data, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
						io_write16(boss + 0x64u, 6u);
						io_write16(boss + 0x66u, 0x15u);
						io_write16(boss + 0x68u, 0u);
						io_write16(boss + 0x6Au, 0u);
						io_write8(boss + 0x32u, 4u);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					}
					else
					{
						load_boss_sprites_set_state(boss, &direction_flags, &action_flags, &facing_state, p_sprite_attributes, &sprite_data, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
						facing_state = turn_object_to_face_right_check(facing_state, boss);
					}
					direction_flags = (direction_flags & ~0xFFFFu) | 0xFE80u;
					r65 = direction_flags;
					boss_projectile_and_vertical_step((uint8_t)direction_flags, boss, &action_flags, &facing_state, p_sprite_attributes, p_active_flag, p_object_slot, &carry);
					carry = turn_object_to_face_right(boss);
				}
			}
			else if ((action_flags & 0x10u) != 0u)
			{
				if ((action_flags & 0x200u) == 0u)
				{
					t2 = io_read8(boss + 0x12u);
					carry = t2 < 8u;
					if (t2 != 8u)
					{
						horse_rider_tick_if_dismounted(boss, &direction_flags, &ignored_3, &ignored_4, p_sprite_attributes, &sprite_data, p_count_3, &ignored_5, &ignored, &ignored_2, p_object_slot, &carry);
						io_write8(boss + 0x2Cu, io_read8(boss + 0x2Du));
						direction_flags = (direction_flags & ~0xFFFFu) | 0x143u;
						r65 = direction_flags;
						spawn_boss_group_plain(boss, &direction_flags, &ignored_3, &ignored_4, p_sprite_attributes, p_count_3, &ignored_5, &ignored, &ignored_2, p_object_slot);
						direction_flags = (direction_flags & ~0xFFFFu) | 0x144u;
						r65 = direction_flags;
						boss_group_spawn_facing_left(boss, &direction_flags, &action_flags, &facing_state, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x80u);
						carry = turn_object_to_face_right(boss);
						io_write16(boss + 0x7Au, 0u);
						io_write16(boss + 0x78u, 0u);
						carry = 0u;
						io_write16(boss + 0x7Eu, 0u);
						io_write16(boss + 0x7Cu, 0u);
					}
				}
			}
			else if ((action_flags & 8u) != 0u)
			{
				direction_flags = (direction_flags & ~0xFFFFu) | (uint16_t)action_flags;
				if ((direction_flags & 0x402u) != 0u)
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					if (io_read8(boss + 0x12u) != 8u)
					{
						t3 = action_flags & 0x200u;
						action_flags = (action_flags & ~0xFFFFu) | t3;
						r67 = action_flags;
						if (t3 == 0u)
						{
							io_write8(boss + 0xCCu, 0xE0u);
							spawn_boss_group_with_wraparound(boss, p_sprite_attributes, p_count_3, p_object_slot);
							direction_flags = 0xF700E9u;
							r65 = 0xF700E9u;
							boss_group_spawn_with_direction(boss, &direction_flags, &action_flags, &facing_state, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
							io_write8(boss + 0x12u, 8u);
						}
					}
					io_write8(boss + 0x26u, 0xE0u);
					io_write8(boss + 0x25u, 7u);
					io_write8(boss + 0x32u, 0u);
					carry = flip_object_x_velocity(boss);
				}
				else
				{
					if (io_read8(boss + 0x12u) != 8u && (action_flags & 0x200u) == 0u)
					{
						io_write8(boss + 0xCCu, 0xE0u);
						spawn_boss_group_from_direction(boss, p_sprite_attributes, p_count_3, p_object_slot);
						direction_flags = 0xF700E9u;
						r65 = 0xF700E9u;
						boss_group_spawn_with_direction(boss, &direction_flags, &action_flags, &facing_state, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
						io_write8(boss + 0x12u, 8u);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
						io_write8(boss + 0x32u, 4u);
					}
					io_write8(boss + 0x26u, 0xE0u);
					io_write8(boss + 0x25u, 7u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					direction_flags = (direction_flags & ~0xFFFFu) | 0xFE80u;
					r65 = direction_flags;
					boss_projectile_and_vertical_step((uint8_t)direction_flags, boss, &action_flags, &facing_state, p_sprite_attributes, p_active_flag, p_object_slot, &carry);
				}
			}
			else
			{
				direction_flags = (direction_flags & ~0xFFFFu) | (uint16_t)action_flags;
				t4 = direction_flags & 0x402u;
				direction_flags = (direction_flags & ~0xFFFFu) | t4;
				r65 = direction_flags;
				if (t4 != 0u)
				{
					if (io_read8(boss + 0x2Cu) != 0u)
					{
						if (io_read8(boss + 0x12u) == 8u)
						{
							carry = flip_object_x_velocity(boss);
							carry = turn_object_to_face_right(boss);
						}
						else if ((action_flags & 0x200u) != 0u)
						{
							carry = flip_object_x_velocity(boss);
							io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
							io_write8(boss + 0x26u, 0xE0u);
							carry = 0u;
							io_write8(boss + 0x25u, 7u);
						}
						else
						{
							direction_flags = 0x14u;
							r65 = 0x14u;
							spawn_boss_group_plain(boss, &direction_flags, &action_flags, &facing_state, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
							spawn_boss_group_6a_direction(boss, &direction_flags, &action_flags, &facing_state, p_sprite_attributes, &sprite_data, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
							io_write16(boss + 0x64u, 6u);
							io_write16(boss + 0x66u, 0x15u);
							io_write16(boss + 0x68u, 0u);
							io_write16(boss + 0x6Au, 0u);
							carry = flip_object_x_velocity(boss);
							carry = turn_object_to_face_right(boss);
						}
					}
					else
					{
						load_boss_sprites_set_state(boss, &direction_flags, &action_flags, &facing_state, p_sprite_attributes, &sprite_data, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
						facing_state = turn_object_to_face_right_check(facing_state, boss);
						carry = flip_object_x_velocity(boss);
						carry = turn_object_to_face_right(boss);
					}
				}
				else if ((action_flags & 0x40u) != 0u)
				{
					io_write8(boss + 0xBu, 0x10u);
					direction_flags = (direction_flags & ~0xFFu) | 0xE0u;
					boss_enter_state_six((uint8_t)direction_flags, boss, &action_flags, &facing_state, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
				}
				else if ((action_flags & 0x1000u) != 0u)
				{
					action_flags = (action_flags & ~0xFFu) | (r67 & 0xFFu);
					boss_load_sprites_or_spawn(boss, &direction_flags, &action_flags, &facing_state, p_sprite_attributes, &sprite_data, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
					spawn_boss_group_6a_phase(boss, &direction_flags, &action_flags, &facing_state, p_sprite_attributes, &sprite_data, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
					io_write16(boss + 0x64u, 6u);
					io_write16(boss + 0x66u, 0x15u);
					io_write16(boss + 0x68u, 0u);
					io_write16(boss + 0x6Au, 0u);
					io_write8(boss + 0x32u, 4u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					direction_flags = (direction_flags & ~0xFFFFu) | 0xFE80u;
					r65 = direction_flags;
					boss_projectile_and_vertical_step((uint8_t)direction_flags, boss, &action_flags, &facing_state, p_sprite_attributes, p_active_flag, p_object_slot, &carry);
					carry = turn_object_to_face_right(boss);
				}
				else if (io_read8(boss + 0x12u) == 8u)
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					direction_flags = (direction_flags & ~0xFFFFu) | 0xFE80u;
					r65 = direction_flags;
					boss_projectile_and_vertical_step((uint8_t)direction_flags, boss, &action_flags, &facing_state, p_sprite_attributes, p_active_flag, p_object_slot, &carry);
					carry = turn_object_to_face_right(boss);
				}
				else if ((action_flags & 0x200u) != 0u)
				{
					facing_state = turn_object_to_face_right_check(facing_state, boss);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					io_write8(boss + 0x26u, 0xE0u);
					carry = 0u;
					io_write8(boss + 0x25u, 7u);
				}
				else
				{
					if (io_read8(boss + 0x2Cu) != 0u)
					{
						action_flags = (action_flags & ~0xFFu) | (r67 & 0xFFu);
						boss_load_sprites_or_spawn(boss, &direction_flags, &action_flags, &facing_state, p_sprite_attributes, &sprite_data, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
						spawn_boss_group_6a_phase(boss, &direction_flags, &action_flags, &facing_state, p_sprite_attributes, &sprite_data, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
						io_write16(boss + 0x64u, 6u);
						io_write16(boss + 0x66u, 0x15u);
						io_write16(boss + 0x68u, 0u);
						io_write16(boss + 0x6Au, 0u);
						io_write8(boss + 0x32u, 4u);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					}
					else
					{
						load_boss_sprites_set_state(boss, &direction_flags, &action_flags, &facing_state, p_sprite_attributes, &sprite_data, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
						facing_state = turn_object_to_face_right_check(facing_state, boss);
					}
					direction_flags = (direction_flags & ~0xFFFFu) | 0xFE80u;
					r65 = direction_flags;
					boss_projectile_and_vertical_step((uint8_t)direction_flags, boss, &action_flags, &facing_state, p_sprite_attributes, p_active_flag, p_object_slot, &carry);
					carry = turn_object_to_face_right(boss);
				}
			}
		}
	}
	*p_direction_flags = direction_flags;
	*p_action_flags = action_flags;
	*p_facing_state = facing_state;
	*p_sprite_data = (*p_sprite_data & 0xFFFF0000u) | (sprite_data & 0xFFFFu);
	*p_carry = carry;
}

/* Advances the object's sprite scroll, clears its animation flags, sets its animation frame, and turns
   it to face right. */
uint32_t turn_object_to_face_right(uint32_t object)
{
	uint32_t carry = 0;

	carry = advance_sprite_scroll(object);
	io_write16(object + 0x22u, io_read16(object + 0x22u) & ~0x101u);
	io_write8(object + 0xBu, 0x10u);
	return set_object_facing_right(object);
}

/* Sets the object to face right with its standing animation frame and sprite type. */
uint32_t set_object_facing_right(uint32_t object)
{
	uint32_t carry = 0;

	io_write8(object + 0xCCu, 0xE0u);
	io_write8(object + 0x12u, 8u);
	io_write8(object + 0x26u, 0xE0u);
	carry = 0u;
	io_write8(object + 0x25u, 7u);
	return carry;
}

/* Checks whether the object's facing matches the rightward direction and resets its timer if it does
   not. */
uint32_t turn_object_to_face_right_check(uint32_t direction, uint32_t object)
{
	uint8_t expected_direction = 0;

	r70 = 0x10u;
	expected_direction = 0x10u;
	direction = check_direction_and_reset_timer(expected_direction, direction, object);
	return direction;
}

/* Runs the boss's battle state machine, transitioning between dismount, fight, and retreat phases by
   spawning groups, loading sprites, and updating positions. */
void boss_battle_phase_handler(uint32_t boss, uint32_t *p_action_word, uint32_t *p_flags_word, uint32_t *p_direction, uint32_t *p_sprite_attributes, uint32_t *p_timer, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_sprite_table, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t action_word = *p_action_word;
	uint32_t flags_word = *p_flags_word;
	uint32_t direction = *p_direction;
	uint32_t timer = *p_timer;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0, t3 = 0, t4 = 0;

	if (io_read8(boss + 0x2Cu) == 4u)
	{
		action_word = (action_word & ~0xFFu) | 0x20u;
		clamp_horse_anim_frame((uint8_t)action_word, boss);
		io_write8(boss + 0x12u, 2u);
		io_write8(boss + 0x32u, 0u);
		carry = apply_scroll_speed_offset(boss);
	}
	else
	{
		action_word = (action_word & ~0xFFFFu) | io_read16(boss + 0x22u);
		flags_word = (flags_word & ~0xFFFFu) | (uint16_t)action_word;
		r67 = flags_word;
		t1 = action_word & 0xE804u;
		carry = 0u;
		action_word = (action_word & ~0xFFFFu) | t1;
		r65 = action_word;
		if (t1 == 0u)
		{
			if ((flags_word & 0x20u) != 0u)
			{
				if ((io_read8(boss + 0x37u) & 0x40u) == 0u || (io_read8(boss + 0xBu) & 0x10u) == 0u)
					boss_turn_and_charge(boss, &action_word, &flags_word, &direction, p_sprite_attributes, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot, &carry);
				else
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x20u);
					action_word = 0u;
					boss_spawn_first_group(boss, &action_word, &flags_word, &direction, p_sprite_attributes, p_active_flag, p_source_data, &ignored, &ignored_2, p_object_slot);
					if (io_read8(boss + 0x2Cu) != 0u)
					{
						flags_word = (flags_word & ~0xFFu) | (r67 & 0xFFu);
						boss_load_sprites_or_spawn(boss, &action_word, &flags_word, &direction, p_sprite_attributes, &timer, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
						spawn_boss_group_6a_phase(boss, &action_word, &flags_word, &direction, p_sprite_attributes, &timer, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
						io_write16(boss + 0x64u, 6u);
						io_write16(boss + 0x66u, 0x15u);
						io_write16(boss + 0x68u, 0u);
						io_write16(boss + 0x6Au, 0u);
						io_write8(boss + 0x32u, 4u);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					}
					else
					{
						load_boss_sprites_set_state(boss, &action_word, &flags_word, &direction, p_sprite_attributes, &timer, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
						direction = turn_object_to_face_left_check(direction, boss);
					}
					action_word = (action_word & ~0xFFFFu) | 0x180u;
					r65 = action_word;
					boss_projectile_and_vertical_step((uint8_t)action_word, boss, &flags_word, &direction, p_sprite_attributes, p_source_data, p_object_slot, &carry);
					carry = turn_object_to_face_left(boss);
				}
			}
			else if ((flags_word & 0x10u) != 0u)
			{
				if ((flags_word & 0x200u) == 0u)
				{
					t2 = io_read8(boss + 0x12u);
					carry = t2 < 2u;
					if (t2 != 2u)
					{
						horse_rider_tick_if_dismounted(boss, &action_word, &ignored_3, &ignored_4, p_sprite_attributes, &timer, p_active_flag, &ignored_5, &ignored, &ignored_2, p_object_slot, &carry);
						io_write8(boss + 0x2Cu, io_read8(boss + 0x2Du));
						action_word = (action_word & ~0xFFFFu) | 0x143u;
						r65 = action_word;
						spawn_boss_group_plain(boss, &action_word, &ignored_3, &ignored_4, p_sprite_attributes, p_active_flag, &ignored_5, &ignored, &ignored_2, p_object_slot);
						action_word = (action_word & ~0xFFFFu) | 0x144u;
						r65 = action_word;
						boss_group_spawn_facing_left(boss, &action_word, &flags_word, &direction, p_sprite_attributes, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x80u);
						carry = turn_object_to_face_left(boss);
						io_write16(boss + 0x7Au, 0u);
						io_write16(boss + 0x78u, 0u);
						carry = 0u;
						io_write16(boss + 0x7Eu, 0u);
						io_write16(boss + 0x7Cu, 0u);
					}
				}
			}
			else if ((flags_word & 8u) != 0u)
			{
				action_word = (action_word & ~0xFFFFu) | (uint16_t)flags_word;
				if ((action_word & 0x402u) != 0u)
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					if (io_read8(boss + 0x12u) != 2u)
					{
						t3 = flags_word & 0x200u;
						flags_word = (flags_word & ~0xFFFFu) | t3;
						r67 = flags_word;
						if (t3 == 0u)
						{
							io_write8(boss + 0xCCu, 0x20u);
							spawn_boss_group_with_wraparound(boss, p_sprite_attributes, p_active_flag, p_object_slot);
							action_word = 0x10E00FEu;
							r65 = 0x10E00FEu;
							boss_group_spawn_with_direction(boss, &action_word, &flags_word, &direction, p_sprite_attributes, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot, &carry);
							io_write8(boss + 0x12u, 2u);
						}
					}
					io_write8(boss + 0x26u, 0x20u);
					io_write8(boss + 0x25u, 1u);
					io_write8(boss + 0x32u, 0u);
					carry = horse_rider_update_x_position(boss);
				}
				else
				{
					if (io_read8(boss + 0x12u) != 2u && (flags_word & 0x200u) == 0u)
					{
						io_write8(boss + 0xCCu, 0x20u);
						spawn_boss_group_from_direction(boss, p_sprite_attributes, p_active_flag, p_object_slot);
						action_word = 0x10E00FEu;
						r65 = 0x10E00FEu;
						boss_group_spawn_with_direction(boss, &action_word, &flags_word, &direction, p_sprite_attributes, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot, &carry);
						io_write8(boss + 0x12u, 2u);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
						io_write8(boss + 0x32u, 4u);
					}
					io_write8(boss + 0x26u, 0x20u);
					io_write8(boss + 0x25u, 1u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					action_word = (action_word & ~0xFFFFu) | 0x180u;
					r65 = action_word;
					boss_projectile_and_vertical_step((uint8_t)action_word, boss, &flags_word, &direction, p_sprite_attributes, p_source_data, p_object_slot, &carry);
				}
			}
			else
			{
				action_word = (action_word & ~0xFFFFu) | (uint16_t)flags_word;
				t4 = action_word & 0x402u;
				action_word = (action_word & ~0xFFFFu) | t4;
				r65 = action_word;
				if (t4 != 0u)
				{
					if (io_read8(boss + 0x2Cu) != 0u)
					{
						if (io_read8(boss + 0x12u) == 2u)
						{
							carry = horse_rider_update_x_position(boss);
							carry = turn_object_to_face_left(boss);
						}
						else if ((flags_word & 0x200u) != 0u)
						{
							carry = horse_rider_update_x_position(boss);
							io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
							io_write8(boss + 0x26u, 0x20u);
							carry = 0u;
							io_write8(boss + 0x25u, 1u);
						}
						else
						{
							action_word = 0x14u;
							r65 = 0x14u;
							spawn_boss_group_plain(boss, &action_word, &flags_word, &direction, p_sprite_attributes, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
							spawn_boss_group_6a_direction(boss, &action_word, &flags_word, &direction, p_sprite_attributes, &timer, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
							io_write16(boss + 0x64u, 6u);
							io_write16(boss + 0x66u, 0x15u);
							io_write16(boss + 0x68u, 0u);
							io_write16(boss + 0x6Au, 0u);
							carry = horse_rider_update_x_position(boss);
							carry = turn_object_to_face_left(boss);
						}
					}
					else
					{
						load_boss_sprites_set_state(boss, &action_word, &flags_word, &direction, p_sprite_attributes, &timer, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
						direction = turn_object_to_face_left_check(direction, boss);
						carry = horse_rider_update_x_position(boss);
						carry = turn_object_to_face_left(boss);
					}
				}
				else if ((flags_word & 0x40u) != 0u)
				{
					io_write8(boss + 0xBu, 0u);
					action_word = 0x20u;
					r65 = 0x20u;
					boss_enter_state_two((uint8_t)action_word, boss, &flags_word, &direction, p_sprite_attributes, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot, &carry);
				}
				else if ((flags_word & 0x1000u) != 0u)
				{
					flags_word = (flags_word & ~0xFFu) | (r67 & 0xFFu);
					boss_load_sprites_or_spawn(boss, &action_word, &flags_word, &direction, p_sprite_attributes, &timer, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
					spawn_boss_group_6a_phase(boss, &action_word, &flags_word, &direction, p_sprite_attributes, &timer, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
					io_write16(boss + 0x64u, 6u);
					io_write16(boss + 0x66u, 0x15u);
					io_write16(boss + 0x68u, 0u);
					io_write16(boss + 0x6Au, 0u);
					io_write8(boss + 0x32u, 4u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					action_word = (action_word & ~0xFFFFu) | 0x180u;
					r65 = action_word;
					boss_projectile_and_vertical_step((uint8_t)action_word, boss, &flags_word, &direction, p_sprite_attributes, p_source_data, p_object_slot, &carry);
					carry = turn_object_to_face_left(boss);
				}
				else if (io_read8(boss + 0x12u) == 2u)
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					action_word = (action_word & ~0xFFFFu) | 0x180u;
					r65 = action_word;
					boss_projectile_and_vertical_step((uint8_t)action_word, boss, &flags_word, &direction, p_sprite_attributes, p_source_data, p_object_slot, &carry);
					carry = turn_object_to_face_left(boss);
				}
				else if ((flags_word & 0x200u) != 0u)
				{
					direction = turn_object_to_face_left_check(direction, boss);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					io_write8(boss + 0x26u, 0x20u);
					carry = 0u;
					io_write8(boss + 0x25u, 1u);
				}
				else
				{
					if (io_read8(boss + 0x2Cu) != 0u)
					{
						flags_word = (flags_word & ~0xFFu) | (r67 & 0xFFu);
						boss_load_sprites_or_spawn(boss, &action_word, &flags_word, &direction, p_sprite_attributes, &timer, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
						spawn_boss_group_6a_phase(boss, &action_word, &flags_word, &direction, p_sprite_attributes, &timer, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
						io_write16(boss + 0x64u, 6u);
						io_write16(boss + 0x66u, 0x15u);
						io_write16(boss + 0x68u, 0u);
						io_write16(boss + 0x6Au, 0u);
						io_write8(boss + 0x32u, 4u);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					}
					else
					{
						load_boss_sprites_set_state(boss, &action_word, &flags_word, &direction, p_sprite_attributes, &timer, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
						direction = turn_object_to_face_left_check(direction, boss);
					}
					action_word = (action_word & ~0xFFFFu) | 0x180u;
					r65 = action_word;
					boss_projectile_and_vertical_step((uint8_t)action_word, boss, &flags_word, &direction, p_sprite_attributes, p_source_data, p_object_slot, &carry);
					carry = turn_object_to_face_left(boss);
				}
			}
		}
	}
	*p_action_word = action_word;
	*p_flags_word = flags_word;
	*p_direction = direction;
	*p_timer = (*p_timer & 0xFFFF0000u) | (timer & 0xFFFFu);
	*p_carry = carry;
}

/* Advances the object's sprite scroll, clears its animation flags, sets its animation frame, and turns
   it to face left. */
uint32_t turn_object_to_face_left(uint32_t object)
{
	uint32_t carry = 0;

	carry = advance_sprite_scroll(object);
	io_write16(object + 0x22u, io_read16(object + 0x22u) & ~0x101u);
	io_write8(object + 0xBu, 0u);
	return set_object_facing_left(object);
}

/* Sets the object to face left with its standing animation frame and sprite type. */
uint32_t set_object_facing_left(uint32_t object)
{
	uint32_t carry = 0;

	io_write8(object + 0xCCu, 0x20u);
	io_write8(object + 0x12u, 2u);
	io_write8(object + 0x26u, 0x20u);
	carry = 0u;
	io_write8(object + 0x25u, 1u);
	return carry;
}

/* Checks whether the object's facing matches the leftward direction and resets its timer if it does not. */
uint32_t turn_object_to_face_left_check(uint32_t direction, uint32_t object)
{
	uint8_t expected_direction = 0;

	r70 = 0u;
	expected_direction = 0u;
	direction = check_direction_and_reset_timer(expected_direction, direction, object);
	return direction;
}

/* Handles the boss's battle state each frame, dispatching on state flags to run dismount, mount, attack,
   and movement phases while spawning enemy groups and loading sprites. */
void boss_battle_state_handler(uint32_t boss, uint32_t *p_action_data, uint32_t *p_state_flags, uint32_t *p_direction, uint32_t *p_sprite_flags, uint32_t *p_projectile_data, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t action_data = *p_action_data;
	uint32_t state_flags = *p_state_flags;
	uint32_t direction = *p_direction;
	uint32_t projectile_data = *p_projectile_data;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0, t3 = 0, t4 = 0;

	if (io_read8(boss + 0x2Cu) == 4u)
	{
		action_data = (action_data & ~0xFFu) | 0xA0u;
		clamp_horse_anim_frame((uint8_t)action_data, boss);
		io_write8(boss + 0x12u, 6u);
		io_write8(boss + 0x32u, 0u);
		carry = apply_scroll_speed_offset(boss);
	}
	else
	{
		action_data = (action_data & ~0xFFFFu) | io_read16(boss + 0x22u);
		state_flags = (state_flags & ~0xFFFFu) | (uint16_t)action_data;
		r67 = state_flags;
		t1 = action_data & 0xE804u;
		carry = 0u;
		action_data = (action_data & ~0xFFFFu) | t1;
		r65 = action_data;
		if (t1 == 0u)
		{
			if ((state_flags & 0x20u) != 0u)
			{
				if ((io_read8(boss + 0x37u) & 0x40u) == 0u || (io_read8(boss + 0xBu) & 0x10u) != 0u)
					update_horse_rider_facing(boss, &action_data, &state_flags, &direction, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, &carry);
				else
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x20u);
					action_data = 0u;
					boss_spawn_first_group(boss, &action_data, &state_flags, &direction, p_sprite_flags, p_sprite_attributes, p_sprite_count, &ignored, &ignored_2, p_source_data_2);
					if (io_read8(boss + 0x2Cu) != 0u)
					{
						state_flags = (state_flags & ~0xFFu) | (r67 & 0xFFu);
						boss_load_sprites_or_spawn(boss, &action_data, &state_flags, &direction, p_sprite_flags, &projectile_data, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
						spawn_boss_group_72_phase(boss, &action_data, &state_flags, &direction, p_sprite_flags, &projectile_data, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
						io_write16(boss + 0x64u, 6u);
						io_write16(boss + 0x66u, 0x15u);
						io_write16(boss + 0x68u, 0u);
						io_write16(boss + 0x6Au, 0u);
						io_write8(boss + 0x32u, 4u);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					}
					else
					{
						load_boss_sprites_set_state(boss, &action_data, &state_flags, &direction, p_sprite_flags, &projectile_data, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
						direction = set_direction_up_with_check(direction, boss);
					}
					action_data = (action_data & ~0xFFFFu) | 0xFE80u;
					r65 = action_data;
					boss_projectile_and_vertical_step((uint8_t)action_data, boss, &state_flags, &direction, p_sprite_flags, p_sprite_count, p_source_data_2, &carry);
					carry = turn_object_to_face_left_wide(boss);
				}
			}
			else if ((state_flags & 0x10u) != 0u)
			{
				if ((state_flags & 0x200u) == 0u)
				{
					t2 = io_read8(boss + 0x12u);
					carry = t2 < 6u;
					if (t2 != 6u)
					{
						horse_rider_tick_if_dismounted(boss, &action_data, &ignored_3, &ignored_4, p_sprite_flags, &projectile_data, p_sprite_attributes, &ignored_5, &ignored, &ignored_2, p_source_data_2, &carry);
						io_write8(boss + 0x2Cu, io_read8(boss + 0x2Du));
						action_data = (action_data & ~0xFFFFu) | 0x14Bu;
						r65 = action_data;
						spawn_boss_group_plain(boss, &action_data, &ignored_3, &ignored_4, p_sprite_flags, p_sprite_attributes, &ignored_5, &ignored, &ignored_2, p_source_data_2);
						action_data = (action_data & ~0xFFFFu) | 0x14Cu;
						r65 = action_data;
						boss_group_spawn_facing_left(boss, &action_data, &state_flags, &direction, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x80u);
						carry = turn_object_to_face_left_wide(boss);
						io_write16(boss + 0x7Au, 0u);
						io_write16(boss + 0x78u, 0u);
						carry = 0u;
						io_write16(boss + 0x7Eu, 0u);
						io_write16(boss + 0x7Cu, 0u);
					}
				}
			}
			else if ((state_flags & 8u) != 0u)
			{
				action_data = (action_data & ~0xFFFFu) | (uint16_t)state_flags;
				if ((action_data & 0x402u) != 0u)
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					if (io_read8(boss + 0x12u) != 6u)
					{
						t3 = state_flags & 0x200u;
						state_flags = (state_flags & ~0xFFFFu) | t3;
						r67 = state_flags;
						if (t3 == 0u)
						{
							io_write8(boss + 0xCCu, 0xA0u);
							spawn_boss_group_with_wraparound(boss, p_sprite_flags, p_sprite_attributes, p_source_data_2);
							action_data = 0xEF00E3u;
							r65 = 0xEF00E3u;
							boss_group_spawn_with_direction(boss, &action_data, &state_flags, &direction, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, &carry);
							io_write8(boss + 0x12u, 6u);
						}
					}
					io_write8(boss + 0x26u, 0xA0u);
					io_write8(boss + 0x25u, 5u);
					io_write8(boss + 0x32u, 0u);
					carry = flip_object_x_velocity(boss);
				}
				else
				{
					if (io_read8(boss + 0x12u) != 6u && (state_flags & 0x200u) == 0u)
					{
						io_write8(boss + 0xCCu, 0xA0u);
						if ((io_read8(boss + 0x23u) & 1u) != 0u)
						{
							spawn_boss_group_wrap_direction(boss, &ignored_6, p_sprite_flags, p_sprite_attributes, p_source_data_2);
							io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
							action_data = 0x17F017Fu;
						}
						else
						{
							spawn_boss_group_from_direction(boss, p_sprite_flags, p_sprite_attributes, p_source_data_2);
							io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
							action_data = 0xEF00E3u;
						}
						r65 = action_data;
						boss_group_spawn_with_direction(boss, &action_data, &state_flags, &direction, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, &carry);
						io_write8(boss + 0x12u, 6u);
						io_write8(boss + 0x32u, 4u);
					}
					io_write8(boss + 0x26u, 0xA0u);
					io_write8(boss + 0x25u, 5u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					action_data = (action_data & ~0xFFFFu) | 0xFE80u;
					r65 = action_data;
					boss_projectile_and_vertical_step((uint8_t)action_data, boss, &state_flags, &direction, p_sprite_flags, p_sprite_count, p_source_data_2, &carry);
				}
			}
			else
			{
				action_data = (action_data & ~0xFFFFu) | (uint16_t)state_flags;
				t4 = action_data & 0x402u;
				action_data = (action_data & ~0xFFFFu) | t4;
				r65 = action_data;
				if (t4 != 0u)
				{
					if (io_read8(boss + 0x2Cu) != 0u)
					{
						if (io_read8(boss + 0x12u) == 6u)
						{
							carry = flip_object_x_velocity(boss);
							carry = turn_object_to_face_left_wide(boss);
						}
						else if ((state_flags & 0x200u) != 0u)
						{
							carry = flip_object_x_velocity(boss);
							io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
							io_write8(boss + 0x26u, 0xA0u);
							carry = 0u;
							io_write8(boss + 0x25u, 5u);
						}
						else
						{
							action_data = 0x14u;
							r65 = 0x14u;
							spawn_boss_group_plain(boss, &action_data, &state_flags, &direction, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
							spawn_boss_phase_group(boss, &action_data, &state_flags, &direction, p_sprite_flags, &projectile_data, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
							io_write16(boss + 0x64u, 6u);
							io_write16(boss + 0x66u, 0x15u);
							io_write16(boss + 0x68u, 0u);
							io_write16(boss + 0x6Au, 0u);
							carry = flip_object_x_velocity(boss);
							carry = turn_object_to_face_left_wide(boss);
						}
					}
					else
					{
						load_boss_sprites_set_state(boss, &action_data, &state_flags, &direction, p_sprite_flags, &projectile_data, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
						direction = set_direction_down_with_check(direction, boss);
						carry = flip_object_x_velocity(boss);
						carry = turn_object_to_face_left_wide(boss);
					}
				}
				else if ((state_flags & 0x40u) != 0u)
				{
					io_write8(boss + 0xBu, 0x10u);
					action_data = (action_data & ~0xFFu) | 0xA0u;
					boss_enter_state_six((uint8_t)action_data, boss, &state_flags, &direction, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, &carry);
				}
				else if ((state_flags & 1u) != 0u)
				{
					if ((state_flags & 0x200u) != 0u)
					{
						if ((unk_104300 != 5u || (unk_1060AD & 1u) != 0u) && (io_read8(boss + 0x36u) & 8u) == 0u)
						{
							io_write8(boss + 0x26u, 0xC0u);
							carry = 0u;
							io_write8(boss + 0x25u, 6u);
						}
						else
						{
							io_write8(boss + 0x26u, 0xA0u);
							carry = 0u;
							io_write8(boss + 0x25u, 5u);
						}
					}
					else if (io_read8(boss + 0x2Eu) == 0u)
					{
						io_write16(boss + 0x78u, 0u);
						spawn_boss_group_with_direction(boss, p_sprite_flags, p_sprite_attributes, p_source_data_2);
						io_write16(boss + 0x64u, 6u);
						io_write16(boss + 0x66u, 0xBu);
						io_write16(boss + 0x68u, 0u);
						io_write16(boss + 0x6Au, 0u);
						if ((unk_104300 != 5u || (unk_1060AD & 1u) != 0u) && (io_read8(boss + 0x36u) & 8u) == 0u)
						{
							action_data = 0x1850182u;
							r65 = 0x1850182u;
							boss_group_spawn_with_direction(boss, &action_data, &state_flags, &direction, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, &carry);
							io_write8(boss + 0xCCu, 0xC0u);
							io_write8(boss + 0x26u, 0xC0u);
							io_write8(boss + 0x25u, 6u);
						}
						else
						{
							action_data = 0x1780175u;
							r65 = 0x1780175u;
							boss_group_spawn_with_direction(boss, &action_data, &state_flags, &direction, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, &carry);
							io_write8(boss + 0xCCu, 0xA0u);
							io_write8(boss + 0x26u, 0xA0u);
							io_write8(boss + 0x25u, 5u);
						}
						io_write8(boss + 0x12u, 6u);
						carry = 0u;
						io_write8(boss + 0xBu, 0x10u);
					}
					else
					{
						io_write8(boss + 0xBu, 0x10u);
						if ((unk_104300 != 5u || (unk_1060AD & 1u) != 0u) && (io_read8(boss + 0x36u) & 8u) == 0u)
						{
							io_write8(boss + 0x26u, 0xC0u);
							carry = 0u;
							io_write8(boss + 0x25u, 6u);
						}
						else
						{
							io_write8(boss + 0x26u, 0xA0u);
							carry = 0u;
							io_write8(boss + 0x25u, 5u);
						}
					}
				}
				else if ((state_flags & 0x1000u) != 0u)
				{
					state_flags = (state_flags & ~0xFFu) | (r67 & 0xFFu);
					boss_load_sprites_or_spawn(boss, &action_data, &state_flags, &direction, p_sprite_flags, &projectile_data, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
					spawn_boss_group_72_phase(boss, &action_data, &state_flags, &direction, p_sprite_flags, &projectile_data, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
					io_write16(boss + 0x64u, 6u);
					io_write16(boss + 0x66u, 0x15u);
					io_write16(boss + 0x68u, 0u);
					io_write16(boss + 0x6Au, 0u);
					io_write8(boss + 0x32u, 4u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					action_data = (action_data & ~0xFFFFu) | 0xFE80u;
					r65 = action_data;
					boss_projectile_and_vertical_step((uint8_t)action_data, boss, &state_flags, &direction, p_sprite_flags, p_sprite_count, p_source_data_2, &carry);
					carry = turn_object_to_face_left_wide(boss);
				}
				else if (io_read8(boss + 0x12u) == 6u)
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					action_data = (action_data & ~0xFFFFu) | 0xFE80u;
					r65 = action_data;
					boss_projectile_and_vertical_step((uint8_t)action_data, boss, &state_flags, &direction, p_sprite_flags, p_sprite_count, p_source_data_2, &carry);
					carry = turn_object_to_face_left_wide(boss);
				}
				else if ((state_flags & 0x200u) != 0u)
				{
					direction = set_direction_down_with_check(direction, boss);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					io_write8(boss + 0x26u, 0xA0u);
					carry = 0u;
					io_write8(boss + 0x25u, 5u);
				}
				else
				{
					if (io_read8(boss + 0x2Cu) != 0u)
					{
						state_flags = (state_flags & ~0xFFu) | (r67 & 0xFFu);
						boss_load_sprites_or_spawn(boss, &action_data, &state_flags, &direction, p_sprite_flags, &projectile_data, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
						spawn_boss_group_72_phase(boss, &action_data, &state_flags, &direction, p_sprite_flags, &projectile_data, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
						io_write16(boss + 0x64u, 6u);
						io_write16(boss + 0x66u, 0x15u);
						io_write16(boss + 0x68u, 0u);
						io_write16(boss + 0x6Au, 0u);
						io_write8(boss + 0x32u, 4u);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					}
					else
					{
						load_boss_sprites_set_state(boss, &action_data, &state_flags, &direction, p_sprite_flags, &projectile_data, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
						direction = set_direction_up_with_check(direction, boss);
					}
					action_data = (action_data & ~0xFFFFu) | 0xFE80u;
					r65 = action_data;
					boss_projectile_and_vertical_step((uint8_t)action_data, boss, &state_flags, &direction, p_sprite_flags, p_sprite_count, p_source_data_2, &carry);
					carry = turn_object_to_face_left_wide(boss);
				}
			}
		}
	}
	*p_action_data = action_data;
	*p_state_flags = state_flags;
	*p_direction = direction;
	*p_projectile_data = (*p_projectile_data & 0xFFFF0000u) | (projectile_data & 0xFFFFu);
	*p_carry = carry;
}

/* Advances the object's sprite scroll, clears its animation flags, and turns it to face left with a wide
   sprite variant. */
uint32_t turn_object_to_face_left_wide(uint32_t object)
{
	uint32_t carry = 0;

	carry = advance_sprite_scroll(object);
	io_write16(object + 0x22u, io_read16(object + 0x22u) & ~0x101u);
	return set_object_facing_left_wide(object);
}

/* Sets the object to face left with a wide sprite variant and an extra field value. */
uint32_t set_object_facing_left_wide(uint32_t object)
{
	uint32_t carry = 0;

	io_write8(object + 0xCCu, 0xA0u);
	io_write8(object + 0x26u, 0xA0u);
	io_write8(object + 0x25u, 5u);
	io_write8(object + 0x12u, 6u);
	carry = 0u;
	io_write8(object + 0xBu, 0x10u);
	return carry;
}

/* Sets the direction to down and checks it against the object's facing, resetting the timer on a
   mismatch. */
uint32_t set_direction_down_with_check(uint32_t direction, uint32_t object)
{
	uint8_t expected_direction = 0;

	r70 = 0x10u;
	expected_direction = 0x10u;
	direction = check_direction_and_reset_timer(expected_direction, direction, object);
	return direction;
}

/* Runs the boss phase state machine, dispatching on the action flags to spawn enemy groups, load
   sprites, update the horse rider, or transition between attack phases. */
void boss_phase_state_handler(uint32_t boss, uint32_t *p_flags, uint32_t *p_direction, uint32_t *p_state, uint32_t *p_colour, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_sound_data, uint32_t *p_sprite_table, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t flags = *p_flags;
	uint32_t direction = *p_direction;
	uint32_t state = *p_state;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0, t3 = 0, t4 = 0;

	if (io_read8(boss + 0x2Cu) == 4u)
	{
		flags = (flags & ~0xFFu) | 0x60u;
		clamp_horse_anim_frame((uint8_t)flags, boss);
		io_write8(boss + 0x12u, 4u);
		io_write8(boss + 0x32u, 0u);
		carry = apply_scroll_speed_offset(boss);
	}
	else
	{
		flags = (flags & ~0xFFFFu) | io_read16(boss + 0x22u);
		direction = (direction & ~0xFFFFu) | (uint16_t)flags;
		r67 = direction;
		t1 = flags & 0xE804u;
		carry = 0u;
		flags = (flags & ~0xFFFFu) | t1;
		r65 = flags;
		if (t1 == 0u)
		{
			if ((direction & 0x20u) != 0u)
			{
				if ((io_read8(boss + 0x37u) & 0x40u) == 0u || (io_read8(boss + 0xBu) & 0x10u) == 0u)
					update_horse_rider_facing(boss, &flags, &direction, &state, p_colour, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2, &carry);
				else
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x20u);
					flags = 0u;
					boss_spawn_first_group(boss, &flags, &direction, &state, p_colour, p_sprite_data, p_sound_data, &ignored, &ignored_2, p_source_data_2);
					if (io_read8(boss + 0x2Cu) != 0u)
					{
						direction = (direction & ~0xFFu) | (r67 & 0xFFu);
						boss_load_sprites_or_spawn(boss, &flags, &direction, &state, p_colour, &sprite_count, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
						spawn_boss_group_72_phase(boss, &flags, &direction, &state, p_colour, &sprite_count, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
						io_write16(boss + 0x64u, 6u);
						io_write16(boss + 0x66u, 0x15u);
						io_write16(boss + 0x68u, 0u);
						io_write16(boss + 0x6Au, 0u);
						io_write8(boss + 0x32u, 4u);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					}
					else
					{
						load_boss_sprites_set_state(boss, &flags, &direction, &state, p_colour, &sprite_count, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
						state = set_direction_up_with_check(state, boss);
					}
					flags = (flags & ~0xFFFFu) | 0x180u;
					r65 = flags;
					boss_projectile_and_vertical_step((uint8_t)flags, boss, &direction, &state, p_colour, p_sound_data, p_source_data_2, &carry);
					carry = reset_scroll_and_face_right(boss);
				}
			}
			else if ((direction & 0x10u) != 0u)
			{
				if ((direction & 0x200u) == 0u)
				{
					t2 = io_read8(boss + 0x12u);
					carry = t2 < 4u;
					if (t2 != 4u)
					{
						horse_rider_tick_if_dismounted(boss, &flags, &ignored_3, &ignored_4, p_colour, &sprite_count, p_sprite_data, &ignored_5, &ignored, &ignored_2, p_source_data_2, &carry);
						io_write8(boss + 0x2Cu, io_read8(boss + 0x2Du));
						flags = (flags & ~0xFFFFu) | 0x14Bu;
						r65 = flags;
						spawn_boss_group_plain(boss, &flags, &ignored_3, &ignored_4, p_colour, p_sprite_data, &ignored_5, &ignored, &ignored_2, p_source_data_2);
						flags = (flags & ~0xFFFFu) | 0x14Cu;
						r65 = flags;
						boss_group_spawn_facing_left(boss, &flags, &direction, &state, p_colour, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x80u);
						carry = reset_scroll_and_face_right(boss);
						io_write16(boss + 0x7Au, 0u);
						io_write16(boss + 0x78u, 0u);
						carry = 0u;
						io_write16(boss + 0x7Eu, 0u);
						io_write16(boss + 0x7Cu, 0u);
					}
				}
			}
			else if ((direction & 8u) != 0u)
			{
				flags = (flags & ~0xFFFFu) | (uint16_t)direction;
				if ((flags & 0x402u) != 0u)
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					if (io_read8(boss + 0x12u) != 4u)
					{
						t3 = direction & 0x200u;
						direction = (direction & ~0xFFFFu) | t3;
						r67 = direction;
						if (t3 == 0u)
						{
							io_write8(boss + 0xCCu, 0x60u);
							spawn_boss_group_with_wraparound(boss, p_colour, p_sprite_data, p_source_data_2);
							flags = 0x1160104u;
							r65 = 0x1160104u;
							boss_group_spawn_with_direction(boss, &flags, &direction, &state, p_colour, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2, &carry);
							io_write8(boss + 0x12u, 4u);
						}
					}
					io_write8(boss + 0x26u, 0x60u);
					io_write8(boss + 0x25u, 3u);
					io_write8(boss + 0x32u, 0u);
					carry = horse_rider_update_x_position(boss);
				}
				else
				{
					if (io_read8(boss + 0x12u) != 4u && (direction & 0x200u) == 0u)
					{
						io_write8(boss + 0xCCu, 0x60u);
						if ((io_read8(boss + 0x23u) & 1u) != 0u)
						{
							spawn_boss_group_wrap_direction(boss, &ignored_6, p_colour, p_sprite_data, p_source_data_2);
							io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
							flags = 0x17C017Cu;
						}
						else
						{
							spawn_boss_group_from_direction(boss, p_colour, p_sprite_data, p_source_data_2);
							io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
							flags = 0x1160104u;
						}
						r65 = flags;
						boss_group_spawn_with_direction(boss, &flags, &direction, &state, p_colour, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2, &carry);
						io_write8(boss + 0x12u, 4u);
						io_write8(boss + 0x32u, 4u);
					}
					io_write8(boss + 0x26u, 0x60u);
					io_write8(boss + 0x25u, 3u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					flags = (flags & ~0xFFFFu) | 0x180u;
					r65 = flags;
					boss_projectile_and_vertical_step((uint8_t)flags, boss, &direction, &state, p_colour, p_sound_data, p_source_data_2, &carry);
				}
			}
			else
			{
				flags = (flags & ~0xFFFFu) | (uint16_t)direction;
				t4 = flags & 0x402u;
				flags = (flags & ~0xFFFFu) | t4;
				r65 = flags;
				if (t4 != 0u)
				{
					if (io_read8(boss + 0x2Cu) != 0u)
					{
						if (io_read8(boss + 0x12u) == 4u)
						{
							carry = horse_rider_update_x_position(boss);
							carry = reset_scroll_and_face_right(boss);
						}
						else if ((direction & 0x200u) != 0u)
						{
							carry = horse_rider_update_x_position(boss);
							io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
							io_write8(boss + 0x26u, 0x60u);
							carry = 0u;
							io_write8(boss + 0x25u, 4u);
						}
						else
						{
							flags = 0x14u;
							r65 = 0x14u;
							spawn_boss_group_plain(boss, &flags, &direction, &state, p_colour, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
							spawn_boss_phase_group(boss, &flags, &direction, &state, p_colour, &sprite_count, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
							io_write16(boss + 0x64u, 6u);
							io_write16(boss + 0x66u, 0x15u);
							io_write16(boss + 0x68u, 0u);
							io_write16(boss + 0x6Au, 0u);
							carry = horse_rider_update_x_position(boss);
							carry = reset_scroll_and_face_right(boss);
						}
					}
					else
					{
						load_boss_sprites_set_state(boss, &flags, &direction, &state, p_colour, &sprite_count, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
						state = set_direction_up_with_check(state, boss);
						carry = horse_rider_update_x_position(boss);
						carry = reset_scroll_and_face_right(boss);
					}
				}
				else if ((direction & 0x40u) != 0u)
				{
					io_write8(boss + 0xBu, 0u);
					flags = 0x60u;
					r65 = 0x60u;
					boss_enter_state_two((uint8_t)flags, boss, &direction, &state, p_colour, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2, &carry);
				}
				else if ((direction & 1u) != 0u)
				{
					if ((direction & 0x200u) != 0u)
					{
						if ((unk_104300 != 5u || (unk_1060AD & 1u) != 0u) && (io_read8(boss + 0x36u) & 8u) == 0u)
						{
							io_write8(boss + 0x26u, 0x40u);
							carry = 0u;
							io_write8(boss + 0x25u, 2u);
						}
						else
						{
							io_write8(boss + 0x26u, 0x60u);
							carry = 0u;
							io_write8(boss + 0x25u, 3u);
						}
					}
					else if (io_read8(boss + 0x2Eu) == 0u)
					{
						io_write16(boss + 0x78u, 0u);
						spawn_boss_group_with_direction(boss, p_colour, p_sprite_data, p_source_data_2);
						io_write16(boss + 0x64u, 6u);
						io_write16(boss + 0x66u, 0xBu);
						io_write16(boss + 0x68u, 0u);
						io_write16(boss + 0x6Au, 0u);
						if ((unk_104300 != 5u || (unk_1060AD & 1u) != 0u) && (io_read8(boss + 0x36u) & 8u) == 0u)
						{
							flags = 0x1850182u;
							r65 = 0x1850182u;
							boss_group_spawn_with_direction(boss, &flags, &direction, &state, p_colour, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2, &carry);
							io_write8(boss + 0xCCu, 0x40u);
							io_write8(boss + 0x26u, 0x40u);
							io_write8(boss + 0x25u, 2u);
						}
						else
						{
							flags = 0x1780175u;
							r65 = 0x1780175u;
							boss_group_spawn_with_direction(boss, &flags, &direction, &state, p_colour, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2, &carry);
							io_write8(boss + 0xCCu, 0x60u);
							io_write8(boss + 0x26u, 0x60u);
							io_write8(boss + 0x25u, 3u);
						}
						io_write8(boss + 0x12u, 4u);
						carry = 0u;
						io_write8(boss + 0xBu, 0u);
					}
					else
					{
						io_write8(boss + 0xBu, 0u);
						if ((unk_104300 != 5u || (unk_1060AD & 1u) != 0u) && (io_read8(boss + 0x36u) & 8u) == 0u)
						{
							io_write8(boss + 0x26u, 0x40u);
							carry = 0u;
							io_write8(boss + 0x25u, 2u);
						}
						else
						{
							io_write8(boss + 0x26u, 0x60u);
							carry = 0u;
							io_write8(boss + 0x25u, 3u);
						}
					}
				}
				else if ((direction & 0x1000u) != 0u)
				{
					direction = (direction & ~0xFFu) | (r67 & 0xFFu);
					boss_load_sprites_or_spawn(boss, &flags, &direction, &state, p_colour, &sprite_count, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
					spawn_boss_group_72_phase(boss, &flags, &direction, &state, p_colour, &sprite_count, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
					io_write16(boss + 0x64u, 6u);
					io_write16(boss + 0x66u, 0x15u);
					io_write16(boss + 0x68u, 0u);
					io_write16(boss + 0x6Au, 0u);
					io_write8(boss + 0x32u, 4u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					flags = (flags & ~0xFFFFu) | 0x180u;
					r65 = flags;
					boss_projectile_and_vertical_step((uint8_t)flags, boss, &direction, &state, p_colour, p_sound_data, p_source_data_2, &carry);
					carry = reset_scroll_and_face_right(boss);
				}
				else if (io_read8(boss + 0x12u) == 4u)
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					flags = (flags & ~0xFFFFu) | 0x180u;
					r65 = flags;
					boss_projectile_and_vertical_step((uint8_t)flags, boss, &direction, &state, p_colour, p_sound_data, p_source_data_2, &carry);
					carry = reset_scroll_and_face_right(boss);
				}
				else if ((direction & 0x200u) != 0u)
				{
					state = set_direction_up_with_check(state, boss);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					io_write8(boss + 0x26u, 0x60u);
					carry = 0u;
					io_write8(boss + 0x25u, 4u);
				}
				else
				{
					if (io_read8(boss + 0x2Cu) != 0u)
					{
						direction = (direction & ~0xFFu) | (r67 & 0xFFu);
						boss_load_sprites_or_spawn(boss, &flags, &direction, &state, p_colour, &sprite_count, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
						spawn_boss_group_72_phase(boss, &flags, &direction, &state, p_colour, &sprite_count, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
						io_write16(boss + 0x64u, 6u);
						io_write16(boss + 0x66u, 0x15u);
						io_write16(boss + 0x68u, 0u);
						io_write16(boss + 0x6Au, 0u);
						io_write8(boss + 0x32u, 4u);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					}
					else
					{
						load_boss_sprites_set_state(boss, &flags, &direction, &state, p_colour, &sprite_count, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
						state = set_direction_up_with_check(state, boss);
					}
					flags = (flags & ~0xFFFFu) | 0x180u;
					r65 = flags;
					boss_projectile_and_vertical_step((uint8_t)flags, boss, &direction, &state, p_colour, p_sound_data, p_source_data_2, &carry);
					carry = reset_scroll_and_face_right(boss);
				}
			}
		}
	}
	*p_flags = flags;
	*p_direction = direction;
	*p_state = state;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
	*p_carry = carry;
}

/* Advances the sprite scroll, clears the object's animation flags, and sets it to face right with a wide
   sprite. */
uint32_t reset_scroll_and_face_right(uint32_t object)
{
	uint32_t carry = 0;

	carry = advance_sprite_scroll(object);
	io_write16(object + 0x22u, io_read16(object + 0x22u) & ~0x101u);
	return set_object_facing_right_wide(object);
}

/* Sets the object to face right with a wide sprite variant and clears the extra field. */
uint32_t set_object_facing_right_wide(uint32_t object)
{
	uint32_t carry = 0;

	io_write8(object + 0xCCu, 0x60u);
	io_write8(object + 0x26u, 0x60u);
	io_write8(object + 0x25u, 3u);
	io_write8(object + 0x12u, 4u);
	carry = 0u;
	io_write8(object + 0xBu, 0u);
	return carry;
}

/* Sets the direction to up and checks it against the object's facing, resetting the timer on a mismatch. */
uint32_t set_direction_up_with_check(uint32_t direction, uint32_t object)
{
	uint8_t expected_direction = 0;

	r70 = 0u;
	expected_direction = 0u;
	direction = check_direction_and_reset_timer(expected_direction, direction, object);
	return direction;
}

/* Loads the boss's sprite sequence when it is moving or already spawned, otherwise spawns its first
   group. */
void boss_load_sprites_or_spawn(uint32_t boss, uint32_t *p_direction, uint32_t *p_flags, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_sprite_table, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t sprite_data = *p_sprite_data;

	if ((*p_flags & 0x80u) != 0u || (io_read8(boss + 0x2Eu) != 0u && (io_read8(boss + 0x22u) & 2u) != 0u))
		horse_rider_load_sprites(boss, p_direction, &sprite_data, p_sprite_table, p_source_data, p_source_data_2);
	else
	{
		*p_direction = 0u;
		boss_spawn_first_group(boss, p_direction, p_flags, p_sprite_count, p_sprite_attributes, p_count_3, p_active_flag, p_sprite_table, p_source_data, p_source_data_2);
	}
	*p_sprite_data = (*p_sprite_data & 0xFFFF0000u) | (sprite_data & 0xFFFFu);
}

/* Loads the boss's sprite sequence for the next wave and sets the boss state byte to nine. */
void load_boss_sprites_set_state(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t sprite_count = *p_sprite_count;

	boss_load_sprites_next_wave(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &sprite_count, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	io_write8(boss + 0x75u, 9u);
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Reads the boss's wave word and either spawns group 0x6E, sets a script pointer when bit seven is set,
   or spawns a follow-up group with a sprite value chosen from the boss's state. */
void spawn_boss_group_6e_phase(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t animation_link = *p_animation_link;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = 0;

	animation_link = (animation_link & ~0xFFFFu) | io_read16(boss + 0x22u);
	if (io_read8(boss + 0x2Cu) != 0u)
	{
		r67 = (r67 & ~0xFFu) | (animation_link & 0xFFu);
		boss_spawn_group_6e(boss, &sprite_index, &animation_link, p_sprite_flags, p_sprite_attributes, &sprite_count, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	}
	else if ((animation_link & 0x80u) != 0u)
	{
		r67 = (r67 & ~0xFFu) | (animation_link & 0xFFu);
		set_script_pointer_from_index(boss);
	}
	else
	{
		sprite_index = 0x24u;
		if (io_read8(boss + 0x20u) == 2u && (io_read8(boss + 0x27u) & 2u) != 0u)
			sprite_index = (uint8_t)(sprite_index + 1u);
		boss_spawn_followup_group(boss, &sprite_index, &animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
	}
	*p_sprite_index = sprite_index;
	*p_animation_link = animation_link;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Reads the boss's wave word into the full register and either spawns group 0x6E or selects the boss
   group facing direction. */
void spawn_boss_group_6e_direction(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t sprite_count = *p_sprite_count;

	*p_animation_link = io_read16(boss + 0x22u);
	r67 = *p_animation_link;
	if (io_read8(boss + 0x2Cu) != 0u)
		boss_spawn_group_6e(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &sprite_count, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	else
		select_boss_group_facing_direction(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Spawns a follow-up boss group with sprite value 0x2E when the phase counter is set, otherwise spawns
   group 0x6E after ticking the horse rider. */
void boss_spawn_group_6e(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t animation_link = *p_animation_link;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint16_t t1 = 0;

	if (io_read8(boss + 0x2Eu) != 0u)
	{
		if ((io_read8(boss + 0x22u) & 2u) == 0u)
		{
			sprite_index = (sprite_index & ~0xFFu) | 0x2Eu;
			boss_spawn_followup_group(boss, &sprite_index, &animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
		}
	}
	else
	{
		t1 = animation_link & 0x1000u;
		animation_link = (animation_link & ~0xFFFFu) | t1;
		r67 = animation_link;
		if (t1 == 0u)
		{
			horse_rider_tick_if_dismounted(boss, &ignored, &ignored_2, &ignored_3, p_sprite_attributes, &sprite_count, p_count, &ignored_4, &ignored_5, &ignored_6, p_object_slot, &carry);
			sprite_index = 0x6E0000u;
			r65 = 0x6E0000u;
			boss_group_spawn_with_direction(boss, &sprite_index, &animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
		}
	}
	*p_sprite_index = sprite_index;
	*p_animation_link = animation_link;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Reads the boss's wave word and either spawns group 0x6A, updates the facing byte when bit twelve is
   set, sets a script pointer when bit seven is set, or spawns a follow-up group. */
void spawn_boss_group_6a_phase(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t animation_link = *p_animation_link;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = 0;

	animation_link = (animation_link & ~0xFFFFu) | io_read16(boss + 0x22u);
	if (io_read8(boss + 0x2Cu) != 0u)
	{
		r67 = (r67 & ~0xFFu) | (animation_link & 0xFFu);
		boss_spawn_group_6a(boss, p_sprite_index, &animation_link, p_sprite_flags, p_sprite_attributes, &sprite_count, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	}
	else if ((animation_link & 0x1000u) != 0u)
		r67 = (r67 & ~0xFFu) | (animation_link & 0xFFu);
	else if ((animation_link & 0x80u) != 0u)
	{
		r67 = (r67 & ~0xFFu) | (animation_link & 0xFFu);
		set_script_pointer_from_index(boss);
	}
	else
	{
		*p_sprite_index = 0x24u;
		boss_spawn_followup_group(boss, p_sprite_index, &animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
	}
	*p_animation_link = animation_link;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Reads the boss's wave word into the full register and either spawns group 0x6A or selects the boss
   group facing direction when bit twelve is clear. */
void spawn_boss_group_6a_direction(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t sprite_count = *p_sprite_count;
	uint32_t d1 = 0;

	d1 = io_read16(boss + 0x22u);
	r67 = d1;
	if (io_read8(boss + 0x2Cu) != 0u)
		boss_spawn_group_6a(boss, p_sprite_index, &d1, p_sprite_flags, p_sprite_attributes, &sprite_count, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	else if ((d1 & 0x1000u) == 0u)
		select_boss_group_facing_direction(boss, p_sprite_index, &d1, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	*p_animation_link = d1;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Spawns a follow-up boss group with sprite value 0x2E when the phase counter is set, otherwise spawns
   group 0x6A after ticking the horse rider. */
void boss_spawn_group_6a(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t animation_link = *p_animation_link;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint16_t t1 = 0;

	if (io_read8(boss + 0x2Eu) != 0u)
	{
		if ((io_read8(boss + 0x22u) & 2u) == 0u)
		{
			sprite_index = (sprite_index & ~0xFFu) | 0x2Eu;
			boss_spawn_followup_group(boss, &sprite_index, &animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
		}
	}
	else
	{
		t1 = animation_link & 0x1000u;
		animation_link = (animation_link & ~0xFFFFu) | t1;
		r67 = animation_link;
		if (t1 == 0u)
		{
			horse_rider_tick_if_dismounted(boss, &ignored, &ignored_2, &ignored_3, p_sprite_attributes, &sprite_count, p_count, &ignored_4, &ignored_5, &ignored_6, p_object_slot, &carry);
			sprite_index = 0x6A0047u;
			r65 = 0x6A0047u;
			boss_group_spawn_with_direction(boss, &sprite_index, &animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
		}
	}
	*p_sprite_index = sprite_index;
	*p_animation_link = animation_link;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Reads the boss's wave word and either spawns group 0x72, updates the facing byte when bit twelve is
   set, sets a script pointer when bit seven is set, or spawns a follow-up group. */
void spawn_boss_group_72_phase(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t animation_link = *p_animation_link;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = 0;

	animation_link = (animation_link & ~0xFFFFu) | io_read16(boss + 0x22u);
	if (io_read8(boss + 0x2Cu) != 0u)
	{
		r67 = (r67 & ~0xFFu) | (animation_link & 0xFFu);
		boss_spawn_group_72(boss, p_sprite_index, &animation_link, p_sprite_flags, p_sprite_attributes, &sprite_count, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	}
	else if ((animation_link & 0x1000u) != 0u)
		r67 = (r67 & ~0xFFu) | (animation_link & 0xFFu);
	else if ((animation_link & 0x80u) != 0u)
	{
		r67 = (r67 & ~0xFFu) | (animation_link & 0xFFu);
		set_script_pointer_from_index(boss);
	}
	else
	{
		*p_sprite_index = 0x24u;
		boss_spawn_followup_group(boss, p_sprite_index, &animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
	}
	*p_animation_link = animation_link;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Reads the boss state word and, depending on the phase flag, either spawns the follow-up group or
   selects the boss group facing direction. */
void spawn_boss_phase_group(uint32_t boss, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_spawn_offset)
{
	uint32_t sprite_data = *p_sprite_data;
	uint32_t sprite_index = 0;

	sprite_index = io_read16(boss + 0x22u);
	r67 = sprite_index;
	if (io_read8(boss + 0x2Cu) != 0u)
		boss_spawn_group_72(boss, p_sprite_flags, &sprite_index, p_sprite_attributes, p_sprite_count, &sprite_data, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_offset);
	else if ((sprite_index & 0x1000u) == 0u)
		select_boss_group_facing_direction(boss, p_sprite_flags, &sprite_index, p_sprite_attributes, p_sprite_count, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_offset);
	*p_sprite_index = sprite_index;
	*p_sprite_data = (*p_sprite_data & 0xFFFF0000u) | (sprite_data & 0xFFFFu);
}

/* Spawns a follow-up boss group with sprite value 0x2E when the phase counter is set, otherwise spawns
   group 0x72 after ticking the horse rider. */
void boss_spawn_group_72(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t animation_link = *p_animation_link;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint16_t t1 = 0;

	if (io_read8(boss + 0x2Eu) != 0u)
	{
		if ((io_read8(boss + 0x22u) & 2u) == 0u)
		{
			sprite_index = (sprite_index & ~0xFFu) | 0x2Eu;
			boss_spawn_followup_group(boss, &sprite_index, &animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
		}
	}
	else
	{
		t1 = animation_link & 0x1000u;
		animation_link = (animation_link & ~0xFFFFu) | t1;
		r67 = animation_link;
		if (t1 == 0u)
		{
			horse_rider_tick_if_dismounted(boss, &ignored, &ignored_2, &ignored_3, p_sprite_attributes, &sprite_count, p_count, &ignored_4, &ignored_5, &ignored_6, p_object_slot, &carry);
			sprite_index = 0x72004Cu;
			r65 = 0x72004Cu;
			boss_group_spawn_with_direction(boss, &sprite_index, &animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
		}
	}
	*p_sprite_index = sprite_index;
	*p_animation_link = animation_link;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Decrements the horse rider's dismount timer and, once it reaches three, calls horse_rider_update if
   the rider is still active. */
void horse_rider_tick_if_dismounted(uint32_t horse_rider, uint32_t *p_state_byte, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_source_data, uint32_t *p_sprite_table, uint32_t *p_sprite_data, uint32_t *p_source_data_2, uint32_t *p_carry_flag, uint32_t *p_carry)
{
	uint32_t state_byte = *p_state_byte;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = *p_carry;

	state_byte = (state_byte & ~0xFFu) | io_read8(horse_rider + 0x75u);
	state_byte = (state_byte & ~0xFFu) | (uint8_t)(state_byte - 1u);
	carry = (uint8_t)state_byte < 3u;
	if ((uint8_t)state_byte >= 3u)
	{
		carry = 0u;
		if (io_read8(horse_rider + 0x2Cu) != 0u)
			horse_rider_update(horse_rider, &state_byte, p_sprite_index, p_animation_link, p_sprite_flags, &sprite_count, p_source_data, p_sprite_table, p_sprite_data, p_source_data_2, p_carry_flag, &carry);
	}
	*p_state_byte = state_byte;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
	*p_carry = carry;
}

/* Resets the horse rider's dismount counter from offset 0x2D, decrements it, and once it reaches three
   calls horse_rider_update unconditionally. */
void horse_rider_reset_dismount_timer(uint32_t horse_rider, uint32_t *p_state_byte, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_source_data, uint32_t *p_sprite_table, uint32_t *p_sprite_data, uint32_t *p_source_data_2, uint32_t *p_carry_flag, uint32_t *p_carry)
{
	uint32_t state_byte = *p_state_byte;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = *p_carry;

	state_byte = (state_byte & ~0xFFu) | io_read8(horse_rider + 0x75u);
	state_byte = (state_byte & ~0xFFu) | (uint8_t)(state_byte - 1u);
	carry = (uint8_t)state_byte < 3u;
	if ((uint8_t)state_byte >= 3u)
	{
		io_write8(horse_rider + 0x2Cu, io_read8(horse_rider + 0x2Du));
		horse_rider_update(horse_rider, &state_byte, p_sprite_index, p_animation_link, p_sprite_flags, &sprite_count, p_source_data, p_sprite_table, p_sprite_data, p_source_data_2, p_carry_flag, &carry);
	}
	*p_state_byte = state_byte;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
	*p_carry = carry;
}

/* Computes a script table entry from the object's index field and stores the address, then copies a byte
   into the object. */
void set_script_pointer_from_index(uint32_t object)
{
	io_write32(object + 0xC8u, steve_scripts_36_ADDRESS + (uint16_t)(((io_read16(object + 0xECu) - 5u) & 7u) << 2));
	io_write8(object + 0x17u, io_read8(object + 0xAu));
}

/* Replaces the low byte of direction with the object's facing byte and resets the object's timer when
   the direction does not match the expected one. */
uint32_t check_direction_and_reset_timer(uint8_t expected_direction, uint32_t direction, uint32_t object)
{
	direction = (direction & ~0xFFu) | io_read8(object + 0xBu);
	if ((uint8_t)direction != expected_direction)
		io_write16(object + 0x78u, 0u);
	return direction;
}

/* Reads the boss's facing direction, picks a script table, calls spawn_boss_group, and sets the boss's
   animation timing fields. */
void spawn_boss_group_from_direction(uint32_t boss, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_source_data_2)
{
	uint8_t d2_2 = 0;
	uint16_t d1 = 0, d2 = 0, d3 = 0;
	uint32_t a1 = 0, d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0;

	d0 = io_read16(boss + 0xECu);
	d1 = (uint16_t)(d0 - 0x11Eu);
	if (d1 < 8u)
	{
		d2 = 0xCDu;
		if ((io_read8(boss + 0x27u) & 2u) != 0u)
			d2 = 0x12Fu;
		d0 = (uint16_t)(d1 + d2);
	}
	a1 = steve_scripts_81_ADDRESS;
	d2 = 0x12Fu;
	d3 = 0xCDu;
	if ((io_read8(boss + 0x27u) & 2u) == 0u && (io_read8(boss + 0x20u) != 2u || io_read8(boss + 0xCCu) != 0xE0u))
	{
		a1 = 0x66188u;
		d2 = 0xCDu;
		d3 = 0x12Fu;
	}
	if ((uint16_t)(d0 - d2) >= 8u)
		d0 = (uint16_t)(d0 - d3 + d2);
	r67 = io_read8(boss + 0xAu);
	stack_C = d0;
	stack_8 = d2;
	stack = a1;
	r65 = d0;
	spawn_boss_group(boss, &d0, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
	d2_2 = (uint8_t)stack_8;
	io_write32(boss + 0x48u, stack + (uint16_t)(((stack_C - d2_2 + 1u) & 7u) << 2));
	io_write16(boss + 0x64u, 8u);
	io_write16(boss + 0x66u, 0xBu);
	io_write16(boss + 0x68u, 0u);
	io_write16(boss + 0x6Au, 0x21u);
	r70 = (r70 & ~0xFFu) | (d2_2 & 0xFFu);
}

/* Reads the boss's facing direction with wrapping, calls spawn_boss_group, and sets the boss's animation
   timing fields using a different script table. */
void spawn_boss_group_wrap_direction(uint32_t boss, uint32_t *p_direction, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_source_data_2)
{
	uint32_t direction = *p_direction;
	uint16_t d1 = 0, d2 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	direction = (direction & ~0xFFFFu) | io_read16(boss + 0xECu);
	d2 = 0xCDu;
	r70 = 0xCDu;
	if ((io_read8(boss + 0x27u) & 2u) != 0u)
	{
		d2 = 0x12Fu;
		r70 = 0x12Fu;
	}
	d1 = (uint16_t)(direction - d2);
	if (d1 < 8u)
		direction = (direction & ~0xFFFFu) | (uint16_t)(d1 + 0x11Eu);
	r67 = io_read8(boss + 0xAu);
	r65 = direction;
	spawn_boss_group(boss, &direction, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
	direction = (direction & ~0xFFFFu) | io_read16(boss + 0xECu);
	direction = (direction & ~0xFFFFu) | (uint16_t)(direction - 0x11Eu);
	direction = (direction & ~0xFFFFu) | (uint16_t)(direction + 1u);
	direction = direction & ~0xFFF8u;
	direction = (direction & ~0xFFFFu) | (uint16_t)(direction << 2);
	io_write32(boss + 0x48u, steve_scripts_74_ADDRESS + (uint16_t)direction);
	io_write16(boss + 0x64u, 8u);
	io_write16(boss + 0x66u, 6u);
	io_write16(boss + 0x68u, 2u);
	io_write16(boss + 0x6Au, 0x12u);
	*p_direction = direction;
}

/* Reads the boss's timer, applies a wraparound adjustment when a condition is met, then spawns a boss
   group with the result as sprite data. */
void spawn_boss_group_with_wraparound(uint32_t boss, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_source_data_2)
{
	uint16_t d2 = 0, d3 = 0;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	d0 = io_read16(boss + 0xECu);
	d2 = 0x12Du;
	d3 = 0xCBu;
	if ((io_read8(boss + 0x27u) & 2u) == 0u && (io_read8(boss + 0x2Du) != 2u || io_read8(boss + 0xCCu) != 0xE0u))
	{
		d2 = 0xCBu;
		d3 = 0x12Du;
	}
	if ((uint16_t)(d0 - d2) >= 2u)
		d0 = (uint16_t)(d0 - d3 + d2);
	r65 = d0;
	r70 = (r70 & ~0xFFu) | (d2 & 0xFFu);
	spawn_boss_group_plain(boss, &d0, &ignored, &ignored_2, p_sprite_attributes, p_count_3, &ignored_3, &ignored_4, &ignored_5, p_source_data_2);
}

/* Draws a background scroll layer or finds the closest sprite for a target, depending on the game mode. */
void draw_scroll_or_find_sprite(uint32_t scroll_object, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_result_carry, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	if (unk_104300 != 3u)
		draw_background_scroll_layer(scroll_object, p_tile_index, p_tile_offset, p_scroll_offset, p_tile_position, p_tile_data_table, p_tile_pattern_table, p_result_carry, &carry);
	else
		find_closest_sprite_for_target(scroll_object, p_tile_index, p_scroll_offset, p_tile_position, p_tile_data_table, p_tile_pattern_table, &carry);
	*p_carry = carry;
}

/* When the boss is active, calls boss_countdown_spawn_projectile and adjusts vertical speed on the last
   two frames; otherwise clears the boss's active flag. */
void boss_projectile_and_vertical_step(uint8_t direction, uint32_t boss, uint32_t *p_vertical_speed, uint32_t *p_attack_timer, uint32_t *p_sprite_flags, uint32_t *p_sound_data, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t vertical_speed = *p_vertical_speed;
	uint32_t attack_timer = *p_attack_timer;
	uint32_t carry = *p_carry;

	if (io_read8(boss + 0x2Eu) == 0u || (io_read8(boss + 0x22u) & 2u) == 0u)
	{
		io_write16(boss + 0x78u, (direction & ~0xFF00u) | (r65 & 0xFF00u));
		boss_countdown_spawn_projectile(boss, &attack_timer, p_sprite_flags, p_sound_data, p_source_data_2);
		io_write16(boss + 0x7Cu, 0u);
		vertical_speed = (vertical_speed & ~0xFFFFu) | io_read16(boss + 0x36u);
		vertical_speed = vertical_speed & ~0xFFF8u;
		vertical_speed = (vertical_speed & ~0xFFFFu) | (uint16_t)(vertical_speed - 1u);
		r67 = vertical_speed;
		carry = (uint16_t)vertical_speed == 0u;
		if ((uint16_t)vertical_speed == 1u)
		{
			vertical_speed = 0xFE80u;
			set_object_vertical_speed(boss, &vertical_speed, &carry);
		}
		else if ((uint16_t)vertical_speed == 0u)
		{
			vertical_speed = 0x180u;
			set_object_vertical_speed(boss, &vertical_speed, &carry);
		}
	}
	else
	{
		carry = 0u;
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x80u);
	}
	*p_vertical_speed = vertical_speed;
	*p_attack_timer = (*p_attack_timer & 0xFFFF0000u) | (attack_timer & 0xFFFFu);
	*p_carry = carry;
}

/* Counts down the boss's attack timer each frame and, when it reaches zero, spawns a projectile and
   plays a sound. */
void boss_countdown_spawn_projectile(uint32_t boss, uint32_t *p_sprite_flags, uint32_t *p_sprite_priority, uint32_t *p_sound_number, uint32_t *p_sound_data)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint8_t x_high_byte = 0;
	uint16_t y_high_byte = 0;
	uint32_t ignored = 0;
	uint8_t t1 = 0;

	if ((io_read16(boss + 0x36u) & 7u) != 4u)
		return;
	t1 = io_read8(boss + 0x32u);
	io_write8(boss + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	x_high_byte = 0x80u;
	r65 = 0x80u;
	y_high_byte = 0xCu;
	spawn_boss_projectile_type2(x_high_byte, y_high_byte, boss, &sprite_flags, p_sprite_priority, &ignored, p_sound_data);
	io_write8(boss + 0x32u, 0xCu);
	*p_sound_number = 0x14u;
	*p_sound_data = queue_or_play_sound((uint8_t)*p_sound_number, *p_sound_data);
	*p_sprite_flags = (*p_sprite_flags & 0xFFFF0000u) | (sprite_flags & 0xFFFFu);
}

/* Adds the stored scroll speed to the object's scroll position and resets the scroll source to the
   default value. */
uint32_t advance_sprite_scroll(uint32_t object)
{
	uint32_t carry = 0;
	uint16_t d0 = 0;

	d0 = (uint16_t)(io_read16(object + 0xAEu) + 0x21u);
	io_write16(object + 0x54u, io_read16(object + 0x54u) + d0);
	carry = 0u;
	io_write16(object + 0xAEu, 0xFFDFu);
	r65 = d0;
	return carry;
}

/* Reads the scroll speed offset from the table selected by the object's index, applies it to the scroll
   position, and stores the pointer to the offset for later use. */
uint32_t apply_scroll_speed_offset(uint32_t object)
{
	uint32_t carry = 0;
	uint16_t d0 = 0, d1 = 0;
	uint32_t a1 = 0, a2 = 0;

	d0 = (io_read8(object + 0xCCu) >> 3) & 0x1Eu;
	a1 = io_read32(object + 0xDCu);
	mem_write32(a1 + 0x40u, object);
	a2 = data_0483b4_ADDRESS + d0;
	io_write16(object + 0x50u, mem_read16(a1 + 0x50u) + (int8_t)DATA8(a2));
	a2++;
	d0 = (uint16_t)(int8_t)DATA8(a2);
	d1 = (uint16_t)(mem_read16(a1 + 0x54u) + d0);
	carry = 0u;
	io_write16(object + 0x54u, d1);
	r50 = a2;
	r65 = d0;
	r67 = d1 & 0xFFu;
	return carry;
}

/* Looks up sprite data and flags from a table indexed by the boss's state, applies flip and priority,
   then spawns a boss group facing right. */
void spawn_boss_group_with_phase_data(uint32_t boss, uint32_t *p_sprite_data, uint32_t *p_sprite_flags, uint32_t *p_count_out, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint16_t flags = 0;
	uint32_t a2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	a2 = data_053e22_ADDRESS + ((io_read8(boss + 0xCCu) >> 2) & 0x3Cu);
	flags = DATA16(a2);
	a2 += 2u;
	set_sprite_flip_priority(flags, boss);
	*p_sprite_data = DATA16(a2);
	r65 = *p_sprite_data;
	spawn_boss_group_plain(boss, p_sprite_data, p_sprite_flags, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
	boss_group_spawn_facing_right(boss, p_sprite_data, p_count_out, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2, &carry);
	r50 = a2;
	*p_carry = carry;
}

/* Sets the sprite flip flag on the object and its sub-objects, and when the flag is set copies the
   priority byte from the scroll data. */
void set_sprite_flip_priority(uint16_t flags, uint32_t object)
{
	uint8_t d0 = 0;

	if ((flags & 0x8000u) != 0u)
	{
		io_write8(object + 0xBu, (uint8_t)flags);
		io_write8(object + 0x83u, io_read8(object + 0x83u) | 8u);
		io_write8(object + 0x103u, io_read8(object + 0x103u) | 8u);
		io_write8(object + 0x183u, io_read8(object + 0x183u) | 8u);
		io_write8(object + 0x203u, io_read8(object + 0x203u) | 8u);
		io_write8(object + 0x283u, io_read8(object + 0x283u) | 8u);
		d0 = io_read8(object + 0xE4u);
		io_write8(object + 0x86u, d0);
		io_write8(object + 0x106u, d0);
		io_write8(object + 0x186u, d0);
		io_write8(object + 0x206u, d0);
		io_write8(object + 0x286u, d0);
		io_write8(object + 6u, mem_read8(io_read32(object + 0xDCu) + 6u) >> 1);
		return;
	}
	io_write8(object + 0xBu, (uint8_t)flags);
	io_write8(object + 0x83u, io_read8(object + 0x83u) & ~8u);
	io_write8(object + 0x103u, io_read8(object + 0x103u) & ~8u);
	io_write8(object + 0x183u, io_read8(object + 0x183u) & ~8u);
	io_write8(object + 0x203u, io_read8(object + 0x203u) & ~8u);
	io_write8(object + 0x283u, io_read8(object + 0x283u) & ~8u);
	io_write8(object + 6u, io_read8(object + 0xE4u));
}

/* Checks whether the horse rider should spawn or dismount based on its state, then runs the resulting
   action through the state machine. */
void run_horse_rider_spawn_step(uint32_t sprite_flags, uint32_t object_slot, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_sprite_count, uint32_t *p_source_data_2, uint32_t *p_horse_rider, uint32_t *p_state)
{
	horse_rider_init_spawn_check(*p_horse_rider, &sprite_flags, p_sprite_index, p_sprite_attributes, p_sprite_data, p_sprite_count, p_source_data_2, &object_slot, p_state);
	run_horse_rider_action_step(object_slot, &sprite_flags, p_sprite_index, p_sprite_attributes, p_sprite_data, p_sprite_count, p_source_data_2, p_horse_rider, p_state);
}

/* Loads the horse rider's action byte from its state field and delegates to the common state machine
   runner to execute the step. */
void run_horse_rider_action_step(uint32_t object_slot, uint32_t *p_action_word, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_sprite_count, uint32_t *p_source_data_2, uint32_t *p_horse_rider, uint32_t *p_state)
{
	uint32_t carry = 0;
	uint32_t action_table = 0, ignored = 0, ignored_2 = 0;

	action_table = code_table_053e76_ADDRESS;
	*p_action_word = (*p_action_word & ~0xFFu) | io_read8(*p_horse_rider + 0x75u);
	run_object_action_dispatch(action_table, p_action_word, p_sprite_index, p_sprite_attributes, p_sprite_data, p_sprite_count, &ignored, p_source_data_2, p_horse_rider, &ignored_2, &object_slot, p_state, &carry);
}

/* Reads the horse rider's substate byte and dispatches to the matching sub-handler, passing through the
   sprite pointers and result flags. */
void dispatch_horse_rider_substate(uint32_t substate_index, uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_sprite_flags, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	substate_index = IN_PAGE(substate_index, io_read8(horse_rider + 0x75u));
	substate_index = LINKED(substate_index, substate_index & 0xFFu);
	substate_index = LINKED(substate_index, (uint16_t)(substate_index << 2));
	switch ((uint16_t)substate_index)
	{
	case 4:
		horse_rider_enter_next_state(substate_index, horse_rider, p_sprite_index, p_sprite_attributes, p_sprite_data, &sprite_flags, p_active_flag, p_source_data, p_source_data_2);
		break;
	case 0:
		clear_horse_rider_action_state();
		break;
	case 8:
		horse_rider_update_if_idle(horse_rider, &ignored, p_sprite_index, p_sprite_attributes, p_sprite_data, &sprite_flags, &ignored_2, p_active_flag, &ignored_3, p_source_data, p_source_data_2, &carry);
		break;
	case 12:
	case 16:
	case 40:
	case 44:
		horse_rider_face_and_spawn(horse_rider, p_sprite_index, p_sprite_attributes, p_sprite_data, &sprite_flags, p_active_flag, p_source_data, p_source_data_2);
		break;
	case 20:
		boss_increment_wave_and_spawn(horse_rider, &ignored, p_sprite_index, p_sprite_attributes, p_sprite_data, &sprite_flags, &ignored_2, p_active_flag, &ignored_3, p_source_data, p_source_data_2, &carry);
		break;
	case 24:
		horse_rider_spawn_group(horse_rider, &ignored, p_sprite_index, p_sprite_attributes, p_sprite_data, &sprite_flags, &ignored_2, p_active_flag, &ignored_3, p_source_data, p_source_data_2, &carry);
		break;
	case 28:
		skip_horse_rider_substate();
		break;
	case 32:
		horse_rider_transition_check(horse_rider, &ignored, p_sprite_index, p_sprite_attributes, p_sprite_data, &sprite_flags, &ignored_2, p_active_flag, &ignored_3, p_source_data, p_source_data_2, &carry);
		break;
	case 36:
		horse_rider_mount_rider(horse_rider, &ignored, p_sprite_index, p_sprite_attributes, p_sprite_data, &sprite_flags, &ignored_2, p_active_flag, &ignored_3, p_source_data, p_source_data_2, &carry);
		break;
	case 48:
		reset_sprite_frame_timers(horse_rider);
		break;
	case 52:
		decrement_sprite_frame_timer(horse_rider);
		break;
	case 56:
		set_sprite_frame_timer_short(horse_rider);
		break;
	case 60:
		boss_group_spawn_next(horse_rider, p_sprite_index, p_sprite_attributes, p_sprite_data, p_active_flag, p_source_data, p_source_data_2);
		break;
	case 64:
		start_object_delay(horse_rider);
		break;
	case 68:
		tick_rider_timer_countdown(horse_rider);
		break;
	case 72:
		set_player_default_state();
		break;
	}
	*p_sprite_flags = (*p_sprite_flags & 0xFFFF0000u) | (sprite_flags & 0xFFFFu);
}

/* Sets the active flag and calls the shared horse rider state update with the active flag set, entering
   the next substate. */
void horse_rider_enter_next_state(uint32_t substate_index, uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_sprite_flags, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	*p_active_flag = 1u;
	dispatch_horse_rider_action(horse_rider, &substate_index, p_sprite_index, p_sprite_attributes, p_sprite_data, &sprite_flags, &ignored, p_active_flag, &ignored_2, p_source_data, p_source_data_2, &carry);
	*p_sprite_flags = (*p_sprite_flags & 0xFFFF0000u) | (sprite_flags & 0xFFFFu);
}

/* Clears the active flag and calls the shared horse rider state update with the active flag cleared,
   then passes the carry result back to the caller. */
void horse_rider_clear_active_flag(uint32_t horse_rider, uint32_t *p_substate_index, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_carry_result, uint32_t *p_carry)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t carry = *p_carry;

	*p_active_flag = 0u;
	dispatch_horse_rider_action(horse_rider, p_substate_index, p_sprite_index, p_sprite_attributes, p_sprite_data, &sprite_flags, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_carry_result, &carry);
	*p_sprite_flags = (*p_sprite_flags & 0xFFFF0000u) | (sprite_flags & 0xFFFFu);
	*p_carry = carry;
}

/* Dispatches the horse rider's current action by looking up a phase-specific jump table, then delegates
   to the matching spawn or attack handler. */
void dispatch_horse_rider_action(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_source_data_3, uint32_t *p_carry_flag, uint32_t *p_carry)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t source_data = *p_source_data;
	uint32_t carry = *p_carry;
	uint32_t a1 = 0;
	uint32_t jump_target = 0;

	carry = 0u;
	if (io_read8(horse_rider + 0x17u) != 0u)
		clear_horse_rider_action_state();
	else
	{
		io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & 0xEFFFu);
		if ((io_read8(horse_rider + 0x23u) & 8u) != 0u)
			a1 = code_table_053f7a_ADDRESS;
		else if ((io_read8(horse_rider + 0x23u) & 0x10u) != 0u)
			a1 = code_table_053f9a_ADDRESS;
		else
			a1 = code_table_053f5a_ADDRESS;
		sprite_index = IN_PAGE(sprite_index, io_read8(horse_rider + 0xCCu));
		sprite_index = (sprite_index & ~0xFFu) | ((uint8_t)sprite_index >> 3);
		sprite_index = LINKED(sprite_index, sprite_index & 0x1Cu);
		jump_target = DATA32(a1 + (uint16_t)sprite_index);
		switch (jump_target)
		{
		case spawn_horse_rider_phase_ADDRESS:
			spawn_horse_rider_phase(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case spawn_horse_rider_facing_variant_ADDRESS:
			spawn_horse_rider_facing_variant(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case spawn_horse_rider_state_variant_ADDRESS:
			spawn_horse_rider_state_variant(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case spawn_horse_rider_set_ADDRESS:
			spawn_horse_rider_set(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case horse_rider_group_action_ADDRESS:
			horse_rider_group_action(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case horse_rider_sprite_action_ADDRESS:
			horse_rider_sprite_action(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case horse_rider_directional_action_ADDRESS:
			horse_rider_directional_action(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case horse_rider_ne_action_ADDRESS:
			horse_rider_ne_action(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case horse_rider_sw_action_ADDRESS:
			horse_rider_sw_action(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case horse_rider_md_action_ADDRESS:
			horse_rider_md_action(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case horse_rider_stand_phase_action_ADDRESS:
			horse_rider_stand_phase_action(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case horse_rider_walk_phase_action_ADDRESS:
			horse_rider_walk_phase_action(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case horse_rider_run_phase_action_ADDRESS:
			horse_rider_run_phase_action(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case horse_rider_attack_54_ADDRESS:
			horse_rider_attack_54(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case horse_rider_attack_58_ADDRESS:
			horse_rider_attack_58(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case horse_rider_attack_variant_a_ADDRESS:
			horse_rider_attack_variant_a(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case horse_rider_attack_variant_b_ADDRESS:
			horse_rider_attack_variant_b(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case horse_rider_attack_variant_c_ADDRESS:
			horse_rider_attack_variant_c(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		}
	}
	*p_sprite_index = sprite_index;
	*p_source_data = (*p_source_data & 0xFFFF0000u) | (source_data & 0xFFFFu);
	*p_carry = carry;
}

/* Sets the sprite flags for a horse rider phase and delegates to horse_rider_phase_action to spawn the
   mounted rider. */
void spawn_horse_rider_phase(uint32_t boss, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_spawn_offset, uint32_t *p_carry)
{
	uint32_t sprite_data = *p_sprite_data;
	uint32_t carry = *p_carry;
	uint32_t screen_base = 0;

	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x140Bu;
	screen_base = 0x660042u;
	r70 = 0x660042u;
	horse_rider_phase_action(screen_base, boss, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_sprite_count, &sprite_data, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_offset, &carry);
	*p_sprite_data = (*p_sprite_data & 0xFFFF0000u) | (sprite_data & 0xFFFFu);
	*p_carry = carry;
}

/* Reads the boss state and picks one of two horse rider facing variants before spawning through
   horse_rider_phase_action. */
void spawn_horse_rider_facing_variant(uint32_t boss, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_spawn_offset, uint32_t *p_carry)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t sprite_index = *p_sprite_index;
	uint32_t sprite_data = *p_sprite_data;
	uint32_t carry = *p_carry;
	uint32_t screen_base = 0;

	sprite_flags = (sprite_flags & ~0xFFFFu) | 0x180Fu;
	screen_base = 0x76004Fu;
	sprite_index = (sprite_index & ~0xFFFFu) | io_read16(boss + 0x22u);
	if ((sprite_index & 1u) == 0u)
	{
		r70 = 0x76004Fu;
		horse_rider_phase_action(screen_base, boss, &sprite_flags, &sprite_index, p_sprite_attributes, p_sprite_count, &sprite_data, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_offset, &carry);
	}
	else
	{
		sprite_flags = (sprite_flags & ~0xFFFFu) | 0x1910u;
		screen_base = 0x7D007Au;
		r70 = 0x7D007Au;
		horse_rider_phase_action(screen_base, boss, &sprite_flags, &sprite_index, p_sprite_attributes, p_sprite_count, &sprite_data, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_offset, &carry);
	}
	*p_sprite_flags = sprite_flags;
	*p_sprite_index = sprite_index;
	*p_sprite_data = (*p_sprite_data & 0xFFFF0000u) | (sprite_data & 0xFFFFu);
	*p_carry = carry;
}

/* Unused: Sets sprite flags and calls horse_rider_phase_action with a fixed spawn configuration. */
void unreached_053fe8(uint32_t sprite_flags, uint32_t sprite_index, uint32_t sprite_count, uint32_t object_slot, uint32_t boss, uint32_t spawn_offset)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, screen_base = 0;

	sprite_flags = (sprite_flags & ~0xFFFFu) | 0x160Du;
	screen_base = 0x6E0000u;
	r70 = 0x6E0000u;
	horse_rider_phase_action(screen_base, boss, &sprite_flags, &sprite_index, &ignored, &sprite_count, &ignored_2, &ignored_3, &object_slot, &ignored_4, &spawn_offset, &ignored_5, &carry);
}

/* Reads the boss state bit and selects one of two spawn configurations before calling
   horse_rider_phase_action. */
void spawn_horse_rider_state_variant(uint32_t boss, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_spawn_offset, uint32_t *p_carry)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t sprite_index = *p_sprite_index;
	uint32_t sprite_data = *p_sprite_data;
	uint32_t carry = *p_carry;
	uint32_t screen_base = 0;

	sprite_flags = (sprite_flags & ~0xFFFFu) | 0x160Du;
	screen_base = 0x6E0000u;
	sprite_index = (sprite_index & ~0xFFFFu) | io_read16(boss + 0x22u);
	if ((sprite_index & 1u) == 0u)
	{
		r70 = 0x6E0000u;
		horse_rider_phase_action(screen_base, boss, &sprite_flags, &sprite_index, p_sprite_attributes, p_sprite_count, &sprite_data, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_offset, &carry);
	}
	else
	{
		sprite_flags = (sprite_flags & ~0xFFFFu) | 0x7170u;
		screen_base = 0x1850182u;
		r70 = 0x1850182u;
		horse_rider_phase_action(screen_base, boss, &sprite_flags, &sprite_index, p_sprite_attributes, p_sprite_count, &sprite_data, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_offset, &carry);
	}
	*p_sprite_flags = sprite_flags;
	*p_sprite_index = sprite_index;
	*p_sprite_data = (*p_sprite_data & 0xFFFF0000u) | (sprite_data & 0xFFFFu);
	*p_carry = carry;
}

/* Sets the sprite flags for a horse rider set and spawns it through horse_rider_phase_action. */
void spawn_horse_rider_set(uint32_t boss, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_spawn_offset, uint32_t *p_carry)
{
	uint32_t sprite_data = *p_sprite_data;
	uint32_t carry = *p_carry;
	uint32_t screen_base = 0;

	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x150Cu;
	screen_base = 0x6A0047u;
	r70 = 0x6A0047u;
	horse_rider_phase_action(screen_base, boss, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_sprite_count, &sprite_data, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_offset, &carry);
	*p_sprite_data = (*p_sprite_data & 0xFFFF0000u) | (sprite_data & 0xFFFFu);
	*p_carry = carry;
}

/* Sets sprite flags from the rider's facing and calls horse_rider_phase_action to spawn or update a
   mounted boss group. */
void horse_rider_group_action(uint32_t horse_rider, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_facing_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_source_data_3, uint32_t *p_carry)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t sprite_attributes = *p_sprite_attributes;
	uint32_t source_data = *p_source_data;
	uint32_t carry = *p_carry;
	uint32_t screen_base = 0;

	sprite_flags = (sprite_flags & ~0xFFFFu) | 0x170Eu;
	screen_base = 0x72004Cu;
	sprite_attributes = (sprite_attributes & ~0xFFFFu) | io_read16(horse_rider + 0x22u);
	if ((sprite_attributes & 1u) == 0u)
	{
		r70 = 0x72004Cu;
		horse_rider_phase_action(screen_base, horse_rider, &sprite_flags, &sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, &carry);
	}
	else
	{
		sprite_flags = (sprite_flags & ~0xFFFFu) | 0x6D6Cu;
		screen_base = 0x1780175u;
		r70 = 0x1780175u;
		horse_rider_phase_action(screen_base, horse_rider, &sprite_flags, &sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, &carry);
	}
	*p_sprite_flags = sprite_flags;
	*p_sprite_attributes = sprite_attributes;
	*p_source_data = (*p_source_data & 0xFFFF0000u) | (source_data & 0xFFFFu);
	*p_carry = carry;
}

/* Checks the horse rider's facing flag, spawn flag, proximity threshold and row collisions, then either
   spawns and updates a boss group or falls through to spawn a mounted rider with a projectile. */
void horse_rider_phase_action(uint32_t screen_base, uint32_t horse_rider, uint32_t *p_spawn_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_facing_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t spawn_index = *p_spawn_index;
	uint32_t sprite_data = *p_sprite_data;
	uint8_t facing_flag = (uint8_t)*p_facing_flag;
	uint32_t spawn_offset = *p_spawn_offset;
	uint32_t carry = *p_carry;
	uint32_t a5 = 0, d0 = 0, d7 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0;

	if ((uint8_t)facing_flag != 0u)
	{
		stack = (screen_base & ~0xFFFFu) | (r70 & 0xFFFFu);
		horse_rider_load_sprites(horse_rider, &ignored_2, &sprite_data, &ignored_3, &ignored_4, p_source_data_2);
		d0 = stack;
		r65 = d0;
		boss_group_spawn_with_direction(horse_rider, &d0, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_source_data, &d7, p_object_slot, &a5, p_source_data_2, &carry);
		horse_rider_update(horse_rider, &d0, p_sprite_flags, p_sprite_attributes, p_sprite_count, &sprite_data, p_source_data, &d7, p_object_slot, &a5, p_source_data_2, &carry);
	}
	else if (io_read8(horse_rider + 0x2Eu) != 0u)
		select_sprite_index_and_spawn_boss_groups(horse_rider, &d0, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_source_data, &d7, p_object_slot, &a5, p_source_data_2, &carry);
	else
	{
		carry = check_object_below_threshold(horse_rider);
		if (carry)
		{
			stack = (screen_base & ~0xFFFFu) | (r70 & 0xFFFFu);
			horse_rider_load_sprites(horse_rider, &ignored_2, &sprite_data, &ignored_3, &ignored_4, p_source_data_2);
			d0 = stack;
			r65 = d0;
			boss_group_spawn_with_direction(horse_rider, &d0, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_source_data, &d7, p_object_slot, &a5, p_source_data_2, &carry);
			horse_rider_update(horse_rider, &d0, p_sprite_flags, p_sprite_attributes, p_sprite_count, &sprite_data, p_source_data, &d7, p_object_slot, &a5, p_source_data_2, &carry);
		}
		else
		{
			check_sprite_row_collisions(horse_rider, &spawn_offset, p_source_data_2, &carry);
			if (carry)
			{
				stack = (screen_base & ~0xFFFFu) | (r70 & 0xFFFFu);
				horse_rider_load_sprites(horse_rider, &ignored_2, &sprite_data, &ignored_3, &ignored_4, p_source_data_2);
				d0 = stack;
				r65 = d0;
				boss_group_spawn_with_direction(horse_rider, &d0, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_source_data, &d7, p_object_slot, &a5, p_source_data_2, &carry);
				horse_rider_update(horse_rider, &d0, p_sprite_flags, p_sprite_attributes, p_sprite_count, &sprite_data, p_source_data, &d7, p_object_slot, &a5, p_source_data_2, &carry);
			}
			else
			{
				stack_C = spawn_index;
				stack_8 = spawn_offset;
				stack = *p_source_data_2;
				horse_rider_spawn_mounted(horse_rider, p_sprite_flags, p_sprite_count, &sprite_data, p_source_data, &ignored);
				play_player_sounds_table(horse_rider);
				d0 = stack_C;
				io_write8(horse_rider + 0x75u, io_read8(horse_rider + 0x75u) + 1u);
				io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) | 0x200u);
				boss_spawn_followup_mirrored(horse_rider, &d0, p_sprite_flags, p_sprite_attributes, p_sprite_count, &d7, p_object_slot, &ignored);
				trigger_sprite_effect(horse_rider);
				a5 = stack_8;
				*p_source_data_2 = stack;
				spawn_boss_projectile_by_state(horse_rider, a5, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_source_data, p_source_data_2, &carry);
			}
		}
	}
	*p_spawn_index = d0;
	*p_sprite_data = (*p_sprite_data & 0xFFFF0000u) | (sprite_data & 0xFFFFu);
	*p_facing_flag = d7;
	*p_spawn_offset = a5;
	*p_carry = carry;
}

/* Sets sprite flags and calls horse_rider_phase_action_b to load sprites for a mounted rider. */
void horse_rider_sprite_action(uint32_t horse_rider, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_facing_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_source_data_3, uint32_t *p_carry)
{
	uint32_t source_data = *p_source_data;
	uint32_t carry = *p_carry;
	uint32_t screen_base = 0;

	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x4C43u;
	screen_base = 0x10A00FBu;
	r70 = 0x10A00FBu;
	horse_rider_phase_action_b(screen_base, horse_rider, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, &carry);
	*p_source_data = (*p_source_data & 0xFFFF0000u) | (source_data & 0xFFFFu);
	*p_carry = carry;
}

/* Sets sprite flags based on the rider's facing direction and calls horse_rider_phase_action_b to spawn
   a mounted rider. */
void horse_rider_directional_action(uint32_t horse_rider, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_facing_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_source_data_3, uint32_t *p_carry)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t sprite_attributes = *p_sprite_attributes;
	uint32_t source_data = *p_source_data;
	uint32_t carry = *p_carry;
	uint32_t d2 = 0, screen_base = 0;

	sprite_flags = (sprite_flags & ~0xFFFFu) | 0x5047u;
	d2 = 0x11A0107u;
	sprite_attributes = (sprite_attributes & ~0xFFFFu) | io_read16(horse_rider + 0x22u);
	if ((sprite_attributes & 1u) == 0u)
	{
		r70 = 0x11A0007u | (d2 & 0xFF00u);
		horse_rider_phase_action_b(d2, horse_rider, &sprite_flags, &sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, &carry);
	}
	else
	{
		sprite_flags = (sprite_flags & ~0xFFFFu) | 0x4239u;
		screen_base = 0xEC00ECu;
		r70 = 0xEC00ECu;
		horse_rider_phase_action_b(screen_base, horse_rider, &sprite_flags, &sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, &carry);
	}
	*p_sprite_flags = sprite_flags;
	*p_sprite_attributes = sprite_attributes;
	*p_source_data = (*p_source_data & 0xFFFF0000u) | (source_data & 0xFFFFu);
	*p_carry = carry;
}

/* Sets sprite flags and calls horse_rider_phase_action_b to load sprites for a northeast-facing mounted
   rider. */
void horse_rider_ne_action(uint32_t horse_rider, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_facing_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_source_data_3, uint32_t *p_carry)
{
	uint32_t source_data = *p_source_data;
	uint32_t carry = *p_carry;
	uint32_t screen_base = 0;

	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x4E45u;
	screen_base = 0x1120101u;
	r70 = 0x1120101u;
	horse_rider_phase_action_b(screen_base, horse_rider, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, &carry);
	*p_source_data = (*p_source_data & 0xFFFF0000u) | (source_data & 0xFFFFu);
	*p_carry = carry;
}
