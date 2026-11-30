/**
 *    Name:        game_27.c
 *    Description: the game's functions, part 27 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    30-11-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

void func_0510DA(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d3 = *p_d3;
	uint32_t d6 = *p_d6;
	uint32_t d7 = *p_d7;
	uint32_t a0 = *p_a0;
	uint32_t carry = *p_carry;
	bool L_051168 = false, L_051180 = false, L_0511A0 = false, L_0511D6 = false, L_05123C = false, L_051292 = false, L_051296 = false, L_0512AA = false, L_0512C4 = false;
	uint32_t d7_2 = 0;
	uint32_t stack = 0, stack_8 = 0;
	uint8_t t4 = 0, t7 = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t5 = 0, t6 = 0, t8 = 0, t9 = 0;

	io_write16(a0 + 0x76u, 0u);
	io_write8(a0 + 0xFEu, 0u);
	io_write16(a0 + 0xEAu, io_read16(a0 + 0x36u));
	io_write8(a0 + 0xC0u, io_read8(a0 + 0xC0u) & 0x7Fu);
	io_write16(a0 + 0x36u, io_read16(a0 + 0x36u) & 0xC000u);
	func_051594(&d0, p_d1, p_d2, &d3, p_d4, p_d5, &d6, &a0, p_a2, p_a3, p_a4, p_a5, p_a6);
	if (io_read8(a0 + 0x2Cu) != 4u)
	{
		if ((io_read8(a0 + 0x23u) & 8u) != 0u)
		{
			d6 = 0u;
			d7 = (d7 & ~0xFFFFu) | io_read16(a0 + 0xAEu);
			func_05A3CE(a0, &d3, p_d4, p_d5, &d6, &d7, &carry);
			io_write16(a0 + 0x36u, io_read16(a0 + 0x36u) | d3);
			L_0512C4 = true;
		}
		else if ((io_read8(a0 + 0x36u) & 0x10u) == 0u && io_read8(a0 + 0xFEu) == 0u)
		{
			d0 &= ~0xFFu;
			d6 = 0u;
			if ((io_read8(a0 + 0x23u) & 0x40u) == 0u)
			{
				d7 = (d7 & ~0xFFFFu) | io_read16(a0 + 0xAEu);
				func_05A022(a0, &d0, p_d1, p_d2, &d3, p_d4, p_d5, &d6, &d7, p_a2, p_a4, p_a5, p_a6, &carry);
				L_0511D6 = carry;
				if (!L_0511D6)
				{
					io_write16(a0 + 0x76u, d7);
					d7 = (d7 & ~0xFFFFu) | io_read16(a0 + 0xEAu);
					d7 = d7 & ~0xF7FFu;
					d3 = d3 & ~0x800u;
					d3 = d3 | (uint16_t)d7;
					d7 = (d7 & ~0xFFFFu) | io_read16(a0 + 0x22u);
					t1 = d0 & 0x4C02u;
					d0 = (d0 & ~0xFFFFu) | t1;
					if (t1 != 0u)
						L_051168 = true;
					else
					{
						d7 = (d7 & ~0xFFFFu) | io_read16(a0 + 0xEAu);
						d7 = d7 & ~0xFFF8u;
						d7 = (d7 & ~0xFFFFu) | (uint16_t)(d7 - 1u);
						L_051296 = (uint16_t)d7 < 2u;
						if (!L_051296)
							L_051168 = true;
					}
					if (!L_051296)
					{
						if (L_051168)
						{
							io_write16(a0 + 0x76u, 0u);
							io_write16(a0 + 0x36u, io_read16(a0 + 0x36u) | d3);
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
						d7 = (d7 & ~0xFFFFu) | 0xFFACu;
						func_05A022(a0, &d0, p_d1, p_d2, &d3, p_d4, p_d5, &d6, &d7, p_a2, p_a4, p_a5, p_a6, &carry);
						d7 &= ~0xFFFFu;
					}
					io_write16(a0 + 0x36u, io_read16(a0 + 0x36u) | d3);
					d3 = d3 & ~0xF8u;
					if ((uint8_t)d3 != 5u)
					{
						if ((uint8_t)d3 != 3u)
						{
							d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
							d0 = d0 & ~0xB7FDu;
							if ((uint16_t)d0 == 2u)
							{
								L_051292 = unk_104300 == 1u || (io_read8(a0 + 0xB6u) & 8u) != 0u || (d3 & 0x800u) == 0u;
								if (!L_051292)
								{
									L_0512AA = (d3 & 0x400u) != 0u;
									if (!L_0512AA)
									{
										io_write16(a0 + 0x76u, d7);
										L_0512AA = (unk_106119 & 0x10u) != 0u;
										if (!L_0512AA)
										{
											d6 = 0u;
											d7 = (d7 & ~0xFFFFu) | io_read16(a0 + 0xAEu);
											d7 = (d7 & ~0xFFFFu) | (uint16_t)(d7 - 8u);
											func_05A022(a0, &d0, p_d1, p_d2, &d3, p_d4, p_d5, &d6, &d7, p_a2, p_a4, p_a5, p_a6, &carry);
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
													d6 = (d6 & ~0xFFFFu) | unk_106032;
													d6 = (d6 & ~0xFFFFu) | (uint16_t)(d6 - 0x5F8u);
													L_051292 = (uint16_t)d6 < 0xB9u;
													if (!L_051292)
														L_05123C = true;
												}
												if (!L_051292)
												{
													if (L_05123C)
													{
														L_051292 = io_read8(a0 + 0x13u) == 0u;
														if (!L_051292)
														{
															io_write8(a0 + 0x32u, 6u);
															L_0512AA = (d3 & 0x400u) != 0u;
															if (!L_0512AA)
															{
																io_write8(a0 + 0x32u, 0u);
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
															L_051180 = io_read8(a0 + 0xE5u) != 0u;
															if (!L_051180)
															{
																d6 = 0u;
																d7 = (d7 & ~0xFFFFu) | io_read16(a0 + 0xAEu);
																d7 = (d7 & ~0xFFFFu) | (uint16_t)(d7 + 8u);
																func_05A022(a0, &d0, p_d1, p_d2, &d3, p_d4, p_d5, &d6, &d7, p_a2, p_a4, p_a5, p_a6, &carry);
																L_051180 = carry == 0u;
																if (!L_051180)
																{
																	d3 = d3 & ~0xF8u;
																	L_051180 = (uint8_t)d3 == 3u;
																	if (!L_051180)
																	{
																		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + 8u);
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
			if (!L_051296 && !L_051292 && !L_0512AA && !L_0512AA && !L_0512AA && !L_051296 && !L_051292 && !L_051292 && !L_0512AA && !L_051292 && !L_051292 && (io_read8(a0 + 0x31u) == 5u || unk_104300 != 4u))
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
															d7 = (d7 & ~0xFFFFu) | io_read16(a0 + 0x54u);
															d7 = (d7 & ~0xFFFFu) | (uint16_t)(d7 + io_read16(a0 + 0xAEu));
															t2 = d7;
															d7 = (d7 & ~0xFFFFu) | (uint16_t)(t2 - 8u);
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
																io_write8(a0 + 2u, io_read8(a0 + 2u) | 0x30u);
																d7 = (d7 & ~0xFFFFu) | (uint16_t)(0u - d7);
																io_write8(a0 + 0x24u, 0u);
																io_write8(a0 + 0xFu, 1u);
																if (io_read8(a0 + 0x13u) != 0u)
																	io_write8(a0 + 0xFu, 2u);
															}
														}
													}
												}
											}
											io_write16(a0 + 0x76u, d7);
										}
									}
									io_write8(a0 + 0x37u, io_read8(a0 + 0x37u) | 0x40u);
									d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
									t3 = d0 & 0x4C72u;
									d0 = (d0 & ~0xFFFFu) | t3;
									if (t3 == 0u)
										d7 = func_0519AC(d7, a0);
								}
							}
						}
					}
					L_0512C4 = io_read8(a0 + 0x24u) == 0u;
				}
			}
			if (L_0511A0)
			{
				func_0556F0(a0, &d0, p_d1, p_d2, p_d4, &d6, &d7, p_a2, p_a3, p_a5, p_a6, &carry);
				L_0512C4 = io_read8(a0 + 0x24u) == 0u;
			}
		}
		if (L_0512C4)
		{
			d3 = (d3 & ~0xFFFFu) | io_read16(a0 + 0x36u);
			d0 = 1u;
			if ((d3 & 0x100u) != 0u)
				d0 = (uint8_t)(d0 + 1u);
			io_write8(a0 + 0x38u, d0);
			if ((io_read8(a0 + 0x37u) & 0x40u) != 0u)
			{
				io_write8(a0 + 3u, io_read8(a0 + 3u) & 0xCFu);
				d0 = 0x20u;
				d6 = (d6 & ~0xFFu) | 0x10u;
				if ((d3 & 0x800u) != 0u)
				{
					d0 = 8u;
					d6 = (d6 & ~0xFFu) | 0x20u;
				}
				if ((io_read8(a0 + 3u) & 8u) == 0u && io_read8(a0 + 0x2Cu) != 4u)
				{
					io_write8(a0 + 6u, d0);
					io_write8(a0 + 0x83u, io_read8(a0 + 0x83u) & ~8u);
					io_write8(a0 + 0x103u, io_read8(a0 + 0x103u) & ~8u);
					io_write8(a0 + 0x183u, io_read8(a0 + 0x183u) & ~8u);
					io_write8(a0 + 0x203u, io_read8(a0 + 0x203u) & ~8u);
					io_write8(a0 + 0x283u, io_read8(a0 + 0x283u) & ~8u);
				}
				io_write8(a0 + 3u, io_read8(a0 + 3u) | d6);
			}
		}
	}
	d6 = (d6 & ~0xFFFFu) | io_read16(a0 + 0xB0u);
	func_051442(a0, &d0, p_d1, p_d2, &d3, p_d4, p_d5, &d6, &d7, p_a2, p_a4, p_a5, p_a6, &carry);
	if (carry)
	{
		t4 = d3 & 0xFu;
		d3 = (d3 & ~0xFFu) | t4;
		if (t4 != 0u || (unk_104300 != 4u && (d3 & 0x800u) != 0u))
		{
			func_051486(a0, &d0, p_d1, p_d2, &d3, p_d4, p_d5, &d6, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			if (carry)
				io_write8(a0 + 0x37u, io_read8(a0 + 0x37u) | 0x10u);
			else if ((uint8_t)d3 == 3u)
			{
				d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
				d0 = d0 & ~0xB7FDu;
				if ((uint16_t)d0 != 2u || (io_read8(a0 + 0xB6u) & 8u) != 0u)
					io_write8(a0 + 0x37u, io_read8(a0 + 0x37u) | 0x10u);
				else
				{
					t5 = d3 & 0x800u;
					d3 = (d3 & ~0xFFFFu) | t5;
					if (t5 == 0u)
						io_write8(a0 + 0x37u, io_read8(a0 + 0x37u) | 0x10u);
				}
			}
		}
		else
		{
			d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
			t6 = d0 & 0x402u;
			d0 = (d0 & ~0xFFFFu) | t6;
			if (t6 == 0u || (io_read8(a0 + 0x37u) & 0x40u) != 0u)
			{
				func_051486(a0, &d0, p_d1, p_d2, &d3, p_d4, p_d5, &d6, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
				if (carry)
					io_write8(a0 + 0x37u, io_read8(a0 + 0x37u) | 0x10u);
				else if ((uint8_t)d3 == 3u)
				{
					d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
					d0 = d0 & ~0xB7FDu;
					if ((uint16_t)d0 != 2u || (io_read8(a0 + 0xB6u) & 8u) != 0u)
						io_write8(a0 + 0x37u, io_read8(a0 + 0x37u) | 0x10u);
					else
					{
						t5 = d3 & 0x800u;
						d3 = (d3 & ~0xFFFFu) | t5;
						if (t5 == 0u)
							io_write8(a0 + 0x37u, io_read8(a0 + 0x37u) | 0x10u);
					}
				}
			}
			else
			{
				stack_8 = d3;
				stack = d7;
				d6 = (d6 & ~0xFFFFu) | io_read16(a0 + 0xB0u);
				d6 = (d6 & ~0xFFFFu) | (uint16_t)(d6 - 8u);
				d7_2 = io_read16(a0 + 0xAEu);
				d0 &= ~0xFFFFu;
				func_05A01C((uint8_t)d0, a0, p_d1, p_d2, &d3, p_d4, p_d5, &d6, &d7_2, p_a2, p_a4, p_a5, p_a6, &carry);
				d3 = stack_8;
				d7 = stack;
				if (carry || io_read16(a0 + 0x78u) == 0u || (int16_t)io_read16(a0 + 0x78u) < 0)
				{
					func_051486(a0, &d0, p_d1, p_d2, &d3, p_d4, p_d5, &d6, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
					if (carry)
						io_write8(a0 + 0x37u, io_read8(a0 + 0x37u) | 0x10u);
					else if ((uint8_t)d3 == 3u)
					{
						d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
						d0 = d0 & ~0xB7FDu;
						if ((uint16_t)d0 != 2u || (io_read8(a0 + 0xB6u) & 8u) != 0u)
							io_write8(a0 + 0x37u, io_read8(a0 + 0x37u) | 0x10u);
						else
						{
							t5 = d3 & 0x800u;
							d3 = (d3 & ~0xFFFFu) | t5;
							if (t5 == 0u)
								io_write8(a0 + 0x37u, io_read8(a0 + 0x37u) | 0x10u);
						}
					}
				}
				else
					io_write8(a0 + 0x37u, io_read8(a0 + 0x37u) | 0x10u);
			}
		}
	}
	d6 = (d6 & ~0xFFFFu) | io_read16(a0 + 0xB0u);
	d6 = (d6 & ~0xFFFFu) | (uint16_t)(0u - d6);
	func_051442(a0, &d0, p_d1, p_d2, &d3, p_d4, p_d5, &d6, &d7, p_a2, p_a4, p_a5, p_a6, &carry);
	if (carry)
	{
		t7 = d3 & 0xFu;
		d3 = (d3 & ~0xFFu) | t7;
		if (t7 != 0u || (unk_104300 != 4u && (d3 & 0x800u) != 0u))
		{
			func_05150E(a0, &d0, p_d1, p_d2, &d3, p_d4, p_d5, &d6, &d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			if (carry)
			{
				carry = 0u;
				io_write8(a0 + 0x37u, io_read8(a0 + 0x37u) | 0x20u);
			}
			else
			{
				carry = (uint8_t)d3 < 3u;
				if ((uint8_t)d3 == 3u)
				{
					d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
					d0 = d0 & ~0xB7FDu;
					if ((uint16_t)d0 != 2u || (io_read8(a0 + 0xB6u) & 8u) != 0u)
					{
						carry = 0u;
						io_write8(a0 + 0x37u, io_read8(a0 + 0x37u) | 0x20u);
					}
					else
					{
						t8 = d3 & 0x800u;
						carry = 0u;
						d3 = (d3 & ~0xFFFFu) | t8;
						if (t8 == 0u)
						{
							carry = 0u;
							io_write8(a0 + 0x37u, io_read8(a0 + 0x37u) | 0x20u);
						}
					}
				}
			}
		}
		else
		{
			d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
			t9 = d0 & 0x402u;
			d0 = (d0 & ~0xFFFFu) | t9;
			if (t9 == 0u || (io_read8(a0 + 0x37u) & 0x40u) != 0u)
			{
				func_05150E(a0, &d0, p_d1, p_d2, &d3, p_d4, p_d5, &d6, &d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
				if (carry)
				{
					carry = 0u;
					io_write8(a0 + 0x37u, io_read8(a0 + 0x37u) | 0x20u);
				}
				else
				{
					carry = (uint8_t)d3 < 3u;
					if ((uint8_t)d3 == 3u)
					{
						d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
						d0 = d0 & ~0xB7FDu;
						if ((uint16_t)d0 != 2u || (io_read8(a0 + 0xB6u) & 8u) != 0u)
						{
							carry = 0u;
							io_write8(a0 + 0x37u, io_read8(a0 + 0x37u) | 0x20u);
						}
						else
						{
							t8 = d3 & 0x800u;
							carry = 0u;
							d3 = (d3 & ~0xFFFFu) | t8;
							if (t8 == 0u)
							{
								carry = 0u;
								io_write8(a0 + 0x37u, io_read8(a0 + 0x37u) | 0x20u);
							}
						}
					}
				}
			}
			else
			{
				stack_8 = d3;
				stack = d7;
				d6 = (d6 & ~0xFFFFu) | io_read16(a0 + 0xB0u);
				d6 = (d6 & ~0xFFFFu) | (uint16_t)(d6 + 8u);
				d7_2 = io_read16(a0 + 0xAEu);
				d0 &= ~0xFFFFu;
				func_05A01C((uint8_t)d0, a0, p_d1, p_d2, &d3, p_d4, p_d5, &d6, &d7_2, p_a2, p_a4, p_a5, p_a6, &carry);
				d3 = stack_8;
				d7 = stack;
				if (carry || (int16_t)io_read16(a0 + 0x78u) >= 0)
				{
					func_05150E(a0, &d0, p_d1, p_d2, &d3, p_d4, p_d5, &d6, &d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
					if (carry)
					{
						carry = 0u;
						io_write8(a0 + 0x37u, io_read8(a0 + 0x37u) | 0x20u);
					}
					else
					{
						carry = (uint8_t)d3 < 3u;
						if ((uint8_t)d3 == 3u)
						{
							d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
							d0 = d0 & ~0xB7FDu;
							if ((uint16_t)d0 != 2u || (io_read8(a0 + 0xB6u) & 8u) != 0u)
							{
								carry = 0u;
								io_write8(a0 + 0x37u, io_read8(a0 + 0x37u) | 0x20u);
							}
							else
							{
								t8 = d3 & 0x800u;
								carry = 0u;
								d3 = (d3 & ~0xFFFFu) | t8;
								if (t8 == 0u)
								{
									carry = 0u;
									io_write8(a0 + 0x37u, io_read8(a0 + 0x37u) | 0x20u);
								}
							}
						}
					}
				}
				else
				{
					carry = 0u;
					io_write8(a0 + 0x37u, io_read8(a0 + 0x37u) | 0x20u);
				}
			}
		}
	}
	*p_d0 = d0;
	*p_d3 = d3;
	*p_d6 = d6;
	*p_d7 = d7;
	*p_a0 = a0;
	*p_carry = carry;
}

void func_051442(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint16_t d0 = (uint16_t)*p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d3 = *p_d3;
	uint32_t d6 = *p_d6;
	uint32_t d7 = *p_d7;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t stack = 0, stack_8 = 0;

	d7 = (d7 & ~0xFFFFu) | io_read16(a0 + 0xAEu);
	if ((io_read8(a0 + 0x23u) & 0x20u) != 0u)
		d7 = (d7 & ~0xFFFFu) | (uint16_t)(d7 + 0x2Cu);
	if (unk_105852 == 0u)
	{
		d0 = 0u;
		func_05A01C((uint8_t)d0, a0, &d1, p_d2, &d3, p_d4, p_d5, &d6, &d7, p_a2, p_a4, p_a5, p_a6, &carry);
	}
	else
	{
		stack_8 = d6;
		stack = d7;
		d7 = (uint16_t)(d7 + 1u);
		func_012660((uint16_t)d6, (uint16_t)d7, a0, &d1, &d3, p_d4, p_d5, p_a5, &carry);
		d6 = stack_8;
		d7 = stack;
		if (carry && (uint8_t)d3 == 3u)
		{
			d3 = d3 | 0x800u;
			carry = 0u;
			d7 &= ~0xFFFFu;
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		}
		else
		{
			d0 = 0u;
			func_05A01C((uint8_t)d0, a0, &d1, p_d2, &d3, p_d4, p_d5, &d6, &d7, p_a2, p_a4, p_a5, p_a6, &carry);
		}
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d3 = d3;
	*p_d6 = d6;
	*p_d7 = d7;
	*p_carry = carry;
}

void func_051486(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d3 = *p_d3;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t ignored = 0;

	if ((uint8_t)d3 != 6u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	else if ((io_read8(a0 + 0x23u) & 4u) != 0u || (io_read8(a0 + 0x22u) & 0x40u) != 0u || (io_read8(a0 + 0xBu) & 0x10u) != 0u || io_read8(a0 + 0x31u) == 4u)
	{
		d3 = (d3 & ~0xFFFFu) | 3u;
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	}
	else
	{
		d0 = (d0 & ~0xFFu) | io_read8(a0 + 0xC0u);
		d0 = d0 & ~0xFCu;
		if ((uint8_t)d0 == 0u || ((uint8_t)d0 == 1u && (int16_t)io_read16(a0 + 0x7Cu) < 0))
		{
			*p_d6 = (*p_d6 & ~0xFFFFu) | io_read16(a0 + 0xB0u);
			func_051574(a0, &d0, p_d1, p_d2, &d3, p_d4, p_d5, p_d6, &ignored, p_a2, p_a4, p_a5, p_a6, &carry);
			if (carry == 0u)
			{
				d3 = (d3 & ~0xFFFFu) | 3u;
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			}
			else
			{
				io_write8(a0 + 0xC0u, io_read8(a0 + 0xC0u) | 0x80u);
				if ((io_read8(a0 + 0x37u) & 0x40u) != 0u)
					func_0514EA(a0, &d0, p_d1, p_d2, &d3, p_d4, p_d6, &ignored, p_a3, p_a5, p_a6, &carry);
				else
				{
					carry = 0u;
					io_write8(a0 + 0xBu, 0u);
					func_0557E4(a0, &d0, p_d1, p_d2, &d3, p_d4, p_d6, &ignored, p_a2, p_a3, p_a5, p_a6, &carry);
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				}
			}
		}
		else
		{
			d3 = (d3 & ~0xFFFFu) | 3u;
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		}
	}
	*p_d0 = d0;
	*p_d3 = d3;
	*p_carry = carry;
}

void func_0514EA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t ignored = 0;

	if ((io_read8(a0 + 0x23u) & 0x20u) != 0u)
	{
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0xA0u);
		io_write16(a0 + 0x7Cu, 0u);
		func_0501E6(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, &ignored, p_a3, p_a5, p_a6);
	}
	*p_d3 = (*p_d3 & ~0xFFFFu) | 3u;
	carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_carry = carry;
}

void func_05150E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d3 = *p_d3;
	uint32_t d6 = *p_d6;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;

	if ((uint8_t)d3 != 6u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	else if ((io_read8(a0 + 0x23u) & 4u) != 0u || (io_read8(a0 + 0x22u) & 0x40u) != 0u || (io_read8(a0 + 0xBu) & 0x10u) == 0u || io_read8(a0 + 0x31u) == 4u)
	{
		d3 = (d3 & ~0xFFFFu) | 3u;
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	}
	else
	{
		d0 = (d0 & ~0xFFu) | io_read8(a0 + 0xC0u);
		d0 = d0 & ~0xFCu;
		if ((uint8_t)d0 == 0u || ((uint8_t)d0 == 1u && (int16_t)io_read16(a0 + 0x7Cu) < 0))
		{
			d6 = (d6 & ~0xFFFFu) | io_read16(a0 + 0xB0u);
			d6 = (d6 & ~0xFFFFu) | (uint16_t)(0u - d6);
			func_051574(a0, &d0, p_d1, p_d2, &d3, p_d4, p_d5, &d6, p_d7, p_a2, p_a4, p_a5, p_a6, &carry);
			if (carry == 0u)
			{
				d3 = (d3 & ~0xFFFFu) | 3u;
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			}
			else
			{
				io_write8(a0 + 0xC0u, io_read8(a0 + 0xC0u) | 0x80u);
				if ((io_read8(a0 + 0x37u) & 0x40u) != 0u)
					func_0514EA(a0, &d0, p_d1, p_d2, &d3, p_d4, &d6, p_d7, p_a3, p_a5, p_a6, &carry);
				else
				{
					carry = 0u;
					io_write8(a0 + 0xBu, 0x10u);
					func_0557E4(a0, &d0, p_d1, p_d2, &d3, p_d4, &d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				}
			}
		}
		else
		{
			d3 = (d3 & ~0xFFFFu) | 3u;
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		}
	}
	*p_d0 = d0;
	*p_d3 = d3;
	*p_d6 = d6;
	*p_carry = carry;
}

void func_051574(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d6 = *p_d6;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t d0 = 0;
	uint32_t d1 = 0, d7 = 0;

	d7 = (uint16_t)(io_read16(a0 + 0xAEu) + 0x30u);
	d0 = 0u;
	func_05A01C((uint8_t)d0, a0, &d1, p_d2, p_d3, p_d4, p_d5, &d6, &d7, p_a2, p_a4, p_a5, p_a6, &carry);
	if (carry)
	{
		carry = (uint8_t)*p_d3 < 6u;
		if ((uint8_t)*p_d3 != 6u)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		else
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
	*p_carry = carry;
}

void func_051594(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t carry = 0;
	uint16_t d7 = 0;
	uint16_t t1 = 0, t2 = 0;

	*p_d6 = (*p_d6 & ~0xFFFFu) | io_read16(*p_a0 + 0x22u);
	t1 = *p_d6 & 0x6802u;
	*p_d6 = (*p_d6 & ~0xFFFFu) | t1;
	if (t1 != 0u)
	{
		t2 = *p_d6 & 0x2000u;
		*p_d6 = (*p_d6 & ~0xFFFFu) | t2;
		if (t2 == 0u && (int16_t)io_read16(*p_a0 + 0x7Cu) >= 0)
		{
			io_write8(*p_a0 + 0x23u, io_read8(*p_a0 + 0x23u) & 0xBFu);
			return;
		}
	}
	*p_d6 = 0u;
	if ((io_read8(*p_a0 + 0x23u) & 8u) != 0u)
		*p_d6 = 0x1Cu;
	d7 = io_read16(*p_a0 + 0xAEu);
	if (io_read8(*p_a0 + 0x6Du) != 0u)
	{
		func_0518A4(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a2, p_a3, p_a5, p_a6);
		return;
	}
	func_012660((uint16_t)*p_d6, d7, *p_a0, p_d1, p_d3, p_d4, p_d5, p_a5, &carry);
	if (carry == 0u)
	{
		io_write8(*p_a0 + 0x23u, io_read8(*p_a0 + 0x23u) & 0xBFu);
		return;
	}
	*p_d3 = LINKED(*p_d3, *p_d3 & 0xFu);
	*p_d3 = LINKED(*p_d3, (uint16_t)(*p_d3 << 2));
	switch ((uint16_t)*p_d3)
	{
	case 60:
		func_050986(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a2, p_a3, p_a4, p_a5, p_a6);
		return;
	case 12:
		*p_d0 = func_051624(*p_d0, (uint16_t)*p_d5, *p_a0, *p_a5);
		return;
	case 24:
		func_05163C(*p_a0, *p_a5, p_d0, p_a6);
		return;
	case 0:
	case 4:
	case 8:
	case 16:
	case 20:
	case 28:
		func_051696();
		return;
	case 32:
		func_0516D8((uint16_t)*p_d5, *p_a0, *p_a5);
		return;
	case 36:
		func_0516F8(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a3, p_a5, p_a6);
		return;
	case 40:
		*p_d0 = func_05179A(*p_d0, (uint16_t)*p_d5, *p_a0, *p_a5);
		return;
	case 44:
		func_0517CE((uint16_t)*p_d5, *p_a0, *p_a5);
		return;
	case 48:
		func_051804((uint16_t)*p_d5, *p_a0, *p_a5);
		return;
	case 52:
		func_051850(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a2, p_a3, p_a5, p_a6);
		return;
	case 56:
		func_05191C(*p_a0);
		return;
	}
}

uint32_t func_051624(uint32_t d0, uint16_t d5, uint32_t a0, uint32_t a5)
{
	if (unk_104300 != 5u || (unk_104302 & 0x80u) == 0u)
	{
		func_051696();
		return d0;
	}
	return func_05179A(d0, d5, a0, a5);
}

void func_05163C(uint32_t a0, uint32_t a5, uint32_t *p_d0, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t zero = 0;
	uint8_t d7 = 0;

	if (io_read8(a0 + 0x31u) >= 4u || (io_read8(a0 + 0x22u) & 0x80u) != 0u || (io_read8(a0 + 0x60u) & 0x80u) == 0u)
		io_write8(a0 + 0x23u, io_read8(a0 + 0x23u) & 0xBFu);
	else
	{
		func_0516A0(a0, a5, &d0, &zero);
		if (zero == 0u || (io_read8(a0 + 0xEBu) & 0x40u) == 0u)
			io_write8(a0 + 0x23u, io_read8(a0 + 0x23u) & 0xBFu);
		else
		{
			if (io_read8(a5 + 0x20u) != 0xC1u && io_read8(a5 + 0x20u) != 0xC0u)
			{
				io_write8(a5 + 0x60u, io_read8(a5 + 0x60u) & 0xEFu);
				io_write8(a5 + 0x31u, 0xFFu);
			}
			d0 = func_05573C(d0, a0);
			io_write8(a0 + 0x13u, 0u);
			d7 = 0x1Eu;
			*p_a6 = func_00B18C(d7, *p_a6);
			io_write8(a0 + 0x37u, io_read8(a0 + 0x37u) | 0x40u);
			func_051696();
		}
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
}

void func_051696(void)
{
}

void func_0516A0(uint32_t a0, uint32_t a5, uint32_t *p_d0, uint32_t *p_zero)
{
	uint16_t d0 = (uint16_t)*p_d0;
	uint32_t zero = *p_zero;
	uint32_t negative = 0, overflow = 0, carry = 0, extend = 0;

	if (unk_104300 != 5u)
		zero = (io_read8(a0 + 0xBu) & 0x10u) == 0u;
	else if ((io_read8(a0 + 0xBu) & 0x10u) != 0u)
	{
		d0 = io_read16(a0 + 0x50u);
		if (io_read16(a5 + 0x50u) <= d0)
		{
			zero = 1u;
			d0 &= ~0xFFu;
		}
		else
			zero = ((((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFBu) >> 2) & 1u;
	}
	else
	{
		d0 = io_read16(a0 + 0x50u);
		if (io_read16(a5 + 0x50u) <= d0)
			zero = ((((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFBu) >> 2) & 1u;
		else
		{
			zero = 1u;
			d0 &= ~0xFFu;
		}
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_zero = zero;
}

void func_0516D8(uint16_t d5, uint32_t a0, uint32_t a5)
{
	if ((io_read8(a0 + 0x23u) & 0x40u) == 0u)
		io_write8(a0 + 0x12u, 0u);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + d5);
	io_write16(a0 + 0x56u, 0u);
	io_write8(a0 + 0x23u, io_read8(a0 + 0x23u) | 0x40u);
	io_write32(a0 + 0xDCu, a5);
	io_write8(a0 + 0x37u, io_read8(a0 + 0x37u) | 0x40u);
	func_051696();
}

void func_0516F8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t a5 = *p_a5;
	uint32_t carry = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint16_t t1 = 0;

	if (io_read8(a0 + 0x31u) == 3u)
	{
		d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
		t1 = d0 & 0xCC76u;
		d0 = (d0 & ~0xFFFFu) | t1;
		if (t1 == 0u && io_read8(a0 + 0x13u) == 0u && io_read8(a0 + 0x2Eu) == 0u && (io_read8(a0 + 0x22u) & 2u) == 0u)
		{
			carry = func_054C78(a0);
			io_write32(a0 + 0xC4u, a5);
			io_write8(a5 + 2u, io_read8(a5 + 2u) & 0x7Fu);
			io_write8(a5 + 0x82u, io_read8(a5 + 0x82u) & 0x7Fu);
			io_write8(a5 + 0x60u, io_read8(a5 + 0x60u) & 0xEFu);
			io_write8(a0 + 0x32u, 6u);
			count = 0x21u;
			func_0554D4(a0, &count, p_d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_a6);
			func_055526(a0, &d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored_2, p_a3, &a5, p_a6, &carry);
			func_053D2A(a0, &d0, &carry);
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - 0x14u);
			io_write16(a0 + 0xAEu, io_read16(a0 + 0xAEu) + 0x14u);
			io_write16(a0 + 0x64u, 8u);
			io_write16(a0 + 0x66u, 0xCu);
			io_write16(a0 + 0x68u, 0u);
			io_write16(a0 + 0x6Au, 0u);
			io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x8000u);
			io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0x9278u);
			io_write8(a0 + 0x35u, 0x10u);
			func_01CCD6(a0);
		}
	}
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_a5 = a5;
}

uint32_t func_05179A(uint32_t d0, uint16_t d5, uint32_t a0, uint32_t a5)
{
	uint16_t t1 = 0, t2 = 0;

	if ((io_read8(a0 + 0x36u) & 0x10u) != 0u)
	{
		func_051822(d5, a0, a5);
		return d0;
	}
	if (io_read16(a5 + 0x78u) == 0u)
	{
		d0 = (d0 & ~0xFFFFu) | io_read16(a5 + 0x50u);
		t1 = io_read16(a0 + 0x50u);
		t2 = d0;
		d0 = (d0 & ~0xFFFFu) | (uint16_t)(t2 - t1);
		if (t1 <= t2 && (uint16_t)d0 >= 0x2Au)
		{
			io_write16(a0 + 0x36u, io_read16(a0 + 0x36u) | 0x40u);
			io_write8(a0 + 0xFEu, 1u);
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + d5);
			io_write16(a0 + 0x56u, 0u);
			io_write32(a0 + 0xDCu, a5);
			io_write8(a0 + 3u, io_read8(a0 + 3u) & 0xCFu);
			io_write8(a0 + 3u, io_read8(a0 + 3u) | 0x10u);
			io_write8(a0 + 6u, 0x20u);
			return d0;
		}
	}
	io_write8(a5 + 0x35u, io_read8(a5 + 0x35u) + 1u);
	func_051822(d5, a0, a5);
	return d0;
}

void func_0517CE(uint16_t d5, uint32_t a0, uint32_t a5)
{
	if (unk_104300 != 3u || (io_read8(a0 + 0x22u) & 0x40u) == 0u)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + d5);
		io_write16(a0 + 0x56u, 0u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - 4u);
		io_write32(a0 + 0xDCu, a5);
		io_write16(a0 + 0x36u, io_read16(a0 + 0x36u) | 0x1840u);
		io_write8(a0 + 3u, io_read8(a0 + 3u) & 0xCFu);
		io_write8(a0 + 3u, io_read8(a0 + 3u) | 0x20u);
	}
}

void func_051804(uint16_t d5, uint32_t a0, uint32_t a5)
{
	if (unk_104300 == 5u || (io_read8(a0 + 0x22u) & 4u) == 0u || io_read8(a0 + 0x13u) == 0u || io_read16(a5 + 0x78u) == 0u)
	{
		func_051822(d5, a0, a5);
		return;
	}
	io_write8(a0 + 6u, 0x40u);
}

void func_051822(uint16_t d5, uint32_t a0, uint32_t a5)
{
	io_write16(a0 + 0x36u, io_read16(a0 + 0x36u) | 0x1040u);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + d5);
	io_write16(a0 + 0x56u, 0u);
	io_write32(a0 + 0xDCu, a5);
	io_write8(a0 + 3u, io_read8(a0 + 3u) & 0xCFu);
	io_write8(a0 + 3u, io_read8(a0 + 3u) | 0x10u);
	io_write8(a0 + 6u, 0x20u);
}

void func_051850(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t a5 = *p_a5;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint16_t t1 = 0;

	if (io_read8(a0 + 0x31u) == 3u)
	{
		if (unk_104300 == 3u)
		{
			if ((io_read8(a0 + 0xEBu) & 0x40u) != 0u)
			{
				io_write32(a0 + 0xDCu, a5);
				io_write8(a5 + 0x60u, 0u);
				io_write8(a0 + 0x60u, 0u);
				io_write8(a0 + 0x6Cu, 0u);
				io_write8(a5 + 0x42u, 1u);
				io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x8000u);
				io_write8(a0 + 0x35u, 0x36u);
				io_write8(a0 + 0x31u, 5u);
				func_01CCD6(a0);
				carry = func_054C78(a0);
				func_053D2A(a0, &ignored, &carry);
				func_0501E6(a0, &d0, &d1, &d2, p_d3, p_d4, p_count_3, &ignored_2, &ignored_3, p_a3, &a5, p_a6);
			}
		}
		else
		{
			d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
			t1 = d0 & 0x4C76u;
			d0 = (d0 & ~0xFFFFu) | t1;
			if (t1 == 0u)
			{
				d1 = (d1 & ~0xFFu) | io_read8(a0 + 0x70u);
				d1 = d1 & ~0xF0u;
				if ((uint8_t)d1 == 4u)
				{
					io_write16(a0 + 0x7Au, 0u);
					io_write16(a0 + 0x78u, 0u);
					io_write16(a0 + 0x7Eu, 0u);
					io_write16(a0 + 0x7Cu, 0u);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x8000u);
					io_write8(a0 + 0x6Du, 1u);
					io_write32(a0 + 0xDCu, a5);
					io_write8(a5 + 0x60u, 0u);
					io_write8(a0 + 0x60u, 0u);
					io_write8(a0 + 0x6Cu, 0u);
					io_write8(a5 + 0x42u, 1u);
					func_0518A4(a0, &d0, &d1, &d2, p_d3, p_d4, p_count_3, p_a2, p_a3, &a5, p_a6);
				}
			}
		}
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_a5 = a5;
}

void func_0518A4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t ignored = 0;

	d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
	d0 = d0 & ~0xEDFFu;
	if ((uint16_t)d0 != 0x200u)
	{
		if (io_read8(a0 + 0x2Eu) != 0u)
			func_054A28(a0, &d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored, p_a2, p_a3, p_a5, p_a6, &carry);
		else
		{
			io_write8(a0 + 0x6Du, 0u);
			io_write8(a0 + 0x35u, 0u);
			io_write8(a0 + 0x31u, 5u);
			carry = func_054C78(a0);
		}
	}
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_05191C(uint32_t a0)
{
	io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) - 4u);
	io_write16(a0 + 0x36u, io_read16(a0 + 0x36u) | 0x2000u);
}

uint32_t func_0519AC(uint32_t d7, uint32_t a0)
{
	d7 = (d7 & ~0xFFFFu) | io_read16(a0 + 0x76u);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + d7);
	io_write16(a0 + 0x56u, 0u);
	return d7;
}

void func_0519BA(uint32_t a0)
{
	uint8_t t1 = 0;

	if (io_read8(a0 + 0x39u) != 0u)
	{
		t1 = io_read8(a0 + 0x39u);
		io_write8(a0 + 0x39u, t1 - 1u);
		if (t1 != 1u)
			return;
		func_0519C6(a0);
		return;
	}
	if (io_read8(a0 + 0x31u) == 4u)
		return;
	if ((io_read8(a0 + 3u) & 0x80u) != 0u)
	{
		func_0519C6(a0);
		return;
	}
}

void func_0519C6(uint32_t a0)
{
	io_write8(a0 + 0x39u, 0u);
	io_write8(a0 + 3u, io_read8(a0 + 3u) & 0x7Fu);
	io_write8(a0 + 0x83u, io_read8(a0 + 0x83u) & 0x7Fu);
	io_write8(a0 + 0x103u, io_read8(a0 + 0x103u) & 0x7Fu);
	io_write8(a0 + 0x183u, io_read8(a0 + 0x183u) & 0x7Fu);
	io_write8(a0 + 0x203u, io_read8(a0 + 0x203u) & 0x7Fu);
	io_write8(a0 + 0x283u, io_read8(a0 + 0x283u) & 0x7Fu);
	if (io_read8(a0 + 0x6Cu) != 0u)
		io_write8(a0 + 0x60u, 0xC0u);
}

void func_051A0E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t d0_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint16_t t1 = 0, t2 = 0;

	if (io_read8(a0 + 0xFAu) != 0u)
	{
		if (io_read8(a0 + 0xFAu) == 1u)
		{
			io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x8000u);
			io_write8(a0 + 0x60u, 0u);
			io_write8(a0 + 0x6Cu, 0u);
			io_write8(a0 + 0x13u, 0u);
			d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
			t1 = d0 & 0x4C06u;
			d0 = (d0 & ~0xFFFFu) | t1;
			if (t1 == 0u)
			{
				if (io_read8(a0 + 0x2Cu) == 4u)
				{
					io_write8(a0 + 6u, io_read8(a0 + 0xE4u));
					io_write8(a0 + 0x83u, io_read8(a0 + 0x83u) & ~8u);
					io_write8(a0 + 0x103u, io_read8(a0 + 0x103u) & ~8u);
					io_write8(a0 + 0x183u, io_read8(a0 + 0x183u) & ~8u);
					io_write8(a0 + 0x203u, io_read8(a0 + 0x203u) & ~8u);
					io_write8(a0 + 0x283u, io_read8(a0 + 0x283u) & ~8u);
				}
				if ((io_read8(a0 + 0x23u) & 1u) != 0u)
					func_053D2A(a0, &d0, &carry);
				if ((io_read8(a0 + 3u) & 0x20u) != 0u)
					func_054CDC(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a2, &ignored_4, p_a5, p_a6, &carry);
				else
				{
					io_write8(a0 + 0x31u, 5u);
					io_write8(a0 + 0x35u, 0x43u);
					d0_2 = 0xAu;
					func_055216(a0, &d0_2, &d1, &d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
					d0 = 9u;
					func_05524C(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a2, &ignored_4, p_a5, p_a6, &carry);
					io_write16(a0 + 0x78u, 0x200u);
					io_write8(a0 + 0xBu, 0u);
					io_write8(a0 + 0x26u, 0x40u);
					io_write8(a0 + 0xCCu, 0x40u);
					carry = func_054C78(a0);
					io_write8(a0 + 2u, io_read8(a0 + 2u) | 2u);
				}
			}
		}
		else
		{
			io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x8000u);
			io_write8(a0 + 0x60u, 0u);
			io_write8(a0 + 0x6Cu, 0u);
			io_write8(a0 + 0x13u, 0u);
			d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
			t2 = d0 & 0x6C06u;
			d0 = (d0 & ~0xFFFFu) | t2;
			if (t2 == 0u)
			{
				if (io_read8(a0 + 0x2Cu) == 4u)
				{
					io_write8(a0 + 6u, io_read8(a0 + 0xE4u));
					io_write8(a0 + 0x83u, io_read8(a0 + 0x83u) & ~8u);
					io_write8(a0 + 0x103u, io_read8(a0 + 0x103u) & ~8u);
					io_write8(a0 + 0x183u, io_read8(a0 + 0x183u) & ~8u);
					io_write8(a0 + 0x203u, io_read8(a0 + 0x203u) & ~8u);
					io_write8(a0 + 0x283u, io_read8(a0 + 0x283u) & ~8u);
				}
				if ((io_read8(a0 + 0x23u) & 1u) != 0u)
					func_053D2A(a0, &d0, &carry);
				if ((io_read8(a0 + 3u) & 0x20u) != 0u)
					func_054CDC(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a2, &ignored_4, p_a5, p_a6, &carry);
				else
				{
					io_write8(a0 + 0x31u, 5u);
					d0 = (d0 & ~0xFFu) | 0x4Fu;
					d1 = (d1 & ~0xFFFFu) | 0xFE00u;
					d2 = (d2 & ~0xFFu) | 0x10u;
					if (io_read16(a0 + 0x54u) < 0x50u)
					{
						io_write8(a0 + 0xBu, d2);
						io_write8(a0 + 0x35u, d0);
						io_write16(a0 + 0x78u, d1);
						d0_2 = 0xAu;
						func_055216(a0, &d0_2, &d1, &d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
						d0 = 9u;
						func_05524C(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a2, &ignored_4, p_a5, p_a6, &carry);
						carry = func_054C78(a0);
					}
					else
					{
						d0 = (d0 & ~0xFFu) | (uint8_t)(d0 + 1u);
						d1 = (d1 & ~0xFFFFu) | (uint16_t)(0u - d1);
						d2 &= ~0xFFu;
						if (io_read16(a0 + 0x54u) < 0x90u)
						{
							io_write8(a0 + 0xBu, d2);
							io_write8(a0 + 0x35u, d0);
							io_write16(a0 + 0x78u, d1);
							d0_2 = 0xAu;
							func_055216(a0, &d0_2, &d1, &d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
							d0 = 9u;
							func_05524C(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a2, &ignored_4, p_a5, p_a6, &carry);
							carry = func_054C78(a0);
						}
						else
						{
							io_write8(a0 + 0x35u, 0x54u);
							carry = func_054C78(a0);
						}
					}
				}
			}
		}
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d2 = d2;
}

void func_051B7E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t carry = 0;
	uint32_t ignored = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0;

	if ((unk_106119 & 0x20u) != 0u)
	{
		d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
		t1 = d0 & 0x5E7Eu;
		d0 = (d0 & ~0xFFFFu) | t1;
		if (t1 == 0u)
		{
			io_write8(a0 + 0x60u, 0u);
			io_write8(a0 + 0x6Cu, 0u);
			io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x8000u);
			io_write8(a0 + 0x13u, 0u);
			if (io_read8(a0 + 0x2Eu) != 0u)
				func_051C2A(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a5, p_a6);
			else if ((io_read8(a0 + 3u) & 0x20u) != 0u)
				func_054CDC(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, &ignored, p_a5, p_a6, &carry);
			else
			{
				io_write8(a0 + 0x31u, 5u);
				io_write8(a0 + 0x6Cu, 0u);
				io_write8(a0 + 0x35u, 0x57u);
			}
		}
	}
	else if ((unk_104302 & 0x80u) != 0u)
	{
		io_write8(a0 + 0x60u, 0u);
		io_write8(a0 + 0x6Cu, 0u);
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x8000u);
		d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
		d1 = (d1 & ~0xFFFFu) | (uint16_t)d0;
		t2 = d1 & 0x402u;
		d1 = (d1 & ~0xFFFFu) | t2;
		if (t2 != 0u)
		{
			d1 = (d1 & ~0xFFu) | 0x10u;
			if ((int16_t)io_read16(a0 + 0x78u) < 0)
				io_write8(a0 + 0xBu, d1);
			else if (io_read16(a0 + 0x78u) != 0u)
			{
				d1 &= ~0xFFu;
				io_write8(a0 + 0xBu, d1);
			}
			if (unk_104300 == 5u && io_read16(a0 + 0x78u) == 0u)
				io_write8(a0 + 0xBu, 0u);
		}
		t3 = d0 & 0x5E7Eu;
		d0 = (d0 & ~0xFFFFu) | t3;
		if (t3 == 0u)
			func_051BF0(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a5, p_a6);
	}
	else if ((unk_1060AD & 1u) != 0u)
	{
		if (unk_104318 == 0u)
			io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0x7FFFu);
		else
		{
			io_write8(a0 + 0x60u, 0u);
			io_write8(a0 + 0x6Cu, 0u);
			io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x8000u);
			d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
			d1 = (d1 & ~0xFFFFu) | (uint16_t)d0;
			t2 = d1 & 0x402u;
			d1 = (d1 & ~0xFFFFu) | t2;
			if (t2 != 0u)
			{
				d1 = (d1 & ~0xFFu) | 0x10u;
				if ((int16_t)io_read16(a0 + 0x78u) < 0)
					io_write8(a0 + 0xBu, d1);
				else if (io_read16(a0 + 0x78u) != 0u)
				{
					d1 &= ~0xFFu;
					io_write8(a0 + 0xBu, d1);
				}
				if (unk_104300 == 5u && io_read16(a0 + 0x78u) == 0u)
					io_write8(a0 + 0xBu, 0u);
			}
			t3 = d0 & 0x5E7Eu;
			d0 = (d0 & ~0xFFFFu) | t3;
			if (t3 == 0u)
				func_051BF0(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a5, p_a6);
		}
	}
	*p_d0 = d0;
	*p_d1 = d1;
}

void func_051BF0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;

	io_write8(a0 + 0x13u, 0u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x8000u);
	if (io_read8(a0 + 0x2Eu) != 0u)
		func_051C2A(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a5, p_a6);
	else if ((io_read8(a0 + 0x36u) & 4u) == 0u || (io_read8(a0 + 3u) & 0x20u) == 0u)
	{
		io_write8(a0 + 0x31u, 5u);
		io_write8(a0 + 0x6Cu, 0u);
		io_write8(a0 + 0x35u, 0x2Du);
	}
	else
		func_054CDC(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, &ignored, p_a5, p_a6, &carry);
}

void func_051C2A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t ignored = 0;

	func_054A28(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a2, &ignored, p_a5, p_a6, &carry);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_051E42(uint32_t a0)
{
	io_write16(a0 + 0x54u, mem_read16(TABLE32(data_067a76, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104300 << 2)) + (uint16_t)((io_read8(a0 + 0x20u) & 3u) << 1)));
}

void func_051E68(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint8_t d7 = 0;
	uint32_t a1 = 0;

	if ((uint8_t)d0 == 0u)
	{
		a1 = io_read32(a0 + 0xE6u);
		mem_write8(a1, mem_read8(a1) + 1u);
		d7 = 0x6Eu;
		*p_a6 = func_00B18C(d7, *p_a6);
		return;
	}
	d0 = (d0 & ~0xFFu) | (uint8_t)(d0 - 1u);
	func_051E70(a0, &d0, p_d1, &d2, p_d3, p_d4, p_d5, p_d6, p_a3, p_a4, p_a5, p_a6);
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_051E70(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t d6 = *p_d6;
	uint32_t a6 = *p_a6;
	uint32_t carry = 0, extend = 0;
	uint8_t d7 = 0;
	uint32_t a1 = 0, ignored = 0;
	uint32_t stack = 0;
	uint16_t t1 = 0;

	io_write8(a0 + 0x6Fu, 0u);
	if ((uint8_t)d0 < 2u)
	{
		stack = d0;
		func_04F8BE(a0);
		d7 = 0x5Du;
		a6 = func_00B18C(d7, a6);
		d0 = stack;
		d6 = (d6 & ~0xFFu) | 6u;
		if ((uint8_t)d0 != 0u)
			d6 = (d6 & ~0xFFu) | 0xAu;
		d0 = (d0 & ~0xFFu) | io_read8(a0 + 0xFFu);
		d0 = d0 & ~0xFFFCu;
		carry = (uint8_t)(d0 + 4u) < (uint8_t)d0;
		extend = carry;
		d0 = (d0 & ~0xFFu) | (uint8_t)(d0 + 4u);
		d7 = (uint8_t)(m68k_shift(M68K_LSL, 1u, (uint8_t)d0, extend, 8) + d6);
		func_0086B8(d7, p_d3, p_d4, p_d5, &d6, p_a4, p_a5, &a6);
	}
	else if ((uint8_t)d0 != 2u)
	{
		if ((io_read8(a0 + 0x27u) & 2u) != 0u)
		{
			func_04F8BE(a0);
			d7 = 0x18u;
			a6 = func_00B18C(d7, a6);
			d6 = (d6 & ~0xFFu) | 9u;
			d0 = (d0 & ~0xFFu) | io_read8(a0 + 0xFFu);
			d0 = d0 & ~0xFFFCu;
			carry = (uint8_t)(d0 + 4u) < (uint8_t)d0;
			extend = carry;
			d0 = (d0 & ~0xFFu) | (uint8_t)(d0 + 4u);
			d7 = (uint8_t)(m68k_shift(M68K_LSL, 1u, (uint8_t)d0, extend, 8) + d6);
			func_0086B8(d7, p_d3, p_d4, p_d5, &d6, p_a4, p_a5, &a6);
		}
		else
		{
			io_write8(a0 + 0x27u, io_read8(a0 + 0x27u) | 2u);
			if (io_read8(a0 + 0x31u) != 5u && io_read8(a0 + 0x2Cu) != 0u && io_read8(a0 + 0x2Eu) == 0u && io_read8(a0 + 0x75u) != 5u)
			{
				d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
				t1 = d0 & 0xF824u;
				d0 = (d0 & ~0xFFFFu) | t1;
				if (t1 == 0u)
					func_0547B0(a0, &d0, p_d1, &d2, p_d3, p_d4, p_d5, &d6, &ignored, p_a3, p_a5, &a6);
			}
			d0 = (d0 & ~0xFFu) | io_read8(a0 + 0x1Bu);
			d0 = (d0 & ~0xFFu) | (uint8_t)(d0 << 1);
			io_write8(a0 + 0x1Bu, d0);
			a1 = io_read32(a0 + 0xE6u);
			mem_write8(a1 + 0x11u, io_read8(a0 + 0x27u));
			mem_write8(a1 + 0x14u, io_read8(a0 + 0x1Bu));
			func_04F8BE(a0);
			d7 = 0x18u;
			a6 = func_00B18C(d7, a6);
		}
	}
	else if ((io_read8(a0 + 0x27u) & 1u) != 0u)
	{
		func_04F8BE(a0);
		d7 = 0x18u;
		a6 = func_00B18C(d7, a6);
		d6 = (d6 & ~0xFFu) | 9u;
		d0 = (d0 & ~0xFFu) | io_read8(a0 + 0xFFu);
		d0 = d0 & ~0xFFFCu;
		carry = (uint8_t)(d0 + 4u) < (uint8_t)d0;
		extend = carry;
		d0 = (d0 & ~0xFFu) | (uint8_t)(d0 + 4u);
		d7 = (uint8_t)(m68k_shift(M68K_LSL, 1u, (uint8_t)d0, extend, 8) + d6);
		func_0086B8(d7, p_d3, p_d4, p_d5, &d6, p_a4, p_a5, &a6);
	}
	else
	{
		io_write8(a0 + 0x27u, io_read8(a0 + 0x27u) | 1u);
		a1 = io_read32(a0 + 0xE6u);
		mem_write8(a1 + 0x11u, io_read8(a0 + 0x27u));
		mem_write8(a1 + 0x14u, io_read8(a0 + 0x1Bu));
		func_04F8BE(a0);
		d7 = 0x18u;
		a6 = func_00B18C(d7, a6);
	}
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d6 = d6;
	*p_a6 = a6;
}

void func_051F54(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t carry = 0;
	uint32_t a1 = 0, ignored = 0, ignored_2 = 0;

	a1 = code_table_051f60_ADDRESS;
	*p_d0 = (*p_d0 & ~0xFFu) | io_read8(*p_a0 + 0x70u);
	func_054B5A(a1, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a0, p_a2, &ignored, &ignored_2, p_a5, p_a6, &carry);
}

void func_051FA0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;
	uint32_t d0_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint32_t stack = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	if (io_read8(a0 + 0x2Cu) == 4u)
	{
		d0 = (d0 & ~0xFFu) | io_read8(a0 + 0xBu);
		d0 = (d0 & ~0xFFu) | (uint8_t)(d0 + 8u);
		d0 = (d0 & ~0xFFu) | (uint8_t)(d0 << 3);
		*p_d2 = func_05209A((uint8_t)d0, *p_d2, a0);
		io_write8(a0 + 0x12u, 0u);
		io_write8(a0 + 0x32u, 0u);
		func_053D3E(a0, &d0, &d1, p_a2, &carry);
	}
	else
	{
		d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
		d1 = (d1 & ~0xFFFFu) | (uint16_t)d0;
		t1 = d0 & 0xE804u;
		carry = 0u;
		d0 = (d0 & ~0xFFFFu) | t1;
		if (t1 == 0u)
		{
			carry = 0u;
			d0 = (d0 & ~0xFFFFu) | (uint16_t)d1;
			if ((d1 & 0x100u) != 0u)
			{
				if ((d1 & 0x10u) != 0u)
					func_053B02(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a3, p_a5, p_a6, &carry);
				else
				{
					t2 = d1 & 0x28u;
					carry = 0u;
					d1 = (d1 & ~0xFFFFu) | t2;
					if (t2 == 0u)
					{
						carry = 0u;
						if (io_read8(a0 + 0x2Eu) == 0u)
						{
							carry = 0u;
							if (io_read8(a0 + 0x75u) == 0u)
							{
								t3 = io_read16(a0 + 0xD6u);
								carry = t3 == 0u;
								io_write16(a0 + 0xD6u, t3 - 1u);
								if (t3 == 1u)
								{
									io_write8(a0 + 0x75u, 7u);
									if (io_read8(a0 + 0x2Du) == 2u)
									{
										io_write8(a0 + 0x2Cu, io_read8(a0 + 0x2Du));
										io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
										io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x1000u);
										func_0552D6(a0, &ignored_6, p_d2, &d5, &ignored_3, &ignored_4, &ignored_7);
										d0 = 0x11u;
										func_055240(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
									}
									else
									{
										func_0552D6(a0, &ignored_6, p_d2, &d5, &ignored_3, &ignored_4, &ignored_7);
										d0 = 0x25u;
										func_05524C(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
									}
								}
							}
						}
					}
				}
			}
			else if ((d1 & 8u) != 0u)
			{
				t4 = d0 & 0x402u;
				d0 = (d0 & ~0xFFFFu) | t4;
				if (t4 != 0u)
				{
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x81u);
					t5 = d1 & 0x200u;
					carry = 0u;
					d1 = (d1 & ~0xFFFFu) | t5;
					if (t5 == 0u)
					{
						io_write8(a0 + 0xCCu, 0x40u);
						func_053C5C(a0, p_d2, p_d4, p_d6, p_a6);
						func_052106(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6, &carry);
					}
				}
				else
				{
					if ((d1 & 0x200u) == 0u)
					{
						io_write8(a0 + 0xCCu, 0x40u);
						func_053B4A(a0, p_d2, p_d4, p_d6, p_a6);
						func_052106(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6, &carry);
					}
					io_write16(a0 + 0x7Au, 0u);
					io_write16(a0 + 0x78u, 0u);
					carry = 0u;
					io_write16(a0 + 0x7Eu, 0u);
					io_write16(a0 + 0x7Cu, 0u);
				}
			}
			else if ((d1 & 0x10u) != 0u)
			{
				if ((d1 & 0x200u) == 0u)
				{
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x100u);
					carry = func_054C78(a0);
					func_052E2C(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6);
					func_053D2A(a0, &d0, &carry);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x81u);
					io_write16(a0 + 0x7Au, 0u);
					io_write16(a0 + 0x78u, 0u);
					carry = func_052052(a0);
				}
			}
			else
			{
				t6 = d0 & 0x402u;
				d0 = (d0 & ~0xFFFFu) | t6;
				if (t6 != 0u)
				{
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x81u);
					t7 = d1 & 0x200u;
					carry = 0u;
					d1 = (d1 & ~0xFFFFu) | t7;
					if (t7 == 0u)
					{
						if (io_read16(a0 + 0x78u) != 0u)
						{
							if ((int16_t)io_read16(a0 + 0x78u) >= 0)
							{
								d0 = (d0 & ~0xFFu) | io_read8(a0 + 0xCCu);
								if ((uint8_t)d0 >= 0x81u)
								{
									io_write8(a0 + 0x12u, 0u);
									io_write8(a0 + 0xCCu, 0u - io_read8(a0 + 0xCCu));
									d0 = (d0 & ~0xFFu) | io_read8(a0 + 0xCCu);
									d1 |= (uint8_t)d0;
									io_write8(a0 + 0x26u, d0);
									d0 = (d0 & ~0xFFu) | ((uint8_t)d0 >> 5);
									io_write8(a0 + 0x25u, d0);
									io_write8(a0 + 0xBu, 0u);
									if ((uint8_t)d1 >= 0x81u)
										io_write8(a0 + 0xBu, 0x10u);
								}
							}
							else
							{
								d0 = (d0 & ~0xFFu) | io_read8(a0 + 0xCCu);
								d0 = (d0 & ~0xFFu) | (uint8_t)(d0 - 1u);
								if ((uint8_t)d0 < 0x7Fu)
								{
									io_write8(a0 + 0x12u, 0u);
									io_write8(a0 + 0xCCu, 0u - io_read8(a0 + 0xCCu));
									d0 = (d0 & ~0xFFu) | io_read8(a0 + 0xCCu);
									d1 |= (uint8_t)d0;
									io_write8(a0 + 0x26u, d0);
									d0 = (d0 & ~0xFFu) | ((uint8_t)d0 >> 5);
									io_write8(a0 + 0x25u, d0);
									io_write8(a0 + 0xBu, 0u);
									if ((uint8_t)d1 >= 0x81u)
										io_write8(a0 + 0xBu, 0x10u);
								}
							}
						}
						d0 = (d0 & ~0xFFu) | io_read8(a0 + 0x25u);
						stack = d0;
						carry = func_052052(a0);
						d0 = stack;
						carry = (uint8_t)d0 < 2u;
						if ((uint8_t)d0 != 2u)
						{
							carry = (uint8_t)d0 < 6u;
							if ((uint8_t)d0 != 6u)
								func_055A2E(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
						}
					}
				}
				else if ((d1 & 0x20u) != 0u)
				{
					io_write16(a0 + 0x7Eu, 0u);
					io_write16(a0 + 0x7Cu, 0u);
					func_053D2A(a0, &d0, &carry);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x81u);
					io_write16(a0 + 0x7Au, 0u);
					io_write16(a0 + 0x78u, 0u);
					carry = func_052052(a0);
				}
				else
				{
					carry = 0u;
					if (io_read8(a0 + 0x2Eu) == 0u)
					{
						if ((d1 & 0x200u) != 0u)
						{
							io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x80u);
							io_write16(a0 + 0x7Eu, 0u);
							io_write16(a0 + 0x7Cu, 0u);
							io_write16(a0 + 0x7Au, 0u);
							io_write16(a0 + 0x78u, 0u);
							if ((d1 & 1u) != 0u)
								carry = func_05206A(a0);
							else
							{
								d0 = 1u;
								if (io_read8(a0 + 0x25u) == 0u)
									d0 = 0x45u;
								func_0554D4(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6);
								carry = func_05206A(a0);
							}
						}
						else
						{
							func_0501EC(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_5, p_a3, p_a5, p_a6);
							io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x100u);
							io_write16(a0 + 0x7Eu, 0u);
							io_write16(a0 + 0x7Cu, 0u);
							func_053D2A(a0, &d0, &carry);
							io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x81u);
							io_write16(a0 + 0x7Au, 0u);
							io_write16(a0 + 0x78u, 0u);
							carry = func_052052(a0);
						}
					}
					else if ((d1 & 0x200u) == 0u)
					{
						d0_2 = 0x1Fu;
						func_055216(a0, &d0_2, &d1, p_d2, &ignored, p_d4, p_d6, &ignored_2, p_a2, &ignored_3, &ignored_4, p_a6);
						func_055526(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6, &carry);
						io_write16(a0 + 0x64u, 6u);
						io_write16(a0 + 0x66u, 0x15u);
						io_write16(a0 + 0x68u, 0u);
						io_write16(a0 + 0x6Au, 0u);
						io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x100u);
						io_write16(a0 + 0x7Eu, 0u);
						io_write16(a0 + 0x7Cu, 0u);
						func_053D2A(a0, &d0, &carry);
						io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x81u);
						io_write16(a0 + 0x7Au, 0u);
						io_write16(a0 + 0x78u, 0u);
						carry = func_052052(a0);
					}
				}
			}
		}
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

uint32_t func_052052(uint32_t a0)
{
	io_write8(a0 + 0xCCu, (io_read8(a0 + 0xBu) + 8u) << 3);
	io_write8(a0 + 0x25u, (io_read8(a0 + 0xBu) >> 2) + 2u);
	return func_05206A(a0);
}

uint32_t func_05206A(uint32_t a0)
{
	uint32_t carry = 0;

	io_write8(a0 + 0x12u, 0u);
	io_write8(a0 + 0x32u, 0u);
	carry = 0u;
	io_write8(a0 + 0x26u, ((io_read8(a0 + 0xBu) & 0x10u) + 8u) << 3);
	return carry;
}

uint32_t func_05209A(uint8_t d0, uint32_t d2, uint32_t a0)
{
	uint8_t d1 = 0;

	io_write8(a0 + 0xF3u, d0);
	d1 = io_read8(a0 + 0xCCu);
	d2 = (d2 & ~0xFFu) | d1;
	d1 -= d0;
	d0 -= d2;
	if (d0 <= d1)
	{
		if (d1 >= 4u)
			d1 = 4u;
		io_write8(a0 + 0xF5u, d1);
		return d2;
	}
	if (d0 >= 4u)
		d0 = 4u;
	io_write8(a0 + 0xF5u, 0u - d0);
	return d2;
}

void func_052106(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0;

	*p_d0 = 0x1120101u;
	func_055532(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, &ignored, p_a3, p_a5, p_a6, &carry);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x100u);
	io_write8(a0 + 0x26u, 0x40u);
	io_write8(a0 + 0x25u, 2u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x81u);
	io_write8(a0 + 0x12u, 0u);
	carry = 0u;
	io_write8(a0 + 0x32u, 0u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_carry = carry;
}

void func_05221A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint8_t t2 = 0, t3 = 0;
	uint16_t t1 = 0, t4 = 0, t5 = 0, t6 = 0;

	if (io_read8(a0 + 0x2Cu) == 4u)
	{
		d0 &= ~0xFFu;
		*p_d2 = func_05209A((uint8_t)d0, *p_d2, a0);
		io_write8(a0 + 0x12u, 1u);
		io_write8(a0 + 0x32u, 0u);
		func_053D3E(a0, &d0, &d1, p_a2, &carry);
	}
	else
	{
		d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
		d1 = (d1 & ~0xFFFFu) | (uint16_t)d0;
		t1 = d0 & 0xE804u;
		carry = 0u;
		d0 = (d0 & ~0xFFFFu) | t1;
		if (t1 == 0u)
		{
			if ((d1 & 0x10u) != 0u)
			{
				if ((d1 & 0x200u) == 0u)
				{
					t2 = io_read8(a0 + 0x12u);
					carry = t2 == 0u;
					if (t2 != 1u)
					{
						func_053AE8(a0, &d0, &ignored_6, p_d2, &ignored, p_d4, &d5, p_d6, &ignored_2, &ignored_3, &ignored_4, p_a6, &carry);
						io_write8(a0 + 0x2Cu, io_read8(a0 + 0x2Du));
						d0 = (d0 & ~0xFFFFu) | 0x13Fu;
						func_0554D4(a0, &d0, &ignored_6, p_d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, p_a6);
						d0 = (d0 & ~0xFFFFu) | 0x140u;
						func_05552E(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_7, p_a3, p_a5, p_a6);
						io_write8(a0 + 0x25u, 0u);
						func_05233A(a0, &d0, &carry);
						io_write16(a0 + 0x7Au, 0u);
						io_write16(a0 + 0x78u, 0u);
						carry = 0u;
						io_write16(a0 + 0x7Eu, 0u);
						io_write16(a0 + 0x7Cu, 0u);
					}
				}
			}
			else if ((d1 & 0x20u) != 0u || (io_read8(a0 + 0xC0u) & 0x80u) != 0u)
				func_052400(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			else
			{
				t3 = io_read8(a0 + 0x12u);
				carry = t3 == 0u;
				if (t3 != 1u)
				{
					if ((d1 & 8u) != 0u)
					{
						d0 = (d0 & ~0xFFFFu) | (uint16_t)d1;
						t4 = d0 & 0x402u;
						d0 = (d0 & ~0xFFFFu) | t4;
						if (t4 != 0u)
						{
							io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x180u);
							t5 = d1 & 0x200u;
							carry = 0u;
							d1 = (d1 & ~0xFFFFu) | t5;
							if (t5 == 0u)
							{
								io_write8(a0 + 0xCCu, 0u);
								func_053C5C(a0, p_d2, p_d4, p_d6, p_a6);
								func_0523DA(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6, &carry);
							}
						}
						else if ((d1 & 0x200u) != 0u)
						{
							io_write16(a0 + 0x7Au, 0u);
							io_write16(a0 + 0x78u, 0u);
							carry = 0u;
							io_write16(a0 + 0x7Eu, 0u);
							io_write16(a0 + 0x7Cu, 0u);
						}
						else
						{
							io_write8(a0 + 0xCCu, 0u);
							func_053B4A(a0, p_d2, p_d4, p_d6, p_a6);
							func_0523DA(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6, &carry);
							io_write16(a0 + 0x7Au, 0u);
							io_write16(a0 + 0x78u, 0u);
							carry = 0u;
							io_write16(a0 + 0x7Eu, 0u);
							io_write16(a0 + 0x7Cu, 0u);
						}
					}
					else if (io_read8(a0 + 0x2Eu) != 0u)
					{
						if ((d1 & 0x200u) != 0u)
						{
							io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x180u);
							io_write8(a0 + 0x32u, 0u);
							io_write8(a0 + 0x26u, 0u);
							io_write8(a0 + 0xCCu, 0u);
							carry = 0u;
							io_write8(a0 + 0x25u, 0u);
						}
						else
						{
							if ((d1 & 0x402u) == 0u)
							{
								count = 1u;
								func_0554D4(a0, &count, &d1, p_d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
								func_0524F8(a0);
							}
							else
							{
								count = 0x14u;
								func_0554D4(a0, &count, &d1, p_d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
								func_05251A(a0);
							}
							d0 = 0x2Eu;
							func_05524C(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
							io_write8(a0 + 0x25u, 0u);
							func_05233A(a0, &d0, &carry);
						}
					}
					else if ((d1 & 0x200u) != 0u)
					{
						t6 = d1 & 0x402u;
						d1 = (d1 & ~0xFFFFu) | t6;
						if (t6 == 0u)
						{
							func_0524F8(a0);
							io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x180u);
							io_write8(a0 + 0x32u, 0u);
							io_write8(a0 + 0x26u, 0u);
							io_write8(a0 + 0xCCu, 0u);
							carry = 0u;
							io_write8(a0 + 0x25u, 0u);
						}
						else
						{
							io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x180u);
							io_write8(a0 + 0x32u, 0u);
							io_write8(a0 + 0x26u, 0u);
							io_write8(a0 + 0xCCu, 0u);
							carry = 0u;
							io_write8(a0 + 0x25u, 0u);
						}
					}
					else if (io_read8(a0 + 0x2Cu) != 0u)
					{
						if ((d1 & 0x402u) != 0u)
						{
							count = 0x46u;
							func_0554D4(a0, &count, &ignored_6, p_d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, p_a6);
							func_05251A(a0);
						}
						else
						{
							count = 0x45u;
							func_0554D4(a0, &count, &ignored_6, p_d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, p_a6);
							func_0524F8(a0);
						}
						io_write8(a0 + 0x25u, 0u);
						d0 = 0x660042u;
						func_055532(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_7, p_a3, p_a5, p_a6, &carry);
						func_053AE8(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a3, p_a5, p_a6, &carry);
						func_05233A(a0, &d0, &carry);
					}
					else
					{
						if ((d1 & 0x402u) == 0u)
						{
							count = 1u;
							func_0554D4(a0, &count, &d1, p_d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
							func_0539D0(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
							func_0524F8(a0);
						}
						else
						{
							count = 0x14u;
							func_0554D4(a0, &count, &d1, p_d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
							func_0539D0(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
							func_05251A(a0);
						}
						func_053D2A(a0, &d0, &carry);
						io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x181u);
						io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x180u);
						io_write8(a0 + 0x32u, 0u);
						io_write8(a0 + 0x26u, 0u);
						io_write8(a0 + 0xCCu, 0u);
						carry = 0u;
						io_write8(a0 + 0x25u, 0u);
					}
				}
			}
		}
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_05233A(uint32_t a0, uint32_t *p_d0, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t d0 = 0;

	func_053D2A(a0, &d0, &carry);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x181u);
	io_write8(a0 + 0x12u, 1u);
	io_write8(a0 + 0xCCu, 0u);
	io_write8(a0 + 0x32u, 0u);
	carry = 0u;
	io_write8(a0 + 0x26u, 0u);
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_carry = carry;
}

void func_0523DA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0;

	*p_d0 = 0x10A00FBu;
	func_055532(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, &ignored, p_a3, p_a5, p_a6, &carry);
	io_write8(a0 + 0x26u, 0u);
	io_write8(a0 + 0x25u, 0u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x181u);
	io_write8(a0 + 0x12u, 1u);
	carry = 0u;
	io_write8(a0 + 0x32u, 0u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_carry = carry;
}

void func_052400(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint16_t d0_2 = 0;

	if (io_read8(a0 + 0x25u) != 0u)
		func_05242A(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
	carry = func_0524E6(a0);
	if (carry)
	{
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0xA0u);
		d0_2 = 0x200u;
		if ((io_read8(a0 + 0xBu) & 0x10u) != 0u)
			d0_2 = (uint16_t)(0u - d0_2);
		io_write16(a0 + 0x78u, d0_2);
		io_write16(a0 + 0x7Au, 0u);
		io_write8(a0 + 0x32u, 0u);
		io_write32(a0 + 0xE0u, io_read32(a0 + 0x54u));
		io_write16(a0 + 0xB6u, io_read16(a0 + 0x36u));
		io_write8(a0 + 0x26u, 0x40u);
		io_write8(a0 + 0xCCu, 0x40u);
		io_write8(a0 + 0x25u, 2u);
		func_0559E2(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	}
	else
	{
		io_write16(a0 + 0x7Cu, 0x180u);
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xEFFFu);
		io_write8(a0 + 0x25u, 0u);
		io_write8(a0 + 0x12u, 1u);
		io_write8(a0 + 0xCCu, 0u);
		io_write8(a0 + 0x32u, 0u);
		carry = 0u;
		io_write8(a0 + 0x26u, 0u);
	}
	*p_carry = carry;
}

void func_05242A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t a1 = 0;

	d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0xECu);
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 - 0x3Bu);
	if ((uint8_t)d0 >= 4u)
		func_052450(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
	else
	{
		d1 = (d1 & ~0xFFFFu) | io_read16(a0 + 0x54u);
		d1 = d1 & ~0xF8u;
		d1 = (d1 & ~0xFFu) | (uint8_t)(d1 - 8u);
		d1 = (d1 & ~0xFFu) | (uint8_t)(0u - d1);
		io_write8(a0 + 0xAu, d1);
		a1 = steve_scripts_29_ADDRESS;
		d0 = func_05247A(d0, a0, a1);
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_052450(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;

	func_0557EC(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_052456(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t a1 = 0;

	d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0xECu);
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 - 0x3Eu);
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(0u - d0);
	if ((uint16_t)d0 >= 4u)
		func_052450(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
	else
	{
		d1 = (d1 & ~0xFFFFu) | io_read16(a0 + 0x54u);
		d1 = d1 & ~0xF8u;
		d1 = (d1 & ~0xFFu) | (uint8_t)(d1 + 1u);
		io_write8(a0 + 0xAu, d1);
		a1 = steve_scripts_30_ADDRESS;
		d0 = func_05247A(d0, a0, a1);
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

uint32_t func_05247A(uint32_t d0, uint32_t a0, uint32_t a1)
{
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + 1u);
	d0 = d0 & ~0xFFFCu;
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 << 2);
	io_write32(a0 + 0x48u, a1 + (uint16_t)d0);
	io_write16(a0 + 0x64u, 6u);
	io_write16(a0 + 0x66u, 0x15u);
	io_write16(a0 + 0x68u, 0u);
	io_write16(a0 + 0x6Au, 0u);
	return d0;
}

uint32_t func_0524E6(uint32_t a0)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;

	carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	if ((io_read8(a0 + 0xC0u) & 0x80u) == 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	return carry;
}

void func_0524F8(uint32_t a0)
{
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	io_write16(a0 + 0x64u, 6u);
	io_write16(a0 + 0x66u, 0x15u);
	io_write16(a0 + 0x68u, 0u);
	io_write16(a0 + 0x6Au, 0u);
}

void func_05251A(uint32_t a0)
{
	io_write16(a0 + 0x64u, 6u);
	io_write16(a0 + 0x66u, 0x15u);
	io_write16(a0 + 0x68u, 0u);
	io_write16(a0 + 0x6Au, 0u);
}

void func_052534(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;
	uint32_t count = 0, d0_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint8_t t2 = 0, t3 = 0;
	uint16_t t1 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	if (io_read8(a0 + 0x2Cu) == 4u)
	{
		d0 = (d0 & ~0xFFu) | 0x80u;
		*p_d2 = func_05209A((uint8_t)d0, *p_d2, a0);
		io_write8(a0 + 0x12u, 5u);
		io_write8(a0 + 0x32u, 0u);
		func_053D3E(a0, &d0, &d1, p_a2, &carry);
	}
	else
	{
		d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
		d1 = (d1 & ~0xFFFFu) | (uint16_t)d0;
		t1 = d0 & 0xE804u;
		carry = 0u;
		d0 = (d0 & ~0xFFFFu) | t1;
		if (t1 == 0u)
		{
			if ((d1 & 0x10u) != 0u)
			{
				if ((d1 & 0x200u) == 0u)
				{
					t2 = io_read8(a0 + 0x12u);
					carry = t2 < 5u;
					if (t2 != 5u)
					{
						func_053AE8(a0, &d0, &ignored_6, p_d2, &ignored, p_d4, &d5, p_d6, &ignored_2, &ignored_3, &ignored_4, p_a6, &carry);
						io_write8(a0 + 0x2Cu, io_read8(a0 + 0x2Du));
						d0 = (d0 & ~0xFFFFu) | 0x14Fu;
						func_0554D4(a0, &d0, &ignored_6, p_d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, p_a6);
						d0 = (d0 & ~0xFFFFu) | 0x150u;
						func_05552E(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_7, p_a3, p_a5, p_a6);
						carry = func_052758(a0);
						io_write16(a0 + 0x7Au, 0u);
						io_write16(a0 + 0x78u, 0u);
						carry = 0u;
						io_write16(a0 + 0x7Eu, 0u);
						io_write16(a0 + 0x7Cu, 0u);
					}
				}
			}
			else if ((d1 & 0x20u) != 0u)
				func_05283C(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			else
			{
				t3 = io_read8(a0 + 0x12u);
				carry = t3 < 5u;
				if (t3 != 5u)
				{
					if ((d1 & 8u) != 0u)
					{
						d0 = (d0 & ~0xFFFFu) | (uint16_t)d1;
						t4 = d0 & 0x402u;
						d0 = (d0 & ~0xFFFFu) | t4;
						if (t4 != 0u)
						{
							io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x180u);
							t5 = d1 & 0x200u;
							carry = 0u;
							d1 = (d1 & ~0xFFFFu) | t5;
							if (t5 == 0u)
							{
								io_write8(a0 + 0xCCu, 0x80u);
								func_053C5C(a0, p_d2, p_d4, p_d6, p_a6);
								d0 = 0x11A0107u;
								func_055532(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_7, p_a3, p_a5, p_a6, &carry);
								io_write8(a0 + 0x26u, 0x80u);
								io_write8(a0 + 0x25u, 4u);
								carry = func_052830(a0);
							}
						}
						else if ((d1 & 0x200u) != 0u)
						{
							io_write16(a0 + 0x7Au, 0u);
							io_write16(a0 + 0x78u, 0u);
							carry = 0u;
							io_write16(a0 + 0x7Eu, 0u);
							io_write16(a0 + 0x7Cu, 0u);
						}
						else
						{
							func_053BF2(a0, &d0, p_d2, p_d4, p_d6, p_a6);
							d0 = (d0 & ~0xFFFFu) | 0xECu;
							func_05552E(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_7, p_a3, p_a5, p_a6);
							io_write8(a0 + 0x26u, 0x80u);
							io_write8(a0 + 0x25u, 4u);
							io_write8(a0 + 0xCCu, 0x80u);
							io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x180u);
							io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 1u);
							carry = func_052830(a0);
							io_write16(a0 + 0x7Au, 0u);
							io_write16(a0 + 0x78u, 0u);
							carry = 0u;
							io_write16(a0 + 0x7Eu, 0u);
							io_write16(a0 + 0x7Cu, 0u);
						}
					}
					else if (io_read8(a0 + 0x2Eu) != 0u)
					{
						if ((d1 & 0x200u) != 0u)
							carry = func_052758(a0);
						else
						{
							if ((d1 & 0x402u) != 0u)
							{
								count = 0x14u;
								func_0554D4(a0, &count, &d1, p_d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
								io_write8(a0 + 0x26u, 0x80u);
								io_write8(a0 + 0xCCu, 0x80u);
								io_write8(a0 + 0x25u, 4u);
								io_write16(a0 + 0x64u, 6u);
								io_write16(a0 + 0x66u, 0x15u);
								io_write16(a0 + 0x68u, 0u);
								io_write16(a0 + 0x6Au, 0u);
								d0 = 0x2Eu;
								func_05524C(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
							}
							else
							{
								func_01CCD6(a0);
								d0_2 = 0x30u;
								func_055216(a0, &d0_2, &d1, p_d2, &ignored, p_d4, p_d6, &ignored_2, p_a2, &ignored_3, &ignored_4, p_a6);
								func_055526(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6, &carry);
								io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 1u);
								io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - 8u);
								io_write16(a0 + 0xAEu, io_read16(a0 + 0xAEu) + 8u);
								io_write16(a0 + 0x64u, 6u);
								io_write16(a0 + 0x66u, 0x10u);
								io_write16(a0 + 0x68u, 0u);
								io_write16(a0 + 0x6Au, 0u);
								d0 = (d0 & ~0xFFu) | io_read8(a0 + 0xBu);
								d0 = (d0 & ~0xFFu) | (uint8_t)(d0 + 8u);
								d0 = (d0 & ~0xFFu) | (uint8_t)(d0 << 3);
								io_write8(a0 + 0x26u, d0);
								io_write8(a0 + 0xCCu, d0);
								d0 = (d0 & ~0xFFu) | ((uint8_t)d0 >> 5);
								io_write8(a0 + 0x25u, d0);
							}
							io_write8(a0 + 0x12u, 5u);
							io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x180u);
							carry = 0u;
							io_write8(a0 + 0x32u, 0u);
						}
					}
					else if ((d1 & 0x200u) != 0u)
					{
						t6 = d1 & 0x402u;
						d1 = (d1 & ~0xFFFFu) | t6;
						if (t6 != 0u)
						{
							io_write8(a0 + 0x26u, 0x80u);
							io_write8(a0 + 0x25u, 4u);
							io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x180u);
							carry = 0u;
							io_write8(a0 + 0x32u, 0u);
						}
						else
						{
							d0 = (d0 & ~0xFFu) | io_read8(a0 + 0xBu);
							d0 = (d0 & ~0xFFu) | (uint8_t)(d0 + 8u);
							d0 = (d0 & ~0xFFu) | (uint8_t)(d0 << 3);
							io_write8(a0 + 0x26u, d0);
							d0 = (d0 & ~0xFFu) | ((uint8_t)d0 >> 5);
							io_write8(a0 + 0x25u, d0);
							io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x180u);
							carry = 0u;
							io_write8(a0 + 0x32u, 0u);
						}
					}
					else if (io_read8(a0 + 0x2Cu) != 0u)
					{
						t7 = d1 & 0x402u;
						d1 = (d1 & ~0xFFFFu) | t7;
						if (t7 != 0u)
						{
							if ((io_read8(a0 + 0x22u) & 0x10u) != 0u)
							{
								io_write8(a0 + 0x26u, 0x80u);
								io_write8(a0 + 0x25u, 4u);
								io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x180u);
								carry = 0u;
								io_write8(a0 + 0x32u, 0u);
							}
							else
							{
								count = 0x14u;
								func_0554D4(a0, &count, &ignored_6, p_d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, p_a6);
								d0 = 0x76004Fu;
								func_055532(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_7, p_a3, p_a5, p_a6, &carry);
								io_write16(a0 + 0x64u, 6u);
								io_write16(a0 + 0x66u, 0x15u);
								io_write16(a0 + 0x68u, 0u);
								io_write16(a0 + 0x6Au, 0u);
								carry = func_052758(a0);
								func_053AE8(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a3, p_a5, p_a6, &carry);
							}
						}
						else
							func_05267E(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a3, p_a5, p_a6, &carry);
					}
					else if ((d1 & 0x402u) == 0u)
						func_05267E(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a3, p_a5, p_a6, &carry);
					else
					{
						count = 0x14u;
						func_0554D4(a0, &count, &d1, p_d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
						func_0539D0(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
						func_05251A(a0);
						io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x180u);
						carry = 0u;
						io_write8(a0 + 0x32u, 0u);
					}
				}
			}
		}
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_05267E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;
	uint32_t d0 = 0, ignored = 0;

	io_write8(a0 + 0x2Cu, io_read8(a0 + 0x2Du));
	func_0554CC(a0, &d2, p_d4, p_d6, p_a6);
	io_write16(a0 + 0x64u, 6u);
	io_write16(a0 + 0x66u, 0xBu);
	io_write16(a0 + 0x68u, 0u);
	io_write16(a0 + 0x6Au, 0u);
	if ((io_read8(a0 + 0x23u) & 1u) == 0u)
	{
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 1u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - 0x10u);
		io_write16(a0 + 0xAEu, io_read16(a0 + 0xAEu) + 0x10u);
	}
	if ((unk_104300 != 5u || (unk_1060AD & 1u) != 0u) && (io_read8(a0 + 0x36u) & 8u) == 0u)
	{
		d0 = 0x1850182u;
		func_055532(a0, &d0, p_d1, &d2, p_d3, p_d4, p_d6, p_d7, &ignored, p_a3, p_a5, p_a6, &carry);
		d0 = (d0 & ~0xFFu) | io_read8(a0 + 0xBu);
		d0 = d0 & ~0xEFu;
		d0 = (d0 & ~0xFFu) | (uint8_t)(d0 + 8u);
		d0 = (d0 & ~0xFFu) | (uint8_t)(d0 << 3);
	}
	else
	{
		d0 = 0x7D007Au;
		func_055532(a0, &d0, p_d1, &d2, p_d3, p_d4, p_d6, p_d7, &ignored, p_a3, p_a5, p_a6, &carry);
		d0 = (d0 & ~0xFFu) | 0x80u;
	}
	io_write8(a0 + 0x26u, d0);
	io_write8(a0 + 0xCCu, d0);
	d0 = (d0 & ~0xFFu) | ((uint8_t)d0 >> 5);
	io_write8(a0 + 0x25u, d0);
	func_053AE8(a0, &d0, p_d1, &d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a3, p_a5, p_a6, &carry);
	io_write8(a0 + 0x12u, 5u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x180u);
	carry = 0u;
	io_write8(a0 + 0x32u, 0u);
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

uint32_t func_052758(uint32_t a0)
{
	uint32_t carry = 0;

	io_write8(a0 + 0x26u, 0x80u);
	io_write8(a0 + 0xCCu, 0x80u);
	io_write8(a0 + 0x25u, 4u);
	io_write8(a0 + 0x12u, 5u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x180u);
	carry = 0u;
	io_write8(a0 + 0x32u, 0u);
	return carry;
}

uint32_t func_052830(uint32_t a0)
{
	uint32_t carry = 0;

	io_write8(a0 + 0x12u, 5u);
	carry = 0u;
	io_write8(a0 + 0x32u, 0u);
	return carry;
}

void func_05283C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	if (io_read8(a0 + 0x25u) != 4u)
		func_052456(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
	carry = func_0524E6(a0);
	if (carry)
	{
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0xA0u);
		carry = func_052052(a0);
		func_0556F0(a0, p_d0, p_d1, p_d2, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	}
	else
	{
		io_write16(a0 + 0x7Cu, 0xFE80u);
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
		io_write8(a0 + 0x26u, 0x80u);
		io_write8(a0 + 0xCCu, 0x80u);
		io_write8(a0 + 0x25u, 4u);
		carry = 0u;
		io_write8(a0 + 0x12u, 5u);
	}
	*p_carry = carry;
}

void func_052884(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0;

	if (io_read8(a0 + 0x2Cu) == 4u)
	{
		d0 = (d0 & ~0xFFu) | 0x40u;
		d2 = func_05209A((uint8_t)d0, d2, a0);
		io_write8(a0 + 0x12u, 3u);
		io_write8(a0 + 0x32u, 0u);
		func_053D3E(a0, &d0, &d1, p_a2, &carry);
	}
	else
	{
		d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
		d1 = (d1 & ~0xFFFFu) | (uint16_t)d0;
		t1 = d0 & 0xE804u;
		carry = 0u;
		d0 = (d0 & ~0xFFFFu) | t1;
		if (t1 == 0u)
		{
			if ((d1 & 0x20u) != 0u)
			{
				io_write8(a0 + 0x23u, io_read8(a0 + 0x23u) & 0x7Fu);
				carry = 0u;
				io_write16(a0 + 0x7Cu, 0u);
				if ((io_read8(a0 + 0x37u) & 0x40u) != 0u && (io_read8(a0 + 0xBu) & 0x10u) != 0u)
				{
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x20u);
					func_0539B2(a0, &d0, &d1, &d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
					func_0539DE(a0, &d0, &d1, &d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
					io_write16(a0 + 0x64u, 6u);
					io_write16(a0 + 0x66u, 0x15u);
					io_write16(a0 + 0x68u, 0u);
					io_write16(a0 + 0x6Au, 0u);
					io_write8(a0 + 0x32u, 4u);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
					d0 = (d0 & ~0xFFFFu) | 0x180u;
					func_053CB2(a0, &d0, &d1, &d2, p_d3, p_d4, p_d7, p_a6, &carry);
					io_write8(a0 + 0xBu, 0u);
					func_053D2A(a0, &d0, &carry);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x101u);
					carry = func_052972(a0);
				}
			}
			else if ((d1 & 8u) != 0u)
			{
				d0 = (d0 & ~0xFFFFu) | (uint16_t)d1;
				if ((d0 & 0x402u) != 0u)
				{
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x100u);
					if (io_read8(a0 + 0x12u) != 3u)
					{
						t2 = d1 & 0x200u;
						d1 = (d1 & ~0xFFFFu) | t2;
						if (t2 == 0u)
						{
							io_write8(a0 + 0xCCu, 0x40u);
							func_053C5C(a0, &d2, p_d4, p_d6, p_a6);
							d0 = 0x1120101u;
							func_055532(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, &ignored, p_a3, p_a5, p_a6, &carry);
							io_write8(a0 + 0x12u, 3u);
						}
					}
					io_write8(a0 + 0x26u, 0x40u);
					io_write8(a0 + 0x25u, 2u);
					io_write8(a0 + 0x32u, 0u);
					func_052996(a0, &d0, &carry);
				}
				else
				{
					if (io_read8(a0 + 0x12u) != 3u && (d1 & 0x200u) == 0u)
					{
						io_write8(a0 + 0xCCu, 0x40u);
						func_053B4A(a0, &d2, p_d4, p_d6, p_a6);
						d0 = 0x1120101u;
						func_055532(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, &ignored, p_a3, p_a5, p_a6, &carry);
						io_write8(a0 + 0x12u, 3u);
						io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x101u);
						io_write8(a0 + 0x32u, 4u);
					}
					io_write8(a0 + 0x26u, 0x40u);
					io_write8(a0 + 0x25u, 2u);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x100u);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
					d0 = (d0 & ~0xFFFFu) | 0x180u;
					func_053CB2(a0, &d0, &d1, &d2, p_d3, p_d4, p_d7, p_a6, &carry);
				}
			}
			else
			{
				d0 = (d0 & ~0xFFFFu) | (uint16_t)d1;
				t3 = d0 & 0x402u;
				carry = 0u;
				d0 = (d0 & ~0xFFFFu) | t3;
				if (t3 != 0u)
				{
					if (io_read8(a0 + 0x12u) == 3u)
					{
						func_052996(a0, &d0, &carry);
						io_write8(a0 + 0xBu, 0u);
						func_053D2A(a0, &d0, &carry);
						io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x101u);
						carry = func_052972(a0);
					}
					else if ((d1 & 0x200u) != 0u)
					{
						func_052996(a0, &d0, &carry);
						io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x100u);
						io_write8(a0 + 0x26u, 0x40u);
						carry = 0u;
						io_write8(a0 + 0x25u, 2u);
					}
					else
					{
						d0 = 0x14u;
						func_0554D4(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6);
						func_053A0A(a0, &d0, &d1, &d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
						io_write16(a0 + 0x64u, 6u);
						io_write16(a0 + 0x66u, 0x15u);
						io_write16(a0 + 0x68u, 0u);
						io_write16(a0 + 0x6Au, 0u);
						func_052996(a0, &d0, &carry);
						io_write8(a0 + 0xBu, 0u);
						func_053D2A(a0, &d0, &carry);
						io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x101u);
						carry = func_052972(a0);
					}
				}
				else if ((d1 & 0x10u) != 0u)
				{
					if ((d1 & 0x200u) == 0u)
					{
						func_053C9C(a0, &d0, &d1, &d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a4, p_a5, p_a6, &carry);
						if (carry)
						{
							if ((io_read8(a0 + 0x23u) & 0x80u) != 0u)
								func_053B02(a0, &d0, &d1, &d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a3, p_a5, p_a6, &carry);
							else
							{
								carry = func_054C78(a0);
								func_052E4E(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
								io_write16(a0 + 0x78u, 0x100u);
								io_write16(a0 + 0x64u, 6u);
								io_write16(a0 + 0x66u, 0x15u);
								io_write16(a0 + 0x68u, 0u);
								io_write16(a0 + 0x6Au, 0u);
								io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
								io_write8(a0 + 0xBu, 0u);
								func_053D2A(a0, &d0, &carry);
								io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x101u);
								carry = func_052972(a0);
							}
						}
						else
						{
							io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x10u);
							func_0556F0(a0, &d0, &d1, &d2, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
						}
					}
				}
				else if ((d1 & 0x40u) != 0u)
				{
					d0 = 0x40u;
					func_052A82((uint8_t)d0, a0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
				}
				else if (io_read8(a0 + 0x12u) == 3u)
				{
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
					d0 = (d0 & ~0xFFFFu) | 0x180u;
					func_053CB2(a0, &d0, &d1, &d2, p_d3, p_d4, p_d7, p_a6, &carry);
					io_write8(a0 + 0xBu, 0u);
					func_053D2A(a0, &d0, &carry);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x101u);
					carry = func_052972(a0);
				}
				else if ((d1 & 0x200u) != 0u)
				{
					d2 = 0u;
					*p_d3 = func_053B3C((uint8_t)d2, *p_d3, a0);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x100u);
					io_write8(a0 + 0x26u, 0x40u);
					carry = 0u;
					io_write8(a0 + 0x25u, 2u);
				}
				else
				{
					func_0539B2(a0, &d0, &d1, &d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
					func_0539DE(a0, &d0, &d1, &d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
					io_write16(a0 + 0x64u, 6u);
					io_write16(a0 + 0x66u, 0x15u);
					io_write16(a0 + 0x68u, 0u);
					io_write16(a0 + 0x6Au, 0u);
					io_write8(a0 + 0x32u, 4u);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
					d0 = (d0 & ~0xFFFFu) | 0x180u;
					func_053CB2(a0, &d0, &d1, &d2, p_d3, p_d4, p_d7, p_a6, &carry);
					io_write8(a0 + 0xBu, 0u);
					func_053D2A(a0, &d0, &carry);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x101u);
					carry = func_052972(a0);
				}
			}
		}
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d2 = d2;
	*p_carry = carry;
}

uint32_t func_052972(uint32_t a0)
{
	uint32_t carry = 0;

	io_write8(a0 + 0xCCu, 0x40u);
	io_write8(a0 + 0x12u, 3u);
	io_write8(a0 + 0x26u, 0x40u);
	carry = 0u;
	io_write8(a0 + 0x25u, 2u);
	return carry;
}

void func_052996(uint32_t a0, uint32_t *p_d0, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t d0 = 0;

	d0 = io_read16(a0 + 0x78u);
	func_05299A(a0, &d0, &carry);
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_carry = carry;
}

void func_05299A(uint32_t a0, uint32_t *p_d0, uint32_t *p_carry)
{
	uint16_t d0 = (uint16_t)*p_d0;
	uint32_t carry = *p_carry;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x35u);
	carry = t1 < 0x1Fu;
	if (t1 != 0x1Fu)
	{
		d0 += 0x60u;
		if ((int16_t)d0 > 0x200)
			d0 = 0x200u;
		carry = 0u;
		io_write16(a0 + 0x78u, d0);
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_carry = carry;
}

void func_052A82(uint8_t d0, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = *p_carry;
	uint32_t d0_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint32_t stack = 0;

	if ((io_read8(a0 + 0x22u) & 2u) != 0u)
	{
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		carry = 0u;
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
	}
	else
	{
		if (io_read8(a0 + 0x12u) != 3u)
		{
			stack = d0;
			d0_2 = 9u;
			func_055216(a0, &d0_2, p_d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
			d0_2 = 0xAu;
			func_05524C(a0, &d0_2, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a2, p_a3, &ignored_5, p_a6, &carry);
			io_write16(a0 + 0x64u, 6u);
			io_write16(a0 + 0x66u, 0x15u);
			io_write16(a0 + 0x68u, 0u);
			io_write16(a0 + 0x6Au, 0u);
			*p_a5 = io_read32(a0 + 0xDCu);
			io_write16(a0 + 0x78u, 0u - mem_read16(*p_a5 + 0x78u) + 0x80u);
			func_053D2A(a0, &ignored_7, &carry);
			d0 = (uint8_t)stack;
		}
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x101u);
		io_write8(a0 + 0x26u, d0);
		io_write8(a0 + 0xCCu, d0);
		io_write8(a0 + 0x25u, 2u);
		io_write8(a0 + 0x12u, 3u);
		carry = 0u;
		io_write8(a0 + 0xBu, 0u);
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_carry = carry;
}

void func_052B5E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0;

	if (io_read8(a0 + 0x2Cu) == 4u)
	{
		d0 = (d0 & ~0xFFu) | 0xC0u;
		d2 = func_05209A((uint8_t)d0, d2, a0);
		io_write8(a0 + 0x12u, 7u);
		io_write8(a0 + 0x32u, 0u);
		func_053D3E(a0, &d0, &d1, p_a2, &carry);
	}
	else
	{
		d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
		d1 = (d1 & ~0xFFFFu) | (uint16_t)d0;
		t1 = d0 & 0xE804u;
		carry = 0u;
		d0 = (d0 & ~0xFFFFu) | t1;
		if (t1 == 0u)
		{
			if ((d1 & 0x20u) != 0u)
			{
				io_write8(a0 + 0x23u, io_read8(a0 + 0x23u) & 0x7Fu);
				carry = 0u;
				io_write16(a0 + 0x7Cu, 0u);
				if ((io_read8(a0 + 0x37u) & 0x40u) != 0u && (io_read8(a0 + 0xBu) & 0x10u) == 0u)
				{
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x20u);
					func_0539B2(a0, &d0, &d1, &d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
					func_0539DE(a0, &d0, &d1, &d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
					io_write16(a0 + 0x64u, 6u);
					io_write16(a0 + 0x66u, 0x15u);
					io_write16(a0 + 0x68u, 0u);
					io_write16(a0 + 0x6Au, 0u);
					io_write8(a0 + 0x32u, 4u);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
					d0 = (d0 & ~0xFFFFu) | 0xFE80u;
					func_053CB2(a0, &d0, &d1, &d2, p_d3, p_d4, p_d7, p_a6, &carry);
					io_write8(a0 + 0xBu, 0x10u);
					func_053D2A(a0, &d0, &carry);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x101u);
					carry = func_052C4E(a0);
				}
			}
			else if ((d1 & 8u) != 0u)
			{
				d0 = (d0 & ~0xFFFFu) | (uint16_t)d1;
				if ((d0 & 0x402u) != 0u)
				{
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x100u);
					if (io_read8(a0 + 0x12u) != 7u)
					{
						t2 = d1 & 0x200u;
						d1 = (d1 & ~0xFFFFu) | t2;
						if (t2 == 0u)
						{
							io_write8(a0 + 0xCCu, 0xC0u);
							func_053C5C(a0, &d2, p_d4, p_d6, p_a6);
							d0 = 0xF300E6u;
							func_055532(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, &ignored, p_a3, p_a5, p_a6, &carry);
							io_write8(a0 + 0x12u, 7u);
						}
					}
					io_write8(a0 + 0x26u, 0xC0u);
					io_write8(a0 + 0x25u, 6u);
					io_write8(a0 + 0x32u, 0u);
					func_052C72(a0, &d0, &carry);
				}
				else
				{
					if (io_read8(a0 + 0x12u) != 7u && (d1 & 0x200u) == 0u)
					{
						io_write8(a0 + 0xCCu, 0xC0u);
						func_053B4A(a0, &d2, p_d4, p_d6, p_a6);
						d0 = 0xF300E6u;
						func_055532(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, &ignored, p_a3, p_a5, p_a6, &carry);
						io_write8(a0 + 0x12u, 7u);
						io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x101u);
						io_write8(a0 + 0x32u, 4u);
					}
					io_write8(a0 + 0x26u, 0xC0u);
					io_write8(a0 + 0x25u, 6u);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x100u);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
					d0 = (d0 & ~0xFFFFu) | 0xFE80u;
					func_053CB2(a0, &d0, &d1, &d2, p_d3, p_d4, p_d7, p_a6, &carry);
				}
			}
			else
			{
				d0 = (d0 & ~0xFFFFu) | (uint16_t)d1;
				t3 = d0 & 0x402u;
				carry = 0u;
				d0 = (d0 & ~0xFFFFu) | t3;
				if (t3 != 0u)
				{
					if (io_read8(a0 + 0x12u) == 7u)
					{
						func_052C72(a0, &d0, &carry);
						io_write8(a0 + 0xBu, 0x10u);
						func_053D2A(a0, &d0, &carry);
						io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x101u);
						carry = func_052C4E(a0);
					}
					else if ((d1 & 0x200u) != 0u)
					{
						func_052C72(a0, &d0, &carry);
						io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x100u);
						io_write8(a0 + 0x26u, 0xC0u);
						carry = 0u;
						io_write8(a0 + 0x25u, 6u);
					}
					else
					{
						d0 = 0x14u;
						func_0554D4(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6);
						func_053A0A(a0, &d0, &d1, &d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
						io_write16(a0 + 0x64u, 6u);
						io_write16(a0 + 0x66u, 0x15u);
						io_write16(a0 + 0x68u, 0u);
						io_write16(a0 + 0x6Au, 0u);
						func_052C72(a0, &d0, &carry);
						io_write8(a0 + 0xBu, 0x10u);
						func_053D2A(a0, &d0, &carry);
						io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x101u);
						carry = func_052C4E(a0);
					}
				}
				else if ((d1 & 0x10u) != 0u)
				{
					if ((d1 & 0x200u) == 0u)
					{
						func_053C9C(a0, &d0, &d1, &d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a4, p_a5, p_a6, &carry);
						if (carry)
						{
							if ((io_read8(a0 + 0x23u) & 0x80u) != 0u)
								func_053B02(a0, &d0, &d1, &d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a3, p_a5, p_a6, &carry);
							else
							{
								carry = func_054C78(a0);
								func_052E4E(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
								io_write16(a0 + 0x78u, 0xFF00u);
								io_write16(a0 + 0x64u, 6u);
								io_write16(a0 + 0x66u, 0x15u);
								io_write16(a0 + 0x68u, 0u);
								io_write16(a0 + 0x6Au, 0u);
								io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
								io_write8(a0 + 0xBu, 0x10u);
								func_053D2A(a0, &d0, &carry);
								io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x101u);
								carry = func_052C4E(a0);
							}
						}
						else
						{
							io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x10u);
							func_0556F0(a0, &d0, &d1, &d2, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
						}
					}
				}
				else if ((d1 & 0x40u) != 0u)
				{
					d0 = (d0 & ~0xFFu) | 0xC0u;
					func_052D52((uint8_t)d0, a0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
				}
				else if (io_read8(a0 + 0x12u) == 7u)
				{
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
					d0 = (d0 & ~0xFFFFu) | 0xFE80u;
					func_053CB2(a0, &d0, &d1, &d2, p_d3, p_d4, p_d7, p_a6, &carry);
					io_write8(a0 + 0xBu, 0x10u);
					func_053D2A(a0, &d0, &carry);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x101u);
					carry = func_052C4E(a0);
				}
				else if ((d1 & 0x200u) != 0u)
				{
					d2 = 0x10u;
					*p_d3 = func_053B3C((uint8_t)d2, *p_d3, a0);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x100u);
					io_write8(a0 + 0x26u, 0x40u);
					carry = 0u;
					io_write8(a0 + 0x25u, 2u);
				}
				else
				{
					func_0539B2(a0, &d0, &d1, &d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
					func_0539DE(a0, &d0, &d1, &d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
					io_write16(a0 + 0x64u, 6u);
					io_write16(a0 + 0x66u, 0x15u);
					io_write16(a0 + 0x68u, 0u);
					io_write16(a0 + 0x6Au, 0u);
					io_write8(a0 + 0x32u, 4u);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
					d0 = (d0 & ~0xFFFFu) | 0xFE80u;
					func_053CB2(a0, &d0, &d1, &d2, p_d3, p_d4, p_d7, p_a6, &carry);
					io_write8(a0 + 0xBu, 0x10u);
					func_053D2A(a0, &d0, &carry);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x101u);
					carry = func_052C4E(a0);
				}
			}
		}
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d2 = d2;
	*p_carry = carry;
}

uint32_t func_052C4E(uint32_t a0)
{
	uint32_t carry = 0;

	io_write8(a0 + 0xCCu, 0xC0u);
	io_write8(a0 + 0x12u, 7u);
	io_write8(a0 + 0x26u, 0xC0u);
	carry = 0u;
	io_write8(a0 + 0x25u, 6u);
	return carry;
}

void func_052C72(uint32_t a0, uint32_t *p_d0, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t d0 = 0;
	uint16_t t1 = 0;

	d0 = (uint16_t)(0u - io_read16(a0 + 0x78u));
	func_05299A(a0, &d0, &carry);
	t1 = io_read16(a0 + 0x78u);
	carry = t1 > 0u;
	io_write16(a0 + 0x78u, 0u - t1);
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_carry = carry;
}

void func_052D52(uint8_t d0, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = *p_carry;
	uint32_t d0_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint32_t stack = 0;

	if ((io_read8(a0 + 0x22u) & 2u) != 0u)
	{
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		carry = 0u;
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
	}
	else
	{
		if (io_read8(a0 + 0x12u) != 7u)
		{
			stack = d0;
			d0_2 = 9u;
			func_055216(a0, &d0_2, p_d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
			d0_2 = 0xAu;
			func_05524C(a0, &d0_2, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a2, p_a3, &ignored_5, p_a6, &carry);
			io_write16(a0 + 0x64u, 6u);
			io_write16(a0 + 0x66u, 0x15u);
			io_write16(a0 + 0x68u, 0u);
			io_write16(a0 + 0x6Au, 0u);
			*p_a5 = io_read32(a0 + 0xDCu);
			io_write16(a0 + 0x78u, mem_read16(*p_a5 + 0x78u) + 0x80u);
			func_053D2A(a0, &ignored_7, &carry);
			d0 = (uint8_t)stack;
		}
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x101u);
		io_write8(a0 + 0x26u, d0);
		io_write8(a0 + 0xCCu, d0);
		io_write8(a0 + 0x25u, 6u);
		io_write8(a0 + 0x12u, 7u);
		carry = 0u;
		io_write8(a0 + 0xBu, 0x10u);
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_carry = carry;
}

void func_052E2C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	d0 = (uint16_t)(io_read16(a0 + 0xECu) - 0x22u);
	if (d0 >= 6u)
		d0 = 0u;
	d0 = (uint16_t)(d0 + 0x22u);
	func_0554D4(a0, &d0, p_d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_a6);
	func_055526(a0, &d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a3, p_a5, p_a6, &carry);
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_052E4E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint16_t d0 = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint32_t stack = 0;

	d0 = (uint16_t)(io_read16(a0 + 0xECu) - 0x22u);
	if (d0 >= 6u)
		d0 = 0u;
	stack = d0;
	*p_d0 = 1u;
	func_055216(a0, p_d0, p_d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, p_a2, &ignored_3, &ignored_4, p_a6);
	count = (uint16_t)(stack + 0x22u);
	*p_d1 = 6u;
	func_055500(a0, &count, p_d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_a6);
	func_055526(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a3, p_a5, p_a6, &carry);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_052E82(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0, t3 = 0, t4 = 0;

	if (io_read8(a0 + 0x2Cu) == 4u)
	{
		d0 = (d0 & ~0xFFu) | 0xE0u;
		*p_d2 = func_05209A((uint8_t)d0, *p_d2, a0);
		io_write8(a0 + 0x12u, 8u);
		io_write8(a0 + 0x32u, 0u);
		func_053D3E(a0, &d0, &d1, p_a2, &carry);
	}
	else
	{
		d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
		d1 = (d1 & ~0xFFFFu) | (uint16_t)d0;
		t1 = d0 & 0xE804u;
		carry = 0u;
		d0 = (d0 & ~0xFFFFu) | t1;
		if (t1 == 0u)
		{
			if ((d1 & 0x20u) != 0u)
			{
				if ((io_read8(a0 + 0x37u) & 0x40u) == 0u || (io_read8(a0 + 0xBu) & 0x10u) != 0u)
					func_052400(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
				else
				{
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x20u);
					d0 = 0u;
					func_055216(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, &ignored, &ignored_2, p_a6);
					if (io_read8(a0 + 0x2Cu) != 0u)
					{
						func_0539B2(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
						func_053A38(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
						io_write16(a0 + 0x64u, 6u);
						io_write16(a0 + 0x66u, 0x15u);
						io_write16(a0 + 0x68u, 0u);
						io_write16(a0 + 0x6Au, 0u);
						io_write8(a0 + 0x32u, 4u);
						io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
					}
					else
					{
						func_0539D0(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
						func_052FC8(a0, p_d2, p_d3);
					}
					d0 = (d0 & ~0xFFFFu) | 0xFE80u;
					func_053CB2(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d7, p_a6, &carry);
					func_052F88(a0, &d0, &carry);
				}
			}
			else if ((d1 & 0x10u) != 0u)
			{
				if ((d1 & 0x200u) == 0u)
				{
					t2 = io_read8(a0 + 0x12u);
					carry = t2 < 8u;
					if (t2 != 8u)
					{
						func_053AE8(a0, &d0, &ignored_3, p_d2, &ignored_4, p_d4, &d5, p_d6, &ignored_5, &ignored, &ignored_2, p_a6, &carry);
						io_write8(a0 + 0x2Cu, io_read8(a0 + 0x2Du));
						d0 = (d0 & ~0xFFFFu) | 0x143u;
						func_0554D4(a0, &d0, &ignored_3, p_d2, &ignored_4, p_d4, p_d6, &ignored_5, &ignored, &ignored_2, p_a6);
						d0 = (d0 & ~0xFFFFu) | 0x144u;
						func_05552E(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_6, p_a3, p_a5, p_a6);
						io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x80u);
						func_052F88(a0, &d0, &carry);
						io_write16(a0 + 0x7Au, 0u);
						io_write16(a0 + 0x78u, 0u);
						carry = 0u;
						io_write16(a0 + 0x7Eu, 0u);
						io_write16(a0 + 0x7Cu, 0u);
					}
				}
			}
			else if ((d1 & 8u) != 0u)
			{
				d0 = (d0 & ~0xFFFFu) | (uint16_t)d1;
				if ((d0 & 0x402u) != 0u)
				{
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x100u);
					if (io_read8(a0 + 0x12u) != 8u)
					{
						t3 = d1 & 0x200u;
						d1 = (d1 & ~0xFFFFu) | t3;
						if (t3 == 0u)
						{
							io_write8(a0 + 0xCCu, 0xE0u);
							func_053C5C(a0, p_d2, p_d4, p_d6, p_a6);
							d0 = 0xF700E9u;
							func_055532(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_6, p_a3, p_a5, p_a6, &carry);
							io_write8(a0 + 0x12u, 8u);
						}
					}
					io_write8(a0 + 0x26u, 0xE0u);
					io_write8(a0 + 0x25u, 7u);
					io_write8(a0 + 0x32u, 0u);
					func_052C72(a0, &d0, &carry);
				}
				else
				{
					if (io_read8(a0 + 0x12u) != 8u && (d1 & 0x200u) == 0u)
					{
						io_write8(a0 + 0xCCu, 0xE0u);
						func_053B4A(a0, p_d2, p_d4, p_d6, p_a6);
						d0 = 0xF700E9u;
						func_055532(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_6, p_a3, p_a5, p_a6, &carry);
						io_write8(a0 + 0x12u, 8u);
						io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x101u);
						io_write8(a0 + 0x32u, 4u);
					}
					io_write8(a0 + 0x26u, 0xE0u);
					io_write8(a0 + 0x25u, 7u);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x100u);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
					d0 = (d0 & ~0xFFFFu) | 0xFE80u;
					func_053CB2(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d7, p_a6, &carry);
				}
			}
			else
			{
				d0 = (d0 & ~0xFFFFu) | (uint16_t)d1;
				t4 = d0 & 0x402u;
				d0 = (d0 & ~0xFFFFu) | t4;
				if (t4 != 0u)
				{
					if (io_read8(a0 + 0x2Cu) != 0u)
					{
						if (io_read8(a0 + 0x12u) == 8u)
						{
							func_052C72(a0, &d0, &carry);
							func_052F88(a0, &d0, &carry);
						}
						else if ((d1 & 0x200u) != 0u)
						{
							func_052C72(a0, &d0, &carry);
							io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x100u);
							io_write8(a0 + 0x26u, 0xE0u);
							carry = 0u;
							io_write8(a0 + 0x25u, 7u);
						}
						else
						{
							d0 = 0x14u;
							func_0554D4(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6);
							func_053A56(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
							io_write16(a0 + 0x64u, 6u);
							io_write16(a0 + 0x66u, 0x15u);
							io_write16(a0 + 0x68u, 0u);
							io_write16(a0 + 0x6Au, 0u);
							func_052C72(a0, &d0, &carry);
							func_052F88(a0, &d0, &carry);
						}
					}
					else
					{
						func_0539D0(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
						func_052FC8(a0, p_d2, p_d3);
						func_052C72(a0, &d0, &carry);
						func_052F88(a0, &d0, &carry);
					}
				}
				else if ((d1 & 0x40u) != 0u)
				{
					io_write8(a0 + 0xBu, 0x10u);
					d0 = (d0 & ~0xFFu) | 0xE0u;
					func_052D52((uint8_t)d0, a0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
				}
				else if ((d1 & 0x1000u) != 0u)
				{
					func_0539B2(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
					func_053A38(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
					io_write16(a0 + 0x64u, 6u);
					io_write16(a0 + 0x66u, 0x15u);
					io_write16(a0 + 0x68u, 0u);
					io_write16(a0 + 0x6Au, 0u);
					io_write8(a0 + 0x32u, 4u);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
					d0 = (d0 & ~0xFFFFu) | 0xFE80u;
					func_053CB2(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d7, p_a6, &carry);
					func_052F88(a0, &d0, &carry);
				}
				else if (io_read8(a0 + 0x12u) == 8u)
				{
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
					d0 = (d0 & ~0xFFFFu) | 0xFE80u;
					func_053CB2(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d7, p_a6, &carry);
					func_052F88(a0, &d0, &carry);
				}
				else if ((d1 & 0x200u) != 0u)
				{
					func_052FC8(a0, p_d2, p_d3);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x100u);
					io_write8(a0 + 0x26u, 0xE0u);
					carry = 0u;
					io_write8(a0 + 0x25u, 7u);
				}
				else
				{
					if (io_read8(a0 + 0x2Cu) != 0u)
					{
						func_0539B2(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
						func_053A38(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
						io_write16(a0 + 0x64u, 6u);
						io_write16(a0 + 0x66u, 0x15u);
						io_write16(a0 + 0x68u, 0u);
						io_write16(a0 + 0x6Au, 0u);
						io_write8(a0 + 0x32u, 4u);
						io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
					}
					else
					{
						func_0539D0(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
						func_052FC8(a0, p_d2, p_d3);
					}
					d0 = (d0 & ~0xFFFFu) | 0xFE80u;
					func_053CB2(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d7, p_a6, &carry);
					func_052F88(a0, &d0, &carry);
				}
			}
		}
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_052F88(uint32_t a0, uint32_t *p_d0, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t d0 = 0;

	func_053D2A(a0, &d0, &carry);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x101u);
	io_write8(a0 + 0xBu, 0x10u);
	carry = func_052F98(a0);
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_carry = carry;
}

uint32_t func_052F98(uint32_t a0)
{
	uint32_t carry = 0;

	io_write8(a0 + 0xCCu, 0xE0u);
	io_write8(a0 + 0x12u, 8u);
	io_write8(a0 + 0x26u, 0xE0u);
	carry = 0u;
	io_write8(a0 + 0x25u, 7u);
	return carry;
}

void func_052FC8(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3)
{
	uint32_t d3 = 0;

	*p_d2 = 0x10u;
	d3 = func_053B3C((uint8_t)*p_d2, d3, a0);
	*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
}

void func_0530D4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0, t3 = 0, t4 = 0;

	if (io_read8(a0 + 0x2Cu) == 4u)
	{
		d0 = (d0 & ~0xFFu) | 0x20u;
		*p_d2 = func_05209A((uint8_t)d0, *p_d2, a0);
		io_write8(a0 + 0x12u, 2u);
		io_write8(a0 + 0x32u, 0u);
		func_053D3E(a0, &d0, &d1, p_a2, &carry);
	}
	else
	{
		d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
		d1 = (d1 & ~0xFFFFu) | (uint16_t)d0;
		t1 = d0 & 0xE804u;
		carry = 0u;
		d0 = (d0 & ~0xFFFFu) | t1;
		if (t1 == 0u)
		{
			if ((d1 & 0x20u) != 0u)
			{
				if ((io_read8(a0 + 0x37u) & 0x40u) == 0u || (io_read8(a0 + 0xBu) & 0x10u) == 0u)
					func_052400(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
				else
				{
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x20u);
					d0 = 0u;
					func_055216(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, &ignored, &ignored_2, p_a6);
					if (io_read8(a0 + 0x2Cu) != 0u)
					{
						func_0539B2(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
						func_053A38(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
						io_write16(a0 + 0x64u, 6u);
						io_write16(a0 + 0x66u, 0x15u);
						io_write16(a0 + 0x68u, 0u);
						io_write16(a0 + 0x6Au, 0u);
						io_write8(a0 + 0x32u, 4u);
						io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
					}
					else
					{
						func_0539D0(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
						func_053216(a0, p_d2, p_d3);
					}
					d0 = (d0 & ~0xFFFFu) | 0x180u;
					func_053CB2(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d7, p_a6, &carry);
					func_0531D8(a0, &d0, &carry);
				}
			}
			else if ((d1 & 0x10u) != 0u)
			{
				if ((d1 & 0x200u) == 0u)
				{
					t2 = io_read8(a0 + 0x12u);
					carry = t2 < 2u;
					if (t2 != 2u)
					{
						func_053AE8(a0, &d0, &ignored_3, p_d2, &ignored_4, p_d4, &d5, p_d6, &ignored_5, &ignored, &ignored_2, p_a6, &carry);
						io_write8(a0 + 0x2Cu, io_read8(a0 + 0x2Du));
						d0 = (d0 & ~0xFFFFu) | 0x143u;
						func_0554D4(a0, &d0, &ignored_3, p_d2, &ignored_4, p_d4, p_d6, &ignored_5, &ignored, &ignored_2, p_a6);
						d0 = (d0 & ~0xFFFFu) | 0x144u;
						func_05552E(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_6, p_a3, p_a5, p_a6);
						io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x80u);
						func_0531D8(a0, &d0, &carry);
						io_write16(a0 + 0x7Au, 0u);
						io_write16(a0 + 0x78u, 0u);
						carry = 0u;
						io_write16(a0 + 0x7Eu, 0u);
						io_write16(a0 + 0x7Cu, 0u);
					}
				}
			}
			else if ((d1 & 8u) != 0u)
			{
				d0 = (d0 & ~0xFFFFu) | (uint16_t)d1;
				if ((d0 & 0x402u) != 0u)
				{
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x100u);
					if (io_read8(a0 + 0x12u) != 2u)
					{
						t3 = d1 & 0x200u;
						d1 = (d1 & ~0xFFFFu) | t3;
						if (t3 == 0u)
						{
							io_write8(a0 + 0xCCu, 0x20u);
							func_053C5C(a0, p_d2, p_d4, p_d6, p_a6);
							d0 = 0x10E00FEu;
							func_055532(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_6, p_a3, p_a5, p_a6, &carry);
							io_write8(a0 + 0x12u, 2u);
						}
					}
					io_write8(a0 + 0x26u, 0x20u);
					io_write8(a0 + 0x25u, 1u);
					io_write8(a0 + 0x32u, 0u);
					func_052996(a0, &d0, &carry);
				}
				else
				{
					if (io_read8(a0 + 0x12u) != 2u && (d1 & 0x200u) == 0u)
					{
						io_write8(a0 + 0xCCu, 0x20u);
						func_053B4A(a0, p_d2, p_d4, p_d6, p_a6);
						d0 = 0x10E00FEu;
						func_055532(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_6, p_a3, p_a5, p_a6, &carry);
						io_write8(a0 + 0x12u, 2u);
						io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x101u);
						io_write8(a0 + 0x32u, 4u);
					}
					io_write8(a0 + 0x26u, 0x20u);
					io_write8(a0 + 0x25u, 1u);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x100u);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
					d0 = (d0 & ~0xFFFFu) | 0x180u;
					func_053CB2(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d7, p_a6, &carry);
				}
			}
			else
			{
				d0 = (d0 & ~0xFFFFu) | (uint16_t)d1;
				t4 = d0 & 0x402u;
				d0 = (d0 & ~0xFFFFu) | t4;
				if (t4 != 0u)
				{
					if (io_read8(a0 + 0x2Cu) != 0u)
					{
						if (io_read8(a0 + 0x12u) == 2u)
						{
							func_052996(a0, &d0, &carry);
							func_0531D8(a0, &d0, &carry);
						}
						else if ((d1 & 0x200u) != 0u)
						{
							func_052996(a0, &d0, &carry);
							io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x100u);
							io_write8(a0 + 0x26u, 0x20u);
							carry = 0u;
							io_write8(a0 + 0x25u, 1u);
						}
						else
						{
							d0 = 0x14u;
							func_0554D4(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6);
							func_053A56(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
							io_write16(a0 + 0x64u, 6u);
							io_write16(a0 + 0x66u, 0x15u);
							io_write16(a0 + 0x68u, 0u);
							io_write16(a0 + 0x6Au, 0u);
							func_052996(a0, &d0, &carry);
							func_0531D8(a0, &d0, &carry);
						}
					}
					else
					{
						func_0539D0(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
						func_053216(a0, p_d2, p_d3);
						func_052996(a0, &d0, &carry);
						func_0531D8(a0, &d0, &carry);
					}
				}
				else if ((d1 & 0x40u) != 0u)
				{
					io_write8(a0 + 0xBu, 0u);
					d0 = 0x20u;
					func_052A82((uint8_t)d0, a0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
				}
				else if ((d1 & 0x1000u) != 0u)
				{
					func_0539B2(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
					func_053A38(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
					io_write16(a0 + 0x64u, 6u);
					io_write16(a0 + 0x66u, 0x15u);
					io_write16(a0 + 0x68u, 0u);
					io_write16(a0 + 0x6Au, 0u);
					io_write8(a0 + 0x32u, 4u);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
					d0 = (d0 & ~0xFFFFu) | 0x180u;
					func_053CB2(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d7, p_a6, &carry);
					func_0531D8(a0, &d0, &carry);
				}
				else if (io_read8(a0 + 0x12u) == 2u)
				{
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
					d0 = (d0 & ~0xFFFFu) | 0x180u;
					func_053CB2(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d7, p_a6, &carry);
					func_0531D8(a0, &d0, &carry);
				}
				else if ((d1 & 0x200u) != 0u)
				{
					func_053216(a0, p_d2, p_d3);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x100u);
					io_write8(a0 + 0x26u, 0x20u);
					carry = 0u;
					io_write8(a0 + 0x25u, 1u);
				}
				else
				{
					if (io_read8(a0 + 0x2Cu) != 0u)
					{
						func_0539B2(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
						func_053A38(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
						io_write16(a0 + 0x64u, 6u);
						io_write16(a0 + 0x66u, 0x15u);
						io_write16(a0 + 0x68u, 0u);
						io_write16(a0 + 0x6Au, 0u);
						io_write8(a0 + 0x32u, 4u);
						io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
					}
					else
					{
						func_0539D0(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
						func_053216(a0, p_d2, p_d3);
					}
					d0 = (d0 & ~0xFFFFu) | 0x180u;
					func_053CB2(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d7, p_a6, &carry);
					func_0531D8(a0, &d0, &carry);
				}
			}
		}
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_0531D8(uint32_t a0, uint32_t *p_d0, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t d0 = 0;

	func_053D2A(a0, &d0, &carry);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x101u);
	io_write8(a0 + 0xBu, 0u);
	carry = func_0531E6(a0);
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_carry = carry;
}

uint32_t func_0531E6(uint32_t a0)
{
	uint32_t carry = 0;

	io_write8(a0 + 0xCCu, 0x20u);
	io_write8(a0 + 0x12u, 2u);
	io_write8(a0 + 0x26u, 0x20u);
	carry = 0u;
	io_write8(a0 + 0x25u, 1u);
	return carry;
}

void func_053216(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3)
{
	uint32_t d3 = 0;

	*p_d2 = 0u;
	d3 = func_053B3C((uint8_t)*p_d2, d3, a0);
	*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
}

void func_05331E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0, t3 = 0, t4 = 0;

	if (io_read8(a0 + 0x2Cu) == 4u)
	{
		d0 = (d0 & ~0xFFu) | 0xA0u;
		*p_d2 = func_05209A((uint8_t)d0, *p_d2, a0);
		io_write8(a0 + 0x12u, 6u);
		io_write8(a0 + 0x32u, 0u);
		func_053D3E(a0, &d0, &d1, p_a2, &carry);
	}
	else
	{
		d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
		d1 = (d1 & ~0xFFFFu) | (uint16_t)d0;
		t1 = d0 & 0xE804u;
		carry = 0u;
		d0 = (d0 & ~0xFFFFu) | t1;
		if (t1 == 0u)
		{
			if ((d1 & 0x20u) != 0u)
			{
				if ((io_read8(a0 + 0x37u) & 0x40u) == 0u || (io_read8(a0 + 0xBu) & 0x10u) != 0u)
					func_05283C(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
				else
				{
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x20u);
					d0 = 0u;
					func_055216(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, &ignored, &ignored_2, p_a6);
					if (io_read8(a0 + 0x2Cu) != 0u)
					{
						func_0539B2(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
						func_053A88(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
						io_write16(a0 + 0x64u, 6u);
						io_write16(a0 + 0x66u, 0x15u);
						io_write16(a0 + 0x68u, 0u);
						io_write16(a0 + 0x6Au, 0u);
						io_write8(a0 + 0x32u, 4u);
						io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
					}
					else
					{
						func_0539D0(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
						func_05388E(a0, p_d2, p_d3);
					}
					d0 = (d0 & ~0xFFFFu) | 0xFE80u;
					func_053CB2(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d7, p_a6, &carry);
					func_05342E(a0, &d0, &carry);
				}
			}
			else if ((d1 & 0x10u) != 0u)
			{
				if ((d1 & 0x200u) == 0u)
				{
					t2 = io_read8(a0 + 0x12u);
					carry = t2 < 6u;
					if (t2 != 6u)
					{
						func_053AE8(a0, &d0, &ignored_4, p_d2, &ignored_5, p_d4, &d5, p_d6, &ignored_6, &ignored, &ignored_2, p_a6, &carry);
						io_write8(a0 + 0x2Cu, io_read8(a0 + 0x2Du));
						d0 = (d0 & ~0xFFFFu) | 0x14Bu;
						func_0554D4(a0, &d0, &ignored_4, p_d2, &ignored_5, p_d4, p_d6, &ignored_6, &ignored, &ignored_2, p_a6);
						d0 = (d0 & ~0xFFFFu) | 0x14Cu;
						func_05552E(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_3, p_a3, p_a5, p_a6);
						io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x80u);
						func_05342E(a0, &d0, &carry);
						io_write16(a0 + 0x7Au, 0u);
						io_write16(a0 + 0x78u, 0u);
						carry = 0u;
						io_write16(a0 + 0x7Eu, 0u);
						io_write16(a0 + 0x7Cu, 0u);
					}
				}
			}
			else if ((d1 & 8u) != 0u)
			{
				d0 = (d0 & ~0xFFFFu) | (uint16_t)d1;
				if ((d0 & 0x402u) != 0u)
				{
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x100u);
					if (io_read8(a0 + 0x12u) != 6u)
					{
						t3 = d1 & 0x200u;
						d1 = (d1 & ~0xFFFFu) | t3;
						if (t3 == 0u)
						{
							io_write8(a0 + 0xCCu, 0xA0u);
							func_053C5C(a0, p_d2, p_d4, p_d6, p_a6);
							d0 = 0xEF00E3u;
							func_055532(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_3, p_a3, p_a5, p_a6, &carry);
							io_write8(a0 + 0x12u, 6u);
						}
					}
					io_write8(a0 + 0x26u, 0xA0u);
					io_write8(a0 + 0x25u, 5u);
					io_write8(a0 + 0x32u, 0u);
					func_052C72(a0, &d0, &carry);
				}
				else
				{
					if (io_read8(a0 + 0x12u) != 6u && (d1 & 0x200u) == 0u)
					{
						io_write8(a0 + 0xCCu, 0xA0u);
						if ((io_read8(a0 + 0x23u) & 1u) != 0u)
						{
							func_053BF2(a0, &ignored_7, p_d2, p_d4, p_d6, p_a6);
							io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x100u);
							d0 = 0x17F017Fu;
						}
						else
						{
							func_053B4A(a0, p_d2, p_d4, p_d6, p_a6);
							io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x101u);
							d0 = 0xEF00E3u;
						}
						func_055532(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_3, p_a3, p_a5, p_a6, &carry);
						io_write8(a0 + 0x12u, 6u);
						io_write8(a0 + 0x32u, 4u);
					}
					io_write8(a0 + 0x26u, 0xA0u);
					io_write8(a0 + 0x25u, 5u);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x100u);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
					d0 = (d0 & ~0xFFFFu) | 0xFE80u;
					func_053CB2(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d7, p_a6, &carry);
				}
			}
			else
			{
				d0 = (d0 & ~0xFFFFu) | (uint16_t)d1;
				t4 = d0 & 0x402u;
				d0 = (d0 & ~0xFFFFu) | t4;
				if (t4 != 0u)
				{
					if (io_read8(a0 + 0x2Cu) != 0u)
					{
						if (io_read8(a0 + 0x12u) == 6u)
						{
							func_052C72(a0, &d0, &carry);
							func_05342E(a0, &d0, &carry);
						}
						else if ((d1 & 0x200u) != 0u)
						{
							func_052C72(a0, &d0, &carry);
							io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x100u);
							io_write8(a0 + 0x26u, 0xA0u);
							carry = 0u;
							io_write8(a0 + 0x25u, 5u);
						}
						else
						{
							d0 = 0x14u;
							func_0554D4(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6);
							func_053AA6(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
							io_write16(a0 + 0x64u, 6u);
							io_write16(a0 + 0x66u, 0x15u);
							io_write16(a0 + 0x68u, 0u);
							io_write16(a0 + 0x6Au, 0u);
							func_052C72(a0, &d0, &carry);
							func_05342E(a0, &d0, &carry);
						}
					}
					else
					{
						func_0539D0(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
						func_053544(a0, p_d2, p_d3);
						func_052C72(a0, &d0, &carry);
						func_05342E(a0, &d0, &carry);
					}
				}
				else if ((d1 & 0x40u) != 0u)
				{
					io_write8(a0 + 0xBu, 0x10u);
					d0 = (d0 & ~0xFFu) | 0xA0u;
					func_052D52((uint8_t)d0, a0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
				}
				else if ((d1 & 1u) != 0u)
				{
					if ((d1 & 0x200u) != 0u)
					{
						if ((unk_104300 != 5u || (unk_1060AD & 1u) != 0u) && (io_read8(a0 + 0x36u) & 8u) == 0u)
						{
							io_write8(a0 + 0x26u, 0xC0u);
							carry = 0u;
							io_write8(a0 + 0x25u, 6u);
						}
						else
						{
							io_write8(a0 + 0x26u, 0xA0u);
							carry = 0u;
							io_write8(a0 + 0x25u, 5u);
						}
					}
					else if (io_read8(a0 + 0x2Eu) == 0u)
					{
						io_write16(a0 + 0x78u, 0u);
						func_0554CC(a0, p_d2, p_d4, p_d6, p_a6);
						io_write16(a0 + 0x64u, 6u);
						io_write16(a0 + 0x66u, 0xBu);
						io_write16(a0 + 0x68u, 0u);
						io_write16(a0 + 0x6Au, 0u);
						if ((unk_104300 != 5u || (unk_1060AD & 1u) != 0u) && (io_read8(a0 + 0x36u) & 8u) == 0u)
						{
							d0 = 0x1850182u;
							func_055532(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_3, p_a3, p_a5, p_a6, &carry);
							io_write8(a0 + 0xCCu, 0xC0u);
							io_write8(a0 + 0x26u, 0xC0u);
							io_write8(a0 + 0x25u, 6u);
						}
						else
						{
							d0 = 0x1780175u;
							func_055532(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_3, p_a3, p_a5, p_a6, &carry);
							io_write8(a0 + 0xCCu, 0xA0u);
							io_write8(a0 + 0x26u, 0xA0u);
							io_write8(a0 + 0x25u, 5u);
						}
						io_write8(a0 + 0x12u, 6u);
						carry = 0u;
						io_write8(a0 + 0xBu, 0x10u);
					}
					else
					{
						io_write8(a0 + 0xBu, 0x10u);
						if ((unk_104300 != 5u || (unk_1060AD & 1u) != 0u) && (io_read8(a0 + 0x36u) & 8u) == 0u)
						{
							io_write8(a0 + 0x26u, 0xC0u);
							carry = 0u;
							io_write8(a0 + 0x25u, 6u);
						}
						else
						{
							io_write8(a0 + 0x26u, 0xA0u);
							carry = 0u;
							io_write8(a0 + 0x25u, 5u);
						}
					}
				}
				else if ((d1 & 0x1000u) != 0u)
				{
					func_0539B2(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
					func_053A88(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
					io_write16(a0 + 0x64u, 6u);
					io_write16(a0 + 0x66u, 0x15u);
					io_write16(a0 + 0x68u, 0u);
					io_write16(a0 + 0x6Au, 0u);
					io_write8(a0 + 0x32u, 4u);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
					d0 = (d0 & ~0xFFFFu) | 0xFE80u;
					func_053CB2(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d7, p_a6, &carry);
					func_05342E(a0, &d0, &carry);
				}
				else if (io_read8(a0 + 0x12u) == 6u)
				{
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
					d0 = (d0 & ~0xFFFFu) | 0xFE80u;
					func_053CB2(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d7, p_a6, &carry);
					func_05342E(a0, &d0, &carry);
				}
				else if ((d1 & 0x200u) != 0u)
				{
					func_053544(a0, p_d2, p_d3);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x100u);
					io_write8(a0 + 0x26u, 0xA0u);
					carry = 0u;
					io_write8(a0 + 0x25u, 5u);
				}
				else
				{
					if (io_read8(a0 + 0x2Cu) != 0u)
					{
						func_0539B2(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
						func_053A88(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
						io_write16(a0 + 0x64u, 6u);
						io_write16(a0 + 0x66u, 0x15u);
						io_write16(a0 + 0x68u, 0u);
						io_write16(a0 + 0x6Au, 0u);
						io_write8(a0 + 0x32u, 4u);
						io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
					}
					else
					{
						func_0539D0(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
						func_05388E(a0, p_d2, p_d3);
					}
					d0 = (d0 & ~0xFFFFu) | 0xFE80u;
					func_053CB2(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d7, p_a6, &carry);
					func_05342E(a0, &d0, &carry);
				}
			}
		}
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_05342E(uint32_t a0, uint32_t *p_d0, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t d0 = 0;

	func_053D2A(a0, &d0, &carry);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x101u);
	carry = func_053438(a0);
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_carry = carry;
}

uint32_t func_053438(uint32_t a0)
{
	uint32_t carry = 0;

	io_write8(a0 + 0xCCu, 0xA0u);
	io_write8(a0 + 0x26u, 0xA0u);
	io_write8(a0 + 0x25u, 5u);
	io_write8(a0 + 0x12u, 6u);
	carry = 0u;
	io_write8(a0 + 0xBu, 0x10u);
	return carry;
}

void func_053544(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3)
{
	uint32_t d3 = 0;

	*p_d2 = 0x10u;
	d3 = func_053B3C((uint8_t)*p_d2, d3, a0);
	*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
}

void func_05366C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0, t3 = 0, t4 = 0;

	if (io_read8(a0 + 0x2Cu) == 4u)
	{
		d0 = (d0 & ~0xFFu) | 0x60u;
		*p_d2 = func_05209A((uint8_t)d0, *p_d2, a0);
		io_write8(a0 + 0x12u, 4u);
		io_write8(a0 + 0x32u, 0u);
		func_053D3E(a0, &d0, &d1, p_a2, &carry);
	}
	else
	{
		d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
		d1 = (d1 & ~0xFFFFu) | (uint16_t)d0;
		t1 = d0 & 0xE804u;
		carry = 0u;
		d0 = (d0 & ~0xFFFFu) | t1;
		if (t1 == 0u)
		{
			if ((d1 & 0x20u) != 0u)
			{
				if ((io_read8(a0 + 0x37u) & 0x40u) == 0u || (io_read8(a0 + 0xBu) & 0x10u) == 0u)
					func_05283C(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
				else
				{
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x20u);
					d0 = 0u;
					func_055216(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, &ignored, &ignored_2, p_a6);
					if (io_read8(a0 + 0x2Cu) != 0u)
					{
						func_0539B2(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
						func_053A88(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
						io_write16(a0 + 0x64u, 6u);
						io_write16(a0 + 0x66u, 0x15u);
						io_write16(a0 + 0x68u, 0u);
						io_write16(a0 + 0x6Au, 0u);
						io_write8(a0 + 0x32u, 4u);
						io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
					}
					else
					{
						func_0539D0(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
						func_05388E(a0, p_d2, p_d3);
					}
					d0 = (d0 & ~0xFFFFu) | 0x180u;
					func_053CB2(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d7, p_a6, &carry);
					func_05377C(a0, &d0, &carry);
				}
			}
			else if ((d1 & 0x10u) != 0u)
			{
				if ((d1 & 0x200u) == 0u)
				{
					t2 = io_read8(a0 + 0x12u);
					carry = t2 < 4u;
					if (t2 != 4u)
					{
						func_053AE8(a0, &d0, &ignored_4, p_d2, &ignored_5, p_d4, &d5, p_d6, &ignored_6, &ignored, &ignored_2, p_a6, &carry);
						io_write8(a0 + 0x2Cu, io_read8(a0 + 0x2Du));
						d0 = (d0 & ~0xFFFFu) | 0x14Bu;
						func_0554D4(a0, &d0, &ignored_4, p_d2, &ignored_5, p_d4, p_d6, &ignored_6, &ignored, &ignored_2, p_a6);
						d0 = (d0 & ~0xFFFFu) | 0x14Cu;
						func_05552E(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_3, p_a3, p_a5, p_a6);
						io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x80u);
						func_05377C(a0, &d0, &carry);
						io_write16(a0 + 0x7Au, 0u);
						io_write16(a0 + 0x78u, 0u);
						carry = 0u;
						io_write16(a0 + 0x7Eu, 0u);
						io_write16(a0 + 0x7Cu, 0u);
					}
				}
			}
			else if ((d1 & 8u) != 0u)
			{
				d0 = (d0 & ~0xFFFFu) | (uint16_t)d1;
				if ((d0 & 0x402u) != 0u)
				{
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x100u);
					if (io_read8(a0 + 0x12u) != 4u)
					{
						t3 = d1 & 0x200u;
						d1 = (d1 & ~0xFFFFu) | t3;
						if (t3 == 0u)
						{
							io_write8(a0 + 0xCCu, 0x60u);
							func_053C5C(a0, p_d2, p_d4, p_d6, p_a6);
							d0 = 0x1160104u;
							func_055532(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_3, p_a3, p_a5, p_a6, &carry);
							io_write8(a0 + 0x12u, 4u);
						}
					}
					io_write8(a0 + 0x26u, 0x60u);
					io_write8(a0 + 0x25u, 3u);
					io_write8(a0 + 0x32u, 0u);
					func_052996(a0, &d0, &carry);
				}
				else
				{
					if (io_read8(a0 + 0x12u) != 4u && (d1 & 0x200u) == 0u)
					{
						io_write8(a0 + 0xCCu, 0x60u);
						if ((io_read8(a0 + 0x23u) & 1u) != 0u)
						{
							func_053BF2(a0, &ignored_7, p_d2, p_d4, p_d6, p_a6);
							io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x100u);
							d0 = 0x17C017Cu;
						}
						else
						{
							func_053B4A(a0, p_d2, p_d4, p_d6, p_a6);
							io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x101u);
							d0 = 0x1160104u;
						}
						func_055532(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_3, p_a3, p_a5, p_a6, &carry);
						io_write8(a0 + 0x12u, 4u);
						io_write8(a0 + 0x32u, 4u);
					}
					io_write8(a0 + 0x26u, 0x60u);
					io_write8(a0 + 0x25u, 3u);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x100u);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
					d0 = (d0 & ~0xFFFFu) | 0x180u;
					func_053CB2(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d7, p_a6, &carry);
				}
			}
			else
			{
				d0 = (d0 & ~0xFFFFu) | (uint16_t)d1;
				t4 = d0 & 0x402u;
				d0 = (d0 & ~0xFFFFu) | t4;
				if (t4 != 0u)
				{
					if (io_read8(a0 + 0x2Cu) != 0u)
					{
						if (io_read8(a0 + 0x12u) == 4u)
						{
							func_052996(a0, &d0, &carry);
							func_05377C(a0, &d0, &carry);
						}
						else if ((d1 & 0x200u) != 0u)
						{
							func_052996(a0, &d0, &carry);
							io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x100u);
							io_write8(a0 + 0x26u, 0x60u);
							carry = 0u;
							io_write8(a0 + 0x25u, 4u);
						}
						else
						{
							d0 = 0x14u;
							func_0554D4(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6);
							func_053AA6(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
							io_write16(a0 + 0x64u, 6u);
							io_write16(a0 + 0x66u, 0x15u);
							io_write16(a0 + 0x68u, 0u);
							io_write16(a0 + 0x6Au, 0u);
							func_052996(a0, &d0, &carry);
							func_05377C(a0, &d0, &carry);
						}
					}
					else
					{
						func_0539D0(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
						func_05388E(a0, p_d2, p_d3);
						func_052996(a0, &d0, &carry);
						func_05377C(a0, &d0, &carry);
					}
				}
				else if ((d1 & 0x40u) != 0u)
				{
					io_write8(a0 + 0xBu, 0u);
					d0 = 0x60u;
					func_052A82((uint8_t)d0, a0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
				}
				else if ((d1 & 1u) != 0u)
				{
					if ((d1 & 0x200u) != 0u)
					{
						if ((unk_104300 != 5u || (unk_1060AD & 1u) != 0u) && (io_read8(a0 + 0x36u) & 8u) == 0u)
						{
							io_write8(a0 + 0x26u, 0x40u);
							carry = 0u;
							io_write8(a0 + 0x25u, 2u);
						}
						else
						{
							io_write8(a0 + 0x26u, 0x60u);
							carry = 0u;
							io_write8(a0 + 0x25u, 3u);
						}
					}
					else if (io_read8(a0 + 0x2Eu) == 0u)
					{
						io_write16(a0 + 0x78u, 0u);
						func_0554CC(a0, p_d2, p_d4, p_d6, p_a6);
						io_write16(a0 + 0x64u, 6u);
						io_write16(a0 + 0x66u, 0xBu);
						io_write16(a0 + 0x68u, 0u);
						io_write16(a0 + 0x6Au, 0u);
						if ((unk_104300 != 5u || (unk_1060AD & 1u) != 0u) && (io_read8(a0 + 0x36u) & 8u) == 0u)
						{
							d0 = 0x1850182u;
							func_055532(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_3, p_a3, p_a5, p_a6, &carry);
							io_write8(a0 + 0xCCu, 0x40u);
							io_write8(a0 + 0x26u, 0x40u);
							io_write8(a0 + 0x25u, 2u);
						}
						else
						{
							d0 = 0x1780175u;
							func_055532(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_3, p_a3, p_a5, p_a6, &carry);
							io_write8(a0 + 0xCCu, 0x60u);
							io_write8(a0 + 0x26u, 0x60u);
							io_write8(a0 + 0x25u, 3u);
						}
						io_write8(a0 + 0x12u, 4u);
						carry = 0u;
						io_write8(a0 + 0xBu, 0u);
					}
					else
					{
						io_write8(a0 + 0xBu, 0u);
						if ((unk_104300 != 5u || (unk_1060AD & 1u) != 0u) && (io_read8(a0 + 0x36u) & 8u) == 0u)
						{
							io_write8(a0 + 0x26u, 0x40u);
							carry = 0u;
							io_write8(a0 + 0x25u, 2u);
						}
						else
						{
							io_write8(a0 + 0x26u, 0x60u);
							carry = 0u;
							io_write8(a0 + 0x25u, 3u);
						}
					}
				}
				else if ((d1 & 0x1000u) != 0u)
				{
					func_0539B2(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
					func_053A88(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
					io_write16(a0 + 0x64u, 6u);
					io_write16(a0 + 0x66u, 0x15u);
					io_write16(a0 + 0x68u, 0u);
					io_write16(a0 + 0x6Au, 0u);
					io_write8(a0 + 0x32u, 4u);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
					d0 = (d0 & ~0xFFFFu) | 0x180u;
					func_053CB2(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d7, p_a6, &carry);
					func_05377C(a0, &d0, &carry);
				}
				else if (io_read8(a0 + 0x12u) == 4u)
				{
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
					d0 = (d0 & ~0xFFFFu) | 0x180u;
					func_053CB2(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d7, p_a6, &carry);
					func_05377C(a0, &d0, &carry);
				}
				else if ((d1 & 0x200u) != 0u)
				{
					func_05388E(a0, p_d2, p_d3);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x100u);
					io_write8(a0 + 0x26u, 0x60u);
					carry = 0u;
					io_write8(a0 + 0x25u, 4u);
				}
				else
				{
					if (io_read8(a0 + 0x2Cu) != 0u)
					{
						func_0539B2(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
						func_053A88(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
						io_write16(a0 + 0x64u, 6u);
						io_write16(a0 + 0x66u, 0x15u);
						io_write16(a0 + 0x68u, 0u);
						io_write16(a0 + 0x6Au, 0u);
						io_write8(a0 + 0x32u, 4u);
						io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x80u);
					}
					else
					{
						func_0539D0(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
						func_05388E(a0, p_d2, p_d3);
					}
					d0 = (d0 & ~0xFFFFu) | 0x180u;
					func_053CB2(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d7, p_a6, &carry);
					func_05377C(a0, &d0, &carry);
				}
			}
		}
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_05377C(uint32_t a0, uint32_t *p_d0, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t d0 = 0;

	func_053D2A(a0, &d0, &carry);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x101u);
	carry = func_053786(a0);
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_carry = carry;
}

uint32_t func_053786(uint32_t a0)
{
	uint32_t carry = 0;

	io_write8(a0 + 0xCCu, 0x60u);
	io_write8(a0 + 0x26u, 0x60u);
	io_write8(a0 + 0x25u, 3u);
	io_write8(a0 + 0x12u, 4u);
	carry = 0u;
	io_write8(a0 + 0xBu, 0u);
	return carry;
}

void func_05388E(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3)
{
	uint32_t d3 = 0;

	*p_d2 = 0u;
	d3 = func_053B3C((uint8_t)*p_d2, d3, a0);
	*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
}

void func_0539B2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;

	if ((*p_d1 & 0x80u) != 0u || (io_read8(a0 + 0x2Eu) != 0u && (io_read8(a0 + 0x22u) & 2u) != 0u))
		func_0552D6(a0, p_d0, &d2, &d5, p_a3, p_a5, p_a6);
	else
	{
		*p_d0 = 0u;
		func_055216(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_0539D0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;

	func_054A6A(a0, p_d0, p_d1, &d2, p_d3, p_d4, &d5, p_count_3, p_d7, p_a2, p_a3, p_a5, p_a6);
	io_write8(a0 + 0x75u, 9u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_0539DE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = 0;

	d1 = (d1 & ~0xFFFFu) | io_read16(a0 + 0x22u);
	if (io_read8(a0 + 0x2Cu) != 0u)
		func_053A1A(a0, &d0, &d1, &d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
	else if ((d1 & 0x80u) != 0u)
		func_053B1C(a0);
	else
	{
		d0 = 0x24u;
		if (io_read8(a0 + 0x20u) == 2u && (io_read8(a0 + 0x27u) & 2u) != 0u)
			d0 = (uint8_t)(d0 + 1u);
		func_05524C(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_053A0A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t ignored = 0;

	*p_d1 = (*p_d1 & ~0xFFFFu) | io_read16(a0 + 0x22u);
	if (io_read8(a0 + 0x2Cu) != 0u)
		func_053A1A(a0, p_d0, p_d1, &d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
	else
		func_05022E(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, p_d7, &ignored, p_a3, p_a5, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_053A1A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint16_t t1 = 0;

	if (io_read8(a0 + 0x2Eu) != 0u)
	{
		if ((io_read8(a0 + 0x22u) & 2u) == 0u)
		{
			d0 = (d0 & ~0xFFu) | 0x2Eu;
			func_05524C(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
		}
	}
	else
	{
		t1 = d1 & 0x1000u;
		d1 = (d1 & ~0xFFFFu) | t1;
		if (t1 == 0u)
		{
			func_053AE8(a0, &ignored, &ignored_2, &d2, &ignored_3, p_d4, &d5, p_d6, &ignored_4, &ignored_5, &ignored_6, p_a6, &carry);
			d0 = 0x6E0000u;
			func_055532(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, &ignored_7, p_a3, p_a5, p_a6, &carry);
		}
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_053A38(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = 0;

	d1 = (d1 & ~0xFFFFu) | io_read16(a0 + 0x22u);
	if (io_read8(a0 + 0x2Cu) != 0u)
		func_053A6C(a0, p_d0, &d1, &d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
	else if ((d1 & 0x1000u) == 0u)
	{
		if ((d1 & 0x80u) != 0u)
			func_053B1C(a0);
		else
		{
			*p_d0 = 0x24u;
			func_05524C(a0, p_d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
		}
	}
	*p_d1 = d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_053A56(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t ignored = 0;

	d1 = (d1 & ~0xFFFFu) | io_read16(a0 + 0x22u);
	if (io_read8(a0 + 0x2Cu) != 0u)
		func_053A6C(a0, p_d0, &d1, &d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
	else if ((d1 & 0x1000u) == 0u)
		func_05022E(a0, p_d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, &ignored, p_a3, p_a5, p_a6);
	*p_d1 = d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_053A6C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint16_t t1 = 0;

	if (io_read8(a0 + 0x2Eu) != 0u)
	{
		if ((io_read8(a0 + 0x22u) & 2u) == 0u)
		{
			d0 = (d0 & ~0xFFu) | 0x2Eu;
			func_05524C(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
		}
	}
	else
	{
		t1 = d1 & 0x1000u;
		d1 = (d1 & ~0xFFFFu) | t1;
		if (t1 == 0u)
		{
			func_053AE8(a0, &ignored, &ignored_2, &d2, &ignored_3, p_d4, &d5, p_d6, &ignored_4, &ignored_5, &ignored_6, p_a6, &carry);
			d0 = 0x6A0047u;
			func_055532(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, &ignored_7, p_a3, p_a5, p_a6, &carry);
		}
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_053A88(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = 0;

	d1 = (d1 & ~0xFFFFu) | io_read16(a0 + 0x22u);
	if (io_read8(a0 + 0x2Cu) != 0u)
		func_053ABC(a0, p_d0, &d1, &d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
	else if ((d1 & 0x1000u) == 0u)
	{
		if ((d1 & 0x80u) != 0u)
			func_053B1C(a0);
		else
		{
			*p_d0 = 0x24u;
			func_05524C(a0, p_d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
		}
	}
	*p_d1 = d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_053AA6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t ignored = 0;

	d1 = (d1 & ~0xFFFFu) | io_read16(a0 + 0x22u);
	if (io_read8(a0 + 0x2Cu) != 0u)
		func_053ABC(a0, p_d0, &d1, &d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
	else if ((d1 & 0x1000u) == 0u)
		func_05022E(a0, p_d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, &ignored, p_a3, p_a5, p_a6);
	*p_d1 = d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_053ABC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint16_t t1 = 0;

	if (io_read8(a0 + 0x2Eu) != 0u)
	{
		if ((io_read8(a0 + 0x22u) & 2u) == 0u)
		{
			d0 = (d0 & ~0xFFu) | 0x2Eu;
			func_05524C(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
		}
	}
	else
	{
		t1 = d1 & 0x1000u;
		d1 = (d1 & ~0xFFFFu) | t1;
		if (t1 == 0u)
		{
			func_053AE8(a0, &ignored, &ignored_2, &d2, &ignored_3, p_d4, &d5, p_d6, &ignored_4, &ignored_5, &ignored_6, p_a6, &carry);
			d0 = 0x72004Cu;
			func_055532(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, &ignored_7, p_a3, p_a5, p_a6, &carry);
		}
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_053AE8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;

	d0 = (d0 & ~0xFFu) | io_read8(a0 + 0x75u);
	d0 = (d0 & ~0xFFu) | (uint8_t)(d0 - 1u);
	carry = (uint8_t)d0 < 3u;
	if ((uint8_t)d0 >= 3u)
	{
		carry = 0u;
		if (io_read8(a0 + 0x2Cu) != 0u)
			func_054254(a0, &d0, p_d1, &d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a3, p_a5, p_a6, &carry);
	}
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_053B02(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;

	d0 = (d0 & ~0xFFu) | io_read8(a0 + 0x75u);
	d0 = (d0 & ~0xFFu) | (uint8_t)(d0 - 1u);
	carry = (uint8_t)d0 < 3u;
	if ((uint8_t)d0 >= 3u)
	{
		io_write8(a0 + 0x2Cu, io_read8(a0 + 0x2Du));
		func_054254(a0, &d0, p_d1, &d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a3, p_a5, p_a6, &carry);
	}
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_053B1C(uint32_t a0)
{
	io_write32(a0 + 0xC8u, steve_scripts_36_ADDRESS + (uint16_t)(((io_read16(a0 + 0xECu) - 5u) & 7u) << 2));
	io_write8(a0 + 0x17u, io_read8(a0 + 0xAu));
}

uint32_t func_053B3C(uint8_t d2, uint32_t d3, uint32_t a0)
{
	d3 = (d3 & ~0xFFu) | io_read8(a0 + 0xBu);
	if ((uint8_t)d3 != d2)
		io_write16(a0 + 0x78u, 0u);
	return d3;
}

void func_053B4A(uint32_t a0, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint16_t d1 = 0, d3 = 0;
	uint32_t a1 = 0, d0 = 0, d1_2 = 0, d2_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0;

	d0 = io_read16(a0 + 0xECu);
	d1 = (uint16_t)(d0 - 0x11Eu);
	if (d1 < 8u)
	{
		d2 = (d2 & ~0xFFFFu) | 0xCDu;
		if ((io_read8(a0 + 0x27u) & 2u) != 0u)
			d2 = (d2 & ~0xFFFFu) | 0x12Fu;
		d0 = (uint16_t)(d1 + d2);
	}
	a1 = steve_scripts_81_ADDRESS;
	d2 = (d2 & ~0xFFFFu) | 0x12Fu;
	d3 = 0xCDu;
	if ((io_read8(a0 + 0x27u) & 2u) == 0u && (io_read8(a0 + 0x20u) != 2u || io_read8(a0 + 0xCCu) != 0xE0u))
	{
		a1 = 0x66188u;
		d2 = (d2 & ~0xFFFFu) | 0xCDu;
		d3 = 0x12Fu;
	}
	if ((uint16_t)(d0 - d2) >= 8u)
		d0 = (uint16_t)(d0 - d3 + d2);
	d1_2 = io_read8(a0 + 0xAu);
	stack_C = d0;
	stack_8 = d2;
	stack = a1;
	func_055500(a0, &d0, &d1_2, &ignored, &ignored_2, p_d4, p_count_3, &ignored_3, &ignored_4, &ignored_5, p_a6);
	d2_2 = stack_8;
	io_write32(a0 + 0x48u, stack + (uint16_t)(((stack_C - d2_2 + 1u) & 7u) << 2));
	io_write16(a0 + 0x64u, 8u);
	io_write16(a0 + 0x66u, 0xBu);
	io_write16(a0 + 0x68u, 0u);
	io_write16(a0 + 0x6Au, 0x21u);
	*p_d2 = d2_2;
}

void func_053BF2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint16_t d1 = 0;
	uint32_t d1_2 = 0, d2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0xECu);
	d2 = 0xCDu;
	if ((io_read8(a0 + 0x27u) & 2u) != 0u)
		d2 = 0x12Fu;
	d1 = (uint16_t)(d0 - d2);
	if (d1 < 8u)
		d0 = (d0 & ~0xFFFFu) | (uint16_t)(d1 + 0x11Eu);
	d1_2 = io_read8(a0 + 0xAu);
	func_055500(a0, &d0, &d1_2, &d2, &ignored, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_a6);
	d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0xECu);
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 - 0x11Eu);
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + 1u);
	d0 = d0 & ~0xFFF8u;
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 << 2);
	io_write32(a0 + 0x48u, steve_scripts_74_ADDRESS + (uint16_t)d0);
	io_write16(a0 + 0x64u, 8u);
	io_write16(a0 + 0x66u, 6u);
	io_write16(a0 + 0x68u, 2u);
	io_write16(a0 + 0x6Au, 0x12u);
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_053C5C(uint32_t a0, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint16_t d3 = 0;
	uint32_t d0 = 0, d2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	d0 = io_read16(a0 + 0xECu);
	d2 = 0x12Du;
	d3 = 0xCBu;
	if ((io_read8(a0 + 0x27u) & 2u) == 0u && (io_read8(a0 + 0x2Du) != 2u || io_read8(a0 + 0xCCu) != 0xE0u))
	{
		d2 = 0xCBu;
		d3 = 0x12Du;
	}
	if ((uint16_t)(d0 - d2) >= 2u)
		d0 = (uint16_t)(d0 - d3 + d2);
	func_0554D4(a0, &d0, &ignored, &d2, &ignored_2, p_d4, p_count_3, &ignored_3, &ignored_4, &ignored_5, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_053C9C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t carry = *p_carry;

	if (unk_104300 != 3u)
		func_055CD4(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a4, p_a5, p_a6, &carry);
	else
		func_055D10(a0, &d1, p_d3, p_d4, p_d5, p_d6, p_d7, p_a5, &carry);
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_carry = carry;
}

void func_053CB2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d7, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d3 = *p_d3;
	uint32_t carry = *p_carry;

	if (io_read8(a0 + 0x2Eu) == 0u || (io_read8(a0 + 0x22u) & 2u) == 0u)
	{
		io_write16(a0 + 0x78u, d0);
		func_053CF6(a0, &d0, p_d2, &d3, p_d4, p_d7, p_a6);
		io_write16(a0 + 0x7Cu, 0u);
		d1 = (d1 & ~0xFFFFu) | io_read16(a0 + 0x36u);
		d1 = d1 & ~0xFFF8u;
		d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 - 1u);
		carry = (uint16_t)d1 == 0u;
		if ((uint16_t)d1 == 1u)
		{
			d1 = 0xFE80u;
			func_0561BE(a0, &d1, &carry);
		}
		else if ((uint16_t)d1 == 0u)
		{
			d1 = 0x180u;
			func_0561BE(a0, &d1, &carry);
		}
	}
	else
	{
		carry = 0u;
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x80u);
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_d1 = d1;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_carry = carry;
}

void func_053CF6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d7, uint32_t *p_a6)
{
	uint16_t d0 = (uint16_t)*p_d0;
	uint32_t d3 = *p_d3;
	uint16_t d1 = 0;
	uint32_t d0_2 = 0, ignored = 0;
	uint8_t t1 = 0;

	if ((io_read16(a0 + 0x36u) & 7u) != 4u)
		return;
	t1 = io_read8(a0 + 0x32u);
	io_write8(a0 + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	d0_2 = 0x80u;
	d1 = 0xCu;
	func_059B3E(d1, a0, &d0_2, p_d2, &d3, p_d4, &ignored, p_a6);
	io_write8(a0 + 0x32u, 0xCu);
	*p_d7 = 0x14u;
	*p_a6 = func_00B18C((uint8_t)*p_d7, *p_a6);
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0_2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_053D2A(uint32_t a0, uint32_t *p_d0, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint16_t d0 = 0;

	d0 = (uint16_t)(io_read16(a0 + 0xAEu) + 0x21u);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + d0);
	carry = 0u;
	io_write16(a0 + 0xAEu, 0xFFDFu);
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_carry = carry;
}

void func_053D3E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_a2, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint16_t d0 = 0, d1 = 0;
	uint32_t a1 = 0, a2 = 0;

	d0 = (io_read8(a0 + 0xCCu) >> 3) & 0x1Eu;
	a1 = io_read32(a0 + 0xDCu);
	mem_write32(a1 + 0x40u, a0);
	a2 = data_0483b4_ADDRESS + d0;
	io_write16(a0 + 0x50u, mem_read16(a1 + 0x50u) + (int8_t)DATA8(a2));
	a2++;
	d0 = (uint16_t)(int8_t)DATA8(a2);
	d1 = (uint16_t)(mem_read16(a1 + 0x54u) + d0);
	carry = 0u;
	io_write16(a0 + 0x54u, d1);
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
	*p_a2 = a2;
	*p_carry = carry;
}

void func_053D78(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = *p_carry;
	uint16_t d0 = 0;
	uint32_t a2 = 0, count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	a2 = data_053e22_ADDRESS + ((io_read8(a0 + 0xCCu) >> 2) & 0x3Cu);
	d0 = DATA16(a2);
	a2 += 2u;
	func_053DA0(d0, a0);
	count = DATA16(a2);
	func_0554D4(a0, &count, p_d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_a6);
	func_055526(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a3, p_a5, p_a6, &carry);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_a2 = a2;
	*p_carry = carry;
}

void func_053DA0(uint16_t d0, uint32_t a0)
{
	uint8_t d0_2 = 0;

	if ((d0 & 0x8000u) != 0u)
	{
		io_write8(a0 + 0xBu, (uint8_t)d0);
		io_write8(a0 + 0x83u, io_read8(a0 + 0x83u) | 8u);
		io_write8(a0 + 0x103u, io_read8(a0 + 0x103u) | 8u);
		io_write8(a0 + 0x183u, io_read8(a0 + 0x183u) | 8u);
		io_write8(a0 + 0x203u, io_read8(a0 + 0x203u) | 8u);
		io_write8(a0 + 0x283u, io_read8(a0 + 0x283u) | 8u);
		d0_2 = io_read8(a0 + 0xE4u);
		io_write8(a0 + 0x86u, d0_2);
		io_write8(a0 + 0x106u, d0_2);
		io_write8(a0 + 0x186u, d0_2);
		io_write8(a0 + 0x206u, d0_2);
		io_write8(a0 + 0x286u, d0_2);
		io_write8(a0 + 6u, mem_read8(io_read32(a0 + 0xDCu) + 6u) >> 1);
		return;
	}
	io_write8(a0 + 0xBu, (uint8_t)d0);
	io_write8(a0 + 0x83u, io_read8(a0 + 0x83u) & ~8u);
	io_write8(a0 + 0x103u, io_read8(a0 + 0x103u) & ~8u);
	io_write8(a0 + 0x183u, io_read8(a0 + 0x183u) & ~8u);
	io_write8(a0 + 0x203u, io_read8(a0 + 0x203u) & ~8u);
	io_write8(a0 + 0x283u, io_read8(a0 + 0x283u) & ~8u);
	io_write8(a0 + 6u, io_read8(a0 + 0xE4u));
}

void func_053E62(uint32_t d0, uint32_t a5, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a6)
{
	func_054956(*p_a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, &a5, p_a6);
	func_053E66(a5, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a0, p_a2, p_a6);
}

void func_053E66(uint32_t a5, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a6)
{
	uint32_t carry = 0;
	uint32_t a1 = 0, ignored = 0, ignored_2 = 0;

	a1 = code_table_053e76_ADDRESS;
	*p_d0 = (*p_d0 & ~0xFFu) | io_read8(*p_a0 + 0x75u);
	func_054B5A(a1, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a0, p_a2, &ignored, &ignored_2, &a5, p_a6, &carry);
}

void func_053EAE(uint32_t d0, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d5 = *p_d5;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	d0 = IN_PAGE(d0, io_read8(a0 + 0x75u));
	d0 = LINKED(d0, d0 & 0xFFu);
	d0 = LINKED(d0, (uint16_t)(d0 << 2));
	switch ((uint16_t)d0)
	{
	case 4:
		func_053F10(d0, a0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a5, p_a6);
		break;
	case 0:
		func_054176();
		break;
	case 8:
		func_05424E(a0, &ignored, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, &ignored_2, p_a5, p_a6, &carry);
		break;
	case 12:
	case 16:
	case 40:
	case 44:
		func_0543D2(a0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a5, p_a6);
		break;
	case 20:
		func_0543F8(a0, &ignored, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, &ignored_2, p_a5, p_a6, &carry);
		break;
	case 24:
		func_054410(a0, &ignored, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, &ignored_2, p_a5, p_a6, &carry);
		break;
	case 28:
		func_054434();
		break;
	case 32:
		func_054458(a0, &ignored, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, &ignored_2, p_a5, p_a6, &carry);
		break;
	case 36:
		func_054468(a0, &ignored, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, &ignored_2, p_a5, p_a6, &carry);
		break;
	case 48:
		func_054738(a0);
		break;
	case 52:
		func_054746(a0);
		break;
	case 56:
		func_054752(a0);
		break;
	case 60:
		func_05475E(a0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a5, p_a6);
		break;
	case 64:
		func_05478A(a0);
		break;
	case 68:
		func_05479C(a0);
		break;
	case 72:
		func_0547AE();
		break;
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_053F10(uint32_t d0, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d5 = *p_d5;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	*p_d7 = 1u;
	func_053F16(a0, &d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, &ignored, &ignored_2, p_a5, p_a6, &carry);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_053F14(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;

	*p_d7 = 0u;
	func_053F16(a0, p_d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_053F16(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;
	uint32_t a1 = 0;
	uint32_t jump_target = 0;

	carry = 0u;
	if (io_read8(a0 + 0x17u) != 0u)
		func_054176();
	else
	{
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xEFFFu);
		if ((io_read8(a0 + 0x23u) & 8u) != 0u)
			a1 = code_table_053f7a_ADDRESS;
		else if ((io_read8(a0 + 0x23u) & 0x10u) != 0u)
			a1 = code_table_053f9a_ADDRESS;
		else
			a1 = code_table_053f5a_ADDRESS;
		d0 = IN_PAGE(d0, io_read8(a0 + 0xCCu));
		d0 = (d0 & ~0xFFu) | ((uint8_t)d0 >> 3);
		d0 = LINKED(d0, d0 & 0x1Cu);
		jump_target = DATA32(a1 + (uint16_t)d0);
		switch (jump_target)
		{
		case func_053FBA_ADDRESS:
			func_053FBA(a0, &d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_053FC8_ADDRESS:
			func_053FC8(a0, &d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_053FF4_ADDRESS:
			func_053FF4(a0, &d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_054014_ADDRESS:
			func_054014(a0, &d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_054020_ADDRESS:
			func_054020(a0, &d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_05408E_ADDRESS:
			func_05408E(a0, &d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_05409C_ADDRESS:
			func_05409C(a0, &d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_0540BE_ADDRESS:
			func_0540BE(a0, &d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_0540CA_ADDRESS:
			func_0540CA(a0, &d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_0540D6_ADDRESS:
			func_0540D6(a0, &d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_0540E2_ADDRESS:
			func_0540E2(a0, &d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_0540EE_ADDRESS:
			func_0540EE(a0, &d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_05410E_ADDRESS:
			func_05410E(a0, &d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_054192_ADDRESS:
			func_054192(a0, &d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_05419E_ADDRESS:
			func_05419E(a0, &d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_0541AA_ADDRESS:
			func_0541AA(a0, &d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_0541B6_ADDRESS:
			func_0541B6(a0, &d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_0541C2_ADDRESS:
			func_0541C2(a0, &d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		}
	}
	*p_d0 = d0;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_053FBA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;

	*p_d0 = (*p_d0 & ~0xFFFFu) | 0x140Bu;
	*p_d2 = 0x660042u;
	func_05403E(a0, p_d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_053FC8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;

	d0 = (d0 & ~0xFFFFu) | 0x180Fu;
	*p_d2 = 0x76004Fu;
	d1 = (d1 & ~0xFFFFu) | io_read16(a0 + 0x22u);
	if ((d1 & 1u) == 0u)
		func_05403E(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	else
	{
		d0 = (d0 & ~0xFFFFu) | 0x1910u;
		*p_d2 = 0x7D007Au;
		func_05403E(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void unreached_053fe8(uint32_t d0, uint32_t d1, uint32_t d4, uint32_t d7, uint32_t a0, uint32_t a5)
{
	uint32_t carry = 0;
	uint32_t d2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;

	d0 = (d0 & ~0xFFFFu) | 0x160Du;
	d2 = 0x6E0000u;
	func_05403E(a0, &d0, &d1, &d2, &ignored, &d4, &ignored_2, &ignored_3, &d7, &ignored_4, &ignored_5, &ignored_6, &a5, &ignored_7, &carry);
}

void func_053FF4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;

	d0 = (d0 & ~0xFFFFu) | 0x160Du;
	*p_d2 = 0x6E0000u;
	d1 = (d1 & ~0xFFFFu) | io_read16(a0 + 0x22u);
	if ((d1 & 1u) == 0u)
		func_05403E(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	else
	{
		d0 = (d0 & ~0xFFFFu) | 0x7170u;
		*p_d2 = 0x1850182u;
		func_05403E(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_054014(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;

	*p_d0 = (*p_d0 & ~0xFFFFu) | 0x150Cu;
	*p_d2 = 0x6A0047u;
	func_05403E(a0, p_d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_054020(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;

	d0 = (d0 & ~0xFFFFu) | 0x170Eu;
	*p_d2 = 0x72004Cu;
	d1 = (d1 & ~0xFFFFu) | io_read16(a0 + 0x22u);
	if ((d1 & 1u) == 0u)
		func_05403E(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	else
	{
		d0 = (d0 & ~0xFFFFu) | 0x6D6Cu;
		*p_d2 = 0x1780175u;
		func_05403E(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_05403E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint8_t d7 = (uint8_t)*p_d7;
	uint32_t a5 = *p_a5;
	uint32_t carry = *p_carry;
	uint32_t a5_2 = 0, d0_2 = 0, d7_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0;

	if ((uint8_t)d7 != 0u)
	{
		stack = d2;
		func_0552D6(a0, &ignored_2, &d2, &d5, &ignored_3, &ignored_4, p_a6);
		d0_2 = stack;
		func_055532(a0, &d0_2, p_d1, &d2, p_d3, p_d4, p_d6, &d7_2, &ignored_5, p_a3, &a5_2, p_a6, &carry);
		func_054254(a0, &d0_2, p_d1, &d2, p_d3, p_d4, &d5, p_d6, &d7_2, p_a3, &a5_2, p_a6, &carry);
	}
	else if (io_read8(a0 + 0x2Eu) != 0u)
		func_054A28(a0, &d0_2, p_d1, &d2, p_d3, p_d4, p_d6, &d7_2, p_a2, p_a3, &a5_2, p_a6, &carry);
	else
	{
		carry = func_0595C4(a0);
		if (carry)
		{
			stack = d2;
			func_0552D6(a0, &ignored_2, &d2, &d5, &ignored_3, &ignored_4, p_a6);
			d0_2 = stack;
			func_055532(a0, &d0_2, p_d1, &d2, p_d3, p_d4, p_d6, &d7_2, &ignored_5, p_a3, &a5_2, p_a6, &carry);
			func_054254(a0, &d0_2, p_d1, &d2, p_d3, p_d4, &d5, p_d6, &d7_2, p_a3, &a5_2, p_a6, &carry);
		}
		else
		{
			func_0595DC(a0, &a5, p_a6, &carry);
			if (carry)
			{
				stack = d2;
				func_0552D6(a0, &ignored_2, &d2, &d5, &ignored_3, &ignored_4, p_a6);
				d0_2 = stack;
				func_055532(a0, &d0_2, p_d1, &d2, p_d3, p_d4, p_d6, &d7_2, &ignored_5, p_a3, &a5_2, p_a6, &carry);
				func_054254(a0, &d0_2, p_d1, &d2, p_d3, p_d4, &d5, p_d6, &d7_2, p_a3, &a5_2, p_a6, &carry);
			}
			else
			{
				stack_C = d0;
				stack_8 = a5;
				stack = *p_a6;
				func_054A86(a0, p_d1, &d2, p_d4, &d5, p_d6, &ignored);
				func_054AB2(a0);
				d0_2 = stack_C;
				io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
				io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x200u);
				func_055234(a0, &d0_2, p_d1, &d2, p_d3, p_d4, p_d6, &d7_2, p_a3, &ignored);
				func_054238(a0);
				a5_2 = stack_8;
				*p_a6 = stack;
				func_059290(a0, a5_2, &d0_2, p_d1, &d2, p_d3, p_d4, p_d6, p_a2, p_a4, p_a6, &carry);
			}
		}
	}
	*p_d0 = d0_2;
	*p_d2 = d2;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d7 = d7_2;
	*p_a5 = a5_2;
	*p_carry = carry;
}

void func_05408E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;

	*p_d0 = (*p_d0 & ~0xFFFFu) | 0x4C43u;
	*p_d2 = 0x10A00FBu;
	func_05412C(a0, p_d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_05409C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;

	d0 = (d0 & ~0xFFFFu) | 0x5047u;
	*p_d2 = 0x11A0107u;
	d1 = (d1 & ~0xFFFFu) | io_read16(a0 + 0x22u);
	if ((d1 & 1u) == 0u)
		func_05412C(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	else
	{
		d0 = (d0 & ~0xFFFFu) | 0x4239u;
		*p_d2 = 0xEC00ECu;
		func_05412C(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_0540BE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;

	*p_d0 = (*p_d0 & ~0xFFFFu) | 0x4E45u;
	*p_d2 = 0x1120101u;
	func_05412C(a0, p_d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}
