/**
 *    Name:        game.h
 *    Description: prototypes of the game's functions and the addresses of the code it holds as values
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    30-11-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#ifndef SSRIDERS_GAME_H
#define SSRIDERS_GAME_H

#include "game/support.h"
#include "ram.h"

/* what the code leaves in its registers for later code to read, kept as the game's state (the parts of
   them no routine sets before it reads: decompiler/carried.py) */
extern uint32_t memory_sp;

/* where the code the program holds as values is (handlers it stores and compares), as the game's own
   addresses */
#define func_001000_ADDRESS 0x001000u
#define func_00110E_ADDRESS 0x00110Eu
#define func_0016A8_ADDRESS 0x0016A8u
#define func_0016B8_ADDRESS 0x0016B8u
#define func_0019A4_ADDRESS 0x0019A4u
#define func_008DFE_ADDRESS 0x008DFEu
#define func_009522_ADDRESS 0x009522u
#define func_00B258_ADDRESS 0x00B258u
#define func_00B260_ADDRESS 0x00B260u
#define func_00B29E_ADDRESS 0x00B29Eu
#define func_00B2BA_ADDRESS 0x00B2BAu
#define func_00B2C4_ADDRESS 0x00B2C4u
#define func_00B2D0_ADDRESS 0x00B2D0u
#define func_00B2D8_ADDRESS 0x00B2D8u
#define func_00B308_ADDRESS 0x00B308u
#define func_00B33C_ADDRESS 0x00B33Cu
#define func_00B366_ADDRESS 0x00B366u
#define func_00B370_ADDRESS 0x00B370u
#define func_00B37A_ADDRESS 0x00B37Au
#define func_00B382_ADDRESS 0x00B382u
#define func_00B3B2_ADDRESS 0x00B3B2u
#define func_00B3D0_ADDRESS 0x00B3D0u
#define func_00B3EA_ADDRESS 0x00B3EAu
#define func_00B3F4_ADDRESS 0x00B3F4u
#define func_00B3FE_ADDRESS 0x00B3FEu
#define func_00B406_ADDRESS 0x00B406u
#define func_00B436_ADDRESS 0x00B436u
#define func_00B454_ADDRESS 0x00B454u
#define func_00B46E_ADDRESS 0x00B46Eu
#define func_00B478_ADDRESS 0x00B478u
#define func_00B482_ADDRESS 0x00B482u
#define func_00B48A_ADDRESS 0x00B48Au
#define func_00B4BA_ADDRESS 0x00B4BAu
#define func_00B4D8_ADDRESS 0x00B4D8u
#define func_00B4F2_ADDRESS 0x00B4F2u
#define func_00B4FC_ADDRESS 0x00B4FCu
#define func_00B506_ADDRESS 0x00B506u
#define func_00B50E_ADDRESS 0x00B50Eu
#define func_00B53E_ADDRESS 0x00B53Eu
#define func_00B55C_ADDRESS 0x00B55Cu
#define func_00B576_ADDRESS 0x00B576u
#define func_00B580_ADDRESS 0x00B580u
#define func_00B58A_ADDRESS 0x00B58Au
#define func_00B592_ADDRESS 0x00B592u
#define func_00B95E_ADDRESS 0x00B95Eu
#define func_00B96A_ADDRESS 0x00B96Au
#define func_00B98C_ADDRESS 0x00B98Cu
#define func_00B9AE_ADDRESS 0x00B9AEu
#define func_00B9C2_ADDRESS 0x00B9C2u
#define func_00B9F8_ADDRESS 0x00B9F8u
#define func_00BA00_ADDRESS 0x00BA00u
#define func_00BA1A_ADDRESS 0x00BA1Au
#define func_00BA34_ADDRESS 0x00BA34u
#define func_00BA3E_ADDRESS 0x00BA3Eu
#define func_00BA68_ADDRESS 0x00BA68u
#define func_00BA82_ADDRESS 0x00BA82u
#define func_00BA9C_ADDRESS 0x00BA9Cu
#define func_00BAA6_ADDRESS 0x00BAA6u
#define func_00BAE2_ADDRESS 0x00BAE2u
#define func_00BAEA_ADDRESS 0x00BAEAu
#define func_00BB0A_ADDRESS 0x00BB0Au
#define func_00BB2A_ADDRESS 0x00BB2Au
#define func_00BB34_ADDRESS 0x00BB34u
#define func_00BB5E_ADDRESS 0x00BB5Eu
#define func_00BB78_ADDRESS 0x00BB78u
#define func_00BB92_ADDRESS 0x00BB92u
#define func_00BB9C_ADDRESS 0x00BB9Cu
#define func_00BBC6_ADDRESS 0x00BBC6u
#define func_00BBE0_ADDRESS 0x00BBE0u
#define func_00BBFA_ADDRESS 0x00BBFAu
#define func_00BC04_ADDRESS 0x00BC04u
#define func_00BC2E_ADDRESS 0x00BC2Eu
#define func_00BC48_ADDRESS 0x00BC48u
#define func_00BC62_ADDRESS 0x00BC62u
#define func_00BC6C_ADDRESS 0x00BC6Cu
#define func_00BC96_ADDRESS 0x00BC96u
#define func_00BCB0_ADDRESS 0x00BCB0u
#define func_00BCCA_ADDRESS 0x00BCCAu
#define func_00BCD4_ADDRESS 0x00BCD4u
#define func_00BCFE_ADDRESS 0x00BCFEu
#define func_00BD18_ADDRESS 0x00BD18u
#define func_00BD32_ADDRESS 0x00BD32u
#define func_00BD3C_ADDRESS 0x00BD3Cu
#define func_00BD66_ADDRESS 0x00BD66u
#define func_00BD80_ADDRESS 0x00BD80u
#define func_00BD9A_ADDRESS 0x00BD9Au
#define func_00BDA4_ADDRESS 0x00BDA4u
#define func_00BDCE_ADDRESS 0x00BDCEu
#define func_00BDEC_ADDRESS 0x00BDECu
#define func_00BE0C_ADDRESS 0x00BE0Cu
#define func_00BE16_ADDRESS 0x00BE16u
#define func_00C54A_ADDRESS 0x00C54Au
#define func_00C56A_ADDRESS 0x00C56Au
#define func_00C57C_ADDRESS 0x00C57Cu
#define func_00C5AC_ADDRESS 0x00C5ACu
#define func_00C5DC_ADDRESS 0x00C5DCu
#define func_00C5E2_ADDRESS 0x00C5E2u
#define stream_handler_013652_ADDRESS 0x013652u
#define stream_handler_013668_ADDRESS 0x013668u
#define stream_handler_013688_ADDRESS 0x013688u
#define stream_handler_013690_ADDRESS 0x013690u
#define stream_handler_01369a_ADDRESS 0x01369Au
#define stream_handler_0136a2_ADDRESS 0x0136A2u
#define stream_handler_0136aa_ADDRESS 0x0136AAu
#define stream_handler_0136b2_ADDRESS 0x0136B2u
#define stream_handler_0136ba_ADDRESS 0x0136BAu
#define stream_handler_0136c2_ADDRESS 0x0136C2u
#define stream_handler_0136ca_ADDRESS 0x0136CAu
#define stream_handler_0136d2_ADDRESS 0x0136D2u
#define stream_handler_0136da_ADDRESS 0x0136DAu
#define stream_handler_0136e2_ADDRESS 0x0136E2u
#define stream_handler_0136f4_ADDRESS 0x0136F4u
#define stream_handler_013706_ADDRESS 0x013706u
#define stream_handler_013714_ADDRESS 0x013714u
#define stream_handler_01372a_ADDRESS 0x01372Au
#define stream_handler_013732_ADDRESS 0x013732u
#define stream_handler_01373a_ADDRESS 0x01373Au
#define stream_handler_013742_ADDRESS 0x013742u
#define stream_handler_01374a_ADDRESS 0x01374Au
#define stream_handler_0137c4_ADDRESS 0x0137C4u
#define stream_handler_013818_ADDRESS 0x013818u
#define stream_handler_01382e_ADDRESS 0x01382Eu
#define func_013882_ADDRESS 0x013882u
#define func_0139B8_ADDRESS 0x0139B8u
#define func_0179F8_ADDRESS 0x0179F8u
#define func_017A36_ADDRESS 0x017A36u
#define func_017A54_ADDRESS 0x017A54u
#define func_017A94_ADDRESS 0x017A94u
#define func_017B0E_ADDRESS 0x017B0Eu
#define func_017C6C_ADDRESS 0x017C6Cu
#define func_017CC0_ADDRESS 0x017CC0u
#define func_017CD8_ADDRESS 0x017CD8u
#define func_017CE6_ADDRESS 0x017CE6u
#define func_017D02_ADDRESS 0x017D02u
#define func_017D22_ADDRESS 0x017D22u
#define func_017D78_ADDRESS 0x017D78u
#define func_017D98_ADDRESS 0x017D98u
#define func_017E38_ADDRESS 0x017E38u
#define func_017E58_ADDRESS 0x017E58u
#define func_017E6A_ADDRESS 0x017E6Au
#define func_017E7C_ADDRESS 0x017E7Cu
#define func_017E8E_ADDRESS 0x017E8Eu
#define func_017EA0_ADDRESS 0x017EA0u
#define func_018212_ADDRESS 0x018212u
#define func_018250_ADDRESS 0x018250u
#define func_018274_ADDRESS 0x018274u
#define func_0182CE_ADDRESS 0x0182CEu
#define func_0182E4_ADDRESS 0x0182E4u
#define func_018304_ADDRESS 0x018304u
#define func_01833A_ADDRESS 0x01833Au
#define func_01839C_ADDRESS 0x01839Cu
#define func_01884C_ADDRESS 0x01884Cu
#define func_0188DE_ADDRESS 0x0188DEu
#define func_01897A_ADDRESS 0x01897Au
#define func_0189A4_ADDRESS 0x0189A4u
#define func_0189BC_ADDRESS 0x0189BCu
#define func_0189E4_ADDRESS 0x0189E4u
#define func_018A16_ADDRESS 0x018A16u
#define func_018A26_ADDRESS 0x018A26u
#define func_018A46_ADDRESS 0x018A46u
#define func_018A4E_ADDRESS 0x018A4Eu
#define func_018A64_ADDRESS 0x018A64u
#define func_018A88_ADDRESS 0x018A88u
#define func_018A9C_ADDRESS 0x018A9Cu
#define func_018AB2_ADDRESS 0x018AB2u
#define func_018AD8_ADDRESS 0x018AD8u
#define func_018AEE_ADDRESS 0x018AEEu
#define func_018B14_ADDRESS 0x018B14u
#define func_018E50_ADDRESS 0x018E50u
#define func_018E66_ADDRESS 0x018E66u
#define func_018EA8_ADDRESS 0x018EA8u
#define func_019052_ADDRESS 0x019052u
#define func_01979A_ADDRESS 0x01979Au
#define func_019892_ADDRESS 0x019892u
#define func_01BDBE_ADDRESS 0x01BDBEu
#define func_01BDFC_ADDRESS 0x01BDFCu
#define func_01BF10_ADDRESS 0x01BF10u
#define func_01BFC8_ADDRESS 0x01BFC8u
#define func_01C084_ADDRESS 0x01C084u
#define func_01C140_ADDRESS 0x01C140u
#define func_01C210_ADDRESS 0x01C210u
#define func_01C258_ADDRESS 0x01C258u
#define func_01C28E_ADDRESS 0x01C28Eu
#define func_01C35A_ADDRESS 0x01C35Au
#define func_01C4FC_ADDRESS 0x01C4FCu
#define func_01C4FE_ADDRESS 0x01C4FEu
#define func_01C500_ADDRESS 0x01C500u
#define func_01C574_ADDRESS 0x01C574u
#define func_01C716_ADDRESS 0x01C716u
#define func_01C8C8_ADDRESS 0x01C8C8u
#define func_01C8F4_ADDRESS 0x01C8F4u
#define func_01C96A_ADDRESS 0x01C96Au
#define func_01CA3C_ADDRESS 0x01CA3Cu
#define func_01CAF8_ADDRESS 0x01CAF8u
#define func_01CBD8_ADDRESS 0x01CBD8u
#define func_01CD82_ADDRESS 0x01CD82u
#define func_01CFF2_ADDRESS 0x01CFF2u
#define func_01D21C_ADDRESS 0x01D21Cu
#define func_01D366_ADDRESS 0x01D366u
#define func_01D4AE_ADDRESS 0x01D4AEu
#define func_01D63A_ADDRESS 0x01D63Au
#define func_01D6E8_ADDRESS 0x01D6E8u
#define func_01D816_ADDRESS 0x01D816u
#define func_01D894_ADDRESS 0x01D894u
#define func_01DADE_ADDRESS 0x01DADEu
#define func_01DB96_ADDRESS 0x01DB96u
#define func_01DCCA_ADDRESS 0x01DCCAu
#define func_01DDA0_ADDRESS 0x01DDA0u
#define func_01DE08_ADDRESS 0x01DE08u
#define func_01DF1A_ADDRESS 0x01DF1Au
#define func_01DF92_ADDRESS 0x01DF92u
#define func_01E04E_ADDRESS 0x01E04Eu
#define func_01E0D8_ADDRESS 0x01E0D8u
#define func_01E1CE_ADDRESS 0x01E1CEu
#define func_01E582_ADDRESS 0x01E582u
#define func_01E668_ADDRESS 0x01E668u
#define func_01E6B8_ADDRESS 0x01E6B8u
#define func_01E9C6_ADDRESS 0x01E9C6u
#define func_01EA96_ADDRESS 0x01EA96u
#define func_01ECEE_ADDRESS 0x01ECEEu
#define func_01EE92_ADDRESS 0x01EE92u
#define func_01F070_ADDRESS 0x01F070u
#define func_01F1B2_ADDRESS 0x01F1B2u
#define func_01F2F2_ADDRESS 0x01F2F2u
#define func_01F4BE_ADDRESS 0x01F4BEu
#define func_01F55E_ADDRESS 0x01F55Eu
#define func_01F66E_ADDRESS 0x01F66Eu
#define func_01F6DE_ADDRESS 0x01F6DEu
#define func_01F930_ADDRESS 0x01F930u
#define func_01F9E8_ADDRESS 0x01F9E8u
#define func_01FB10_ADDRESS 0x01FB10u
#define func_01FB54_ADDRESS 0x01FB54u
#define func_01FBC0_ADDRESS 0x01FBC0u
#define func_01FC92_ADDRESS 0x01FC92u
#define func_01FCF6_ADDRESS 0x01FCF6u
#define func_01FDDE_ADDRESS 0x01FDDEu
#define func_01FED8_ADDRESS 0x01FED8u
#define func_01FF74_ADDRESS 0x01FF74u
#define func_01FFCE_ADDRESS 0x01FFCEu
#define func_02003A_ADDRESS 0x02003Au
#define func_0203AA_ADDRESS 0x0203AAu
#define func_0204E4_ADDRESS 0x0204E4u
#define func_0205C6_ADDRESS 0x0205C6u
#define func_0205F4_ADDRESS 0x0205F4u
#define func_0206A4_ADDRESS 0x0206A4u
#define func_020738_ADDRESS 0x020738u
#define func_0207E0_ADDRESS 0x0207E0u
#define func_020888_ADDRESS 0x020888u
#define func_020930_ADDRESS 0x020930u
#define func_02097E_ADDRESS 0x02097Eu
#define func_0209AE_ADDRESS 0x0209AEu
#define func_0209E0_ADDRESS 0x0209E0u
#define func_020A12_ADDRESS 0x020A12u
#define func_020ABE_ADDRESS 0x020ABEu
#define func_020E76_ADDRESS 0x020E76u
#define func_020F3E_ADDRESS 0x020F3Eu
#define func_02153E_ADDRESS 0x02153Eu
#define func_02164A_ADDRESS 0x02164Au
#define func_021704_ADDRESS 0x021704u
#define func_021742_ADDRESS 0x021742u
#define func_021776_ADDRESS 0x021776u
#define func_0217FA_ADDRESS 0x0217FAu
#define func_021826_ADDRESS 0x021826u
#define func_02189A_ADDRESS 0x02189Au
#define func_0218E4_ADDRESS 0x0218E4u
#define func_02192E_ADDRESS 0x02192Eu
#define func_02194A_ADDRESS 0x02194Au
#define func_021A72_ADDRESS 0x021A72u
#define func_02215C_ADDRESS 0x02215Cu
#define func_0221C2_ADDRESS 0x0221C2u
#define func_0222AA_ADDRESS 0x0222AAu
#define func_022D3E_ADDRESS 0x022D3Eu
#define func_022DE0_ADDRESS 0x022DE0u
#define func_022E88_ADDRESS 0x022E88u
#define func_022F22_ADDRESS 0x022F22u
#define func_022F78_ADDRESS 0x022F78u
#define func_022FA8_ADDRESS 0x022FA8u
#define func_02306C_ADDRESS 0x02306Cu
#define func_023580_ADDRESS 0x023580u
#define func_0235AC_ADDRESS 0x0235ACu
#define func_0235D8_ADDRESS 0x0235D8u
#define func_023620_ADDRESS 0x023620u
#define func_02364C_ADDRESS 0x02364Cu
#define func_023678_ADDRESS 0x023678u
#define func_0236A4_ADDRESS 0x0236A4u
#define func_0236D0_ADDRESS 0x0236D0u
#define func_0236FC_ADDRESS 0x0236FCu
#define func_023728_ADDRESS 0x023728u
#define func_02394C_ADDRESS 0x02394Cu
#define func_023992_ADDRESS 0x023992u
#define func_0239FE_ADDRESS 0x0239FEu
#define func_023A26_ADDRESS 0x023A26u
#define func_023A2E_ADDRESS 0x023A2Eu
#define func_023A72_ADDRESS 0x023A72u
#define func_023A98_ADDRESS 0x023A98u
#define func_023AE4_ADDRESS 0x023AE4u
#define func_023AF0_ADDRESS 0x023AF0u
#define func_023B32_ADDRESS 0x023B32u
#define func_023B6C_ADDRESS 0x023B6Cu
#define func_023B80_ADDRESS 0x023B80u
#define func_023BB2_ADDRESS 0x023BB2u
#define func_023CD4_ADDRESS 0x023CD4u
#define func_023D20_ADDRESS 0x023D20u
#define stream_handler_023d3c_ADDRESS 0x023D3Cu
#define stream_handler_023db0_ADDRESS 0x023DB0u
#define stream_handler_023db4_ADDRESS 0x023DB4u
#define stream_handler_023dba_ADDRESS 0x023DBAu
#define func_023DC0_ADDRESS 0x023DC0u
#define func_023DDA_ADDRESS 0x023DDAu
#define func_023DFA_ADDRESS 0x023DFAu
#define func_023E16_ADDRESS 0x023E16u
#define func_023E32_ADDRESS 0x023E32u
#define func_023E62_ADDRESS 0x023E62u
#define func_023FEC_ADDRESS 0x023FECu
#define func_024008_ADDRESS 0x024008u
#define func_0240AC_ADDRESS 0x0240ACu
#define func_0240C0_ADDRESS 0x0240C0u
#define func_0240D4_ADDRESS 0x0240D4u
#define func_024150_ADDRESS 0x024150u
#define func_024164_ADDRESS 0x024164u
#define func_0241BA_ADDRESS 0x0241BAu
#define func_0241C6_ADDRESS 0x0241C6u
#define func_0242B4_ADDRESS 0x0242B4u
#define func_0242CA_ADDRESS 0x0242CAu
#define func_02430A_ADDRESS 0x02430Au
#define func_024320_ADDRESS 0x024320u
#define func_024354_ADDRESS 0x024354u
#define func_02436E_ADDRESS 0x02436Eu
#define func_024398_ADDRESS 0x024398u
#define func_0243C2_ADDRESS 0x0243C2u
#define func_0243E2_ADDRESS 0x0243E2u
#define func_024402_ADDRESS 0x024402u
#define func_0244F6_ADDRESS 0x0244F6u
#define func_02459C_ADDRESS 0x02459Cu
#define func_02465C_ADDRESS 0x02465Cu
#define func_024676_ADDRESS 0x024676u
#define func_0246A0_ADDRESS 0x0246A0u
#define func_0246E8_ADDRESS 0x0246E8u
#define stream_handler_0247fa_ADDRESS 0x0247FAu
#define func_024818_ADDRESS 0x024818u
#define func_02497E_ADDRESS 0x02497Eu
#define func_0249C2_ADDRESS 0x0249C2u
#define func_0249D8_ADDRESS 0x0249D8u
#define func_0249EE_ADDRESS 0x0249EEu
#define func_024A0E_ADDRESS 0x024A0Eu
#define func_024A2E_ADDRESS 0x024A2Eu
#define func_024B84_ADDRESS 0x024B84u
#define func_024BCC_ADDRESS 0x024BCCu
#define func_024C44_ADDRESS 0x024C44u
#define func_024CA0_ADDRESS 0x024CA0u
#define func_024CEA_ADDRESS 0x024CEAu
#define func_024D16_ADDRESS 0x024D16u
#define func_024D42_ADDRESS 0x024D42u
#define func_024F80_ADDRESS 0x024F80u
#define func_0250D6_ADDRESS 0x0250D6u
#define func_025248_ADDRESS 0x025248u
#define func_025260_ADDRESS 0x025260u
#define func_025458_ADDRESS 0x025458u
#define func_0254D0_ADDRESS 0x0254D0u
#define func_025530_ADDRESS 0x025530u
#define func_025590_ADDRESS 0x025590u
#define func_0255F0_ADDRESS 0x0255F0u
#define func_025650_ADDRESS 0x025650u
#define func_025668_ADDRESS 0x025668u
#define func_02583E_ADDRESS 0x02583Eu
#define func_02585E_ADDRESS 0x02585Eu
#define func_025910_ADDRESS 0x025910u
#define func_02592C_ADDRESS 0x02592Cu
#define func_02595C_ADDRESS 0x02595Cu
#define func_025978_ADDRESS 0x025978u
#define stream_handler_025a44_ADDRESS 0x025A44u
#define stream_handler_025a4c_ADDRESS 0x025A4Cu
#define stream_handler_025a5a_ADDRESS 0x025A5Au
#define func_025A60_ADDRESS 0x025A60u
#define func_025A7C_ADDRESS 0x025A7Cu
#define func_025A98_ADDRESS 0x025A98u
#define func_025BBC_ADDRESS 0x025BBCu
#define func_025BD4_ADDRESS 0x025BD4u
#define func_025BEC_ADDRESS 0x025BECu
#define func_025C04_ADDRESS 0x025C04u
#define func_025C1C_ADDRESS 0x025C1Cu
#define func_025C34_ADDRESS 0x025C34u
#define func_025C4C_ADDRESS 0x025C4Cu
#define func_025DD8_ADDRESS 0x025DD8u
#define func_025DE6_ADDRESS 0x025DE6u
#define func_025E14_ADDRESS 0x025E14u
#define func_025E48_ADDRESS 0x025E48u
#define func_026062_ADDRESS 0x026062u
#define stream_handler_0260dc_ADDRESS 0x0260DCu
#define func_0260E4_ADDRESS 0x0260E4u
#define func_026268_ADDRESS 0x026268u
#define func_026322_ADDRESS 0x026322u
#define func_0263A0_ADDRESS 0x0263A0u
#define func_0263B4_ADDRESS 0x0263B4u
#define func_0263F6_ADDRESS 0x0263F6u
#define func_026430_ADDRESS 0x026430u
#define func_0265AE_ADDRESS 0x0265AEu
#define func_0267A2_ADDRESS 0x0267A2u
#define stream_handler_026908_ADDRESS 0x026908u
#define func_0269BE_ADDRESS 0x0269BEu
#define func_026B46_ADDRESS 0x026B46u
#define func_026C62_ADDRESS 0x026C62u
#define func_026D3E_ADDRESS 0x026D3Eu
#define func_026DFA_ADDRESS 0x026DFAu
#define func_026E82_ADDRESS 0x026E82u
#define func_02730A_ADDRESS 0x02730Au
#define func_02739C_ADDRESS 0x02739Cu
#define func_0273B4_ADDRESS 0x0273B4u
#define func_0273C8_ADDRESS 0x0273C8u
#define func_0273DC_ADDRESS 0x0273DCu
#define func_0273F0_ADDRESS 0x0273F0u
#define func_027404_ADDRESS 0x027404u
#define func_027418_ADDRESS 0x027418u
#define func_02742C_ADDRESS 0x02742Cu
#define func_027440_ADDRESS 0x027440u
#define func_02756C_ADDRESS 0x02756Cu
#define func_027584_ADDRESS 0x027584u
#define func_0277E2_ADDRESS 0x0277E2u
#define func_027852_ADDRESS 0x027852u
#define func_02792E_ADDRESS 0x02792Eu
#define stream_handler_028506_ADDRESS 0x028506u
#define stream_handler_028580_ADDRESS 0x028580u
#define stream_handler_02859a_ADDRESS 0x02859Au
#define func_028624_ADDRESS 0x028624u
#define func_028676_ADDRESS 0x028676u
#define func_028692_ADDRESS 0x028692u
#define func_028788_ADDRESS 0x028788u
#define stream_handler_028bd0_ADDRESS 0x028BD0u
#define stream_handler_028bd6_ADDRESS 0x028BD6u
#define func_028C0C_ADDRESS 0x028C0Cu
#define func_028C3C_ADDRESS 0x028C3Cu
#define func_028D7C_ADDRESS 0x028D7Cu
#define func_028EE4_ADDRESS 0x028EE4u
#define func_028F8C_ADDRESS 0x028F8Cu
#define func_028FF8_ADDRESS 0x028FF8u
#define func_029028_ADDRESS 0x029028u
#define func_029040_ADDRESS 0x029040u
#define func_029166_ADDRESS 0x029166u
#define func_0291B8_ADDRESS 0x0291B8u
#define func_0292A6_ADDRESS 0x0292A6u
#define func_0299C2_ADDRESS 0x0299C2u
#define func_029ADC_ADDRESS 0x029ADCu
#define func_02B17C_ADDRESS 0x02B17Cu
#define stream_handler_02b314_ADDRESS 0x02B314u
#define func_02B332_ADDRESS 0x02B332u
#define func_040FE2_ADDRESS 0x040FE2u
#define func_041038_ADDRESS 0x041038u
#define func_04106E_ADDRESS 0x04106Eu
#define func_0410A6_ADDRESS 0x0410A6u
#define func_0410DE_ADDRESS 0x0410DEu
#define func_041144_ADDRESS 0x041144u
#define func_041168_ADDRESS 0x041168u
#define func_04120A_ADDRESS 0x04120Au
#define func_041256_ADDRESS 0x041256u
#define func_0413A8_ADDRESS 0x0413A8u
#define func_0413C6_ADDRESS 0x0413C6u
#define func_0413E4_ADDRESS 0x0413E4u
#define func_0414E8_ADDRESS 0x0414E8u
#define func_04157E_ADDRESS 0x04157Eu
#define func_041618_ADDRESS 0x041618u
#define func_0416A6_ADDRESS 0x0416A6u
#define func_0419F8_ADDRESS 0x0419F8u
#define func_041A5A_ADDRESS 0x041A5Au
#define func_041AE2_ADDRESS 0x041AE2u
#define func_041BB2_ADDRESS 0x041BB2u
#define func_041BF6_ADDRESS 0x041BF6u
#define func_041C62_ADDRESS 0x041C62u
#define func_041CBE_ADDRESS 0x041CBEu
#define func_041D66_ADDRESS 0x041D66u
#define func_041E1A_ADDRESS 0x041E1Au
#define func_041E74_ADDRESS 0x041E74u
#define func_041FFA_ADDRESS 0x041FFAu
#define func_042134_ADDRESS 0x042134u
#define func_04222E_ADDRESS 0x04222Eu
#define func_042294_ADDRESS 0x042294u
#define func_0422B0_ADDRESS 0x0422B0u
#define func_04233C_ADDRESS 0x04233Cu
#define func_04238C_ADDRESS 0x04238Cu
#define func_0423B0_ADDRESS 0x0423B0u
#define func_042400_ADDRESS 0x042400u
#define func_042570_ADDRESS 0x042570u
#define func_0425C4_ADDRESS 0x0425C4u
#define func_0426C8_ADDRESS 0x0426C8u
#define func_04278C_ADDRESS 0x04278Cu
#define func_042968_ADDRESS 0x042968u
#define func_042A62_ADDRESS 0x042A62u
#define func_042AAA_ADDRESS 0x042AAAu
#define func_0449EC_ADDRESS 0x0449ECu
#define func_044AB4_ADDRESS 0x044AB4u
#define func_044AFC_ADDRESS 0x044AFCu
#define func_044B6A_ADDRESS 0x044B6Au
#define func_044CD6_ADDRESS 0x044CD6u
#define func_0456F6_ADDRESS 0x0456F6u
#define func_045702_ADDRESS 0x045702u
#define func_045736_ADDRESS 0x045736u
#define func_045786_ADDRESS 0x045786u
#define func_0457E4_ADDRESS 0x0457E4u
#define func_045808_ADDRESS 0x045808u
#define func_045830_ADDRESS 0x045830u
#define func_045842_ADDRESS 0x045842u
#define func_045858_ADDRESS 0x045858u
#define func_04588C_ADDRESS 0x04588Cu
#define func_0458AA_ADDRESS 0x0458AAu
#define func_0458BA_ADDRESS 0x0458BAu
#define func_0458CC_ADDRESS 0x0458CCu
#define func_0458DA_ADDRESS 0x0458DAu
#define func_045904_ADDRESS 0x045904u
#define func_045920_ADDRESS 0x045920u
#define func_045958_ADDRESS 0x045958u
#define func_04599A_ADDRESS 0x04599Au
#define func_0459AA_ADDRESS 0x0459AAu
#define func_0490E6_ADDRESS 0x0490E6u
#define func_04AF92_ADDRESS 0x04AF92u
#define func_04B894_ADDRESS 0x04B894u
#define func_04E25A_ADDRESS 0x04E25Au
#define func_04E278_ADDRESS 0x04E278u
#define func_04E280_ADDRESS 0x04E280u
#define func_04E292_ADDRESS 0x04E292u
#define func_04E2B4_ADDRESS 0x04E2B4u
#define func_04E2EE_ADDRESS 0x04E2EEu
#define func_04E2F0_ADDRESS 0x04E2F0u
#define func_04E302_ADDRESS 0x04E302u
#define func_04E30C_ADDRESS 0x04E30Cu
#define func_04E316_ADDRESS 0x04E316u
#define func_04E33C_ADDRESS 0x04E33Cu
#define func_04E346_ADDRESS 0x04E346u
#define func_04E350_ADDRESS 0x04E350u
#define func_04E362_ADDRESS 0x04E362u
#define func_04E374_ADDRESS 0x04E374u
#define func_04E37E_ADDRESS 0x04E37Eu
#define func_04E388_ADDRESS 0x04E388u
#define func_04E3A0_ADDRESS 0x04E3A0u
#define func_04E3AA_ADDRESS 0x04E3AAu
#define func_04E3B4_ADDRESS 0x04E3B4u
#define func_04E3C6_ADDRESS 0x04E3C6u
#define func_04E3D8_ADDRESS 0x04E3D8u
#define func_04E3E2_ADDRESS 0x04E3E2u
#define func_04E5DE_ADDRESS 0x04E5DEu
#define func_04E5F8_ADDRESS 0x04E5F8u
#define func_04E608_ADDRESS 0x04E608u
#define func_04E630_ADDRESS 0x04E630u
#define func_04EA60_ADDRESS 0x04EA60u
#define func_04EAA2_ADDRESS 0x04EAA2u
#define func_04EB8E_ADDRESS 0x04EB8Eu
#define func_04EBCA_ADDRESS 0x04EBCAu
#define func_04EC98_ADDRESS 0x04EC98u
#define func_04ECD0_ADDRESS 0x04ECD0u
#define func_04ED2C_ADDRESS 0x04ED2Cu
#define func_04ED6A_ADDRESS 0x04ED6Au
#define func_04EDF4_ADDRESS 0x04EDF4u
#define func_04EE32_ADDRESS 0x04EE32u
#define func_04EF2C_ADDRESS 0x04EF2Cu
#define func_04EF66_ADDRESS 0x04EF66u
#define func_04F078_ADDRESS 0x04F078u
#define func_04F124_ADDRESS 0x04F124u
#define func_04F30E_ADDRESS 0x04F30Eu
#define func_04F316_ADDRESS 0x04F316u
#define func_04F32C_ADDRESS 0x04F32Cu
#define func_04F346_ADDRESS 0x04F346u
#define func_04F462_ADDRESS 0x04F462u
#define func_04F528_ADDRESS 0x04F528u
#define func_04F538_ADDRESS 0x04F538u
#define func_04F552_ADDRESS 0x04F552u
#define func_04F5AE_ADDRESS 0x04F5AEu
#define func_04FF58_ADDRESS 0x04FF58u
#define func_05016C_ADDRESS 0x05016Cu
#define func_0501C4_ADDRESS 0x0501C4u
#define func_05026A_ADDRESS 0x05026Au
#define func_050852_ADDRESS 0x050852u
#define func_0508A2_ADDRESS 0x0508A2u
#define func_0508EE_ADDRESS 0x0508EEu
#define func_050924_ADDRESS 0x050924u
#define func_0509DE_ADDRESS 0x0509DEu
#define func_050C6C_ADDRESS 0x050C6Cu
#define func_050CFE_ADDRESS 0x050CFEu
#define func_050DCC_ADDRESS 0x050DCCu
#define func_051FA0_ADDRESS 0x051FA0u
#define func_05221A_ADDRESS 0x05221Au
#define func_052534_ADDRESS 0x052534u
#define func_052884_ADDRESS 0x052884u
#define func_052B5E_ADDRESS 0x052B5Eu
#define func_052E82_ADDRESS 0x052E82u
#define func_0530D4_ADDRESS 0x0530D4u
#define func_05331E_ADDRESS 0x05331Eu
#define func_05366C_ADDRESS 0x05366Cu
#define func_053F14_ADDRESS 0x053F14u
#define func_053FBA_ADDRESS 0x053FBAu
#define func_053FC8_ADDRESS 0x053FC8u
#define func_053FF4_ADDRESS 0x053FF4u
#define func_054014_ADDRESS 0x054014u
#define func_054020_ADDRESS 0x054020u
#define func_05408E_ADDRESS 0x05408Eu
#define func_05409C_ADDRESS 0x05409Cu
#define func_0540BE_ADDRESS 0x0540BEu
#define func_0540CA_ADDRESS 0x0540CAu
#define func_0540D6_ADDRESS 0x0540D6u
#define func_0540E2_ADDRESS 0x0540E2u
#define func_0540EE_ADDRESS 0x0540EEu
#define func_05410E_ADDRESS 0x05410Eu
#define func_054176_ADDRESS 0x054176u
#define func_054192_ADDRESS 0x054192u
#define func_05419E_ADDRESS 0x05419Eu
#define func_0541AA_ADDRESS 0x0541AAu
#define func_0541B6_ADDRESS 0x0541B6u
#define func_0541C2_ADDRESS 0x0541C2u
#define func_05424E_ADDRESS 0x05424Eu
#define func_05428E_ADDRESS 0x05428Eu
#define func_054306_ADDRESS 0x054306u
#define func_0543F8_ADDRESS 0x0543F8u
#define func_054410_ADDRESS 0x054410u
#define func_054436_ADDRESS 0x054436u
#define func_054458_ADDRESS 0x054458u
#define func_054468_ADDRESS 0x054468u
#define func_054496_ADDRESS 0x054496u
#define func_054568_ADDRESS 0x054568u
#define func_0545EC_ADDRESS 0x0545ECu
#define func_054692_ADDRESS 0x054692u
#define func_054B5A_ADDRESS 0x054B5Au
#define func_054C26_ADDRESS 0x054C26u
#define func_054C34_ADDRESS 0x054C34u
#define func_054C94_ADDRESS 0x054C94u
#define func_054CA0_ADDRESS 0x054CA0u
#define func_054D2A_ADDRESS 0x054D2Au
#define func_054D80_ADDRESS 0x054D80u
#define func_054D8C_ADDRESS 0x054D8Cu
#define func_054D9A_ADDRESS 0x054D9Au
#define func_054DC0_ADDRESS 0x054DC0u
#define func_054DC8_ADDRESS 0x054DC8u
#define func_054DDE_ADDRESS 0x054DDEu
#define func_054E36_ADDRESS 0x054E36u
#define func_054E3E_ADDRESS 0x054E3Eu
#define func_0550E8_ADDRESS 0x0550E8u
#define func_055116_ADDRESS 0x055116u
#define func_055128_ADDRESS 0x055128u
#define func_0551DE_ADDRESS 0x0551DEu
#define func_056B72_ADDRESS 0x056B72u
#define func_056B82_ADDRESS 0x056B82u
#define func_056C04_ADDRESS 0x056C04u
#define func_056C72_ADDRESS 0x056C72u
#define func_056D3A_ADDRESS 0x056D3Au
#define func_056D48_ADDRESS 0x056D48u
#define func_056D6A_ADDRESS 0x056D6Au
#define func_056DBC_ADDRESS 0x056DBCu
#define func_056DD8_ADDRESS 0x056DD8u
#define func_056E18_ADDRESS 0x056E18u
#define func_056E30_ADDRESS 0x056E30u
#define func_056E4C_ADDRESS 0x056E4Cu
#define func_056E70_ADDRESS 0x056E70u
#define func_056ECA_ADDRESS 0x056ECAu
#define func_056F3C_ADDRESS 0x056F3Cu
#define func_057054_ADDRESS 0x057054u
#define func_057078_ADDRESS 0x057078u
#define func_05719E_ADDRESS 0x05719Eu
#define func_0571C2_ADDRESS 0x0571C2u
#define func_05721A_ADDRESS 0x05721Au
#define func_057240_ADDRESS 0x057240u
#define func_0572E8_ADDRESS 0x0572E8u
#define func_0573CA_ADDRESS 0x0573CAu
#define func_057482_ADDRESS 0x057482u
#define func_0574D4_ADDRESS 0x0574D4u
#define func_057504_ADDRESS 0x057504u
#define func_057558_ADDRESS 0x057558u
#define func_057564_ADDRESS 0x057564u
#define func_057574_ADDRESS 0x057574u
#define func_057576_ADDRESS 0x057576u
#define func_0575B2_ADDRESS 0x0575B2u
#define func_0575FE_ADDRESS 0x0575FEu
#define func_05762C_ADDRESS 0x05762Cu
#define func_057654_ADDRESS 0x057654u
#define func_05768C_ADDRESS 0x05768Cu
#define func_0576DC_ADDRESS 0x0576DCu
#define func_0576F6_ADDRESS 0x0576F6u
#define func_0576FE_ADDRESS 0x0576FEu
#define func_057726_ADDRESS 0x057726u
#define func_057738_ADDRESS 0x057738u
#define func_05774C_ADDRESS 0x05774Cu
#define func_057762_ADDRESS 0x057762u
#define func_05777E_ADDRESS 0x05777Eu
#define func_05779C_ADDRESS 0x05779Cu
#define func_057880_ADDRESS 0x057880u
#define func_05799A_ADDRESS 0x05799Au
#define func_0579D6_ADDRESS 0x0579D6u
#define func_057A16_ADDRESS 0x057A16u
#define func_057A70_ADDRESS 0x057A70u
#define func_057A92_ADDRESS 0x057A92u
#define func_057AA8_ADDRESS 0x057AA8u
#define func_057B3E_ADDRESS 0x057B3Eu
#define func_057BAC_ADDRESS 0x057BACu
#define func_057C04_ADDRESS 0x057C04u
#define func_057C54_ADDRESS 0x057C54u
#define func_057C88_ADDRESS 0x057C88u
#define func_057CD0_ADDRESS 0x057CD0u
#define func_057CDC_ADDRESS 0x057CDCu
#define func_057D3E_ADDRESS 0x057D3Eu
#define func_057D72_ADDRESS 0x057D72u
#define func_057DBA_ADDRESS 0x057DBAu
#define func_057DCA_ADDRESS 0x057DCAu
#define func_057E56_ADDRESS 0x057E56u
#define func_057E80_ADDRESS 0x057E80u
#define func_057E94_ADDRESS 0x057E94u
#define func_057EB4_ADDRESS 0x057EB4u
#define func_057F14_ADDRESS 0x057F14u
#define func_057F60_ADDRESS 0x057F60u
#define func_057F86_ADDRESS 0x057F86u
#define func_057FA6_ADDRESS 0x057FA6u
#define func_057FC8_ADDRESS 0x057FC8u
#define func_057FD4_ADDRESS 0x057FD4u
#define func_058018_ADDRESS 0x058018u
#define func_058076_ADDRESS 0x058076u
#define func_0580BE_ADDRESS 0x0580BEu
#define func_058104_ADDRESS 0x058104u
#define func_05812A_ADDRESS 0x05812Au
#define func_058158_ADDRESS 0x058158u
#define func_058184_ADDRESS 0x058184u
#define func_05818C_ADDRESS 0x05818Cu
#define func_058206_ADDRESS 0x058206u
#define func_05823A_ADDRESS 0x05823Au
#define func_0582D8_ADDRESS 0x0582D8u
#define func_058380_ADDRESS 0x058380u
#define func_05839C_ADDRESS 0x05839Cu
#define func_0583E0_ADDRESS 0x0583E0u
#define func_058420_ADDRESS 0x058420u
#define func_0584C6_ADDRESS 0x0584C6u
#define func_05855C_ADDRESS 0x05855Cu
#define func_058572_ADDRESS 0x058572u
#define func_0585E4_ADDRESS 0x0585E4u
#define func_0586BC_ADDRESS 0x0586BCu
#define func_05873C_ADDRESS 0x05873Cu
#define func_058768_ADDRESS 0x058768u
#define func_0587E0_ADDRESS 0x0587E0u
#define func_0587FA_ADDRESS 0x0587FAu
#define func_05882E_ADDRESS 0x05882Eu
#define func_058850_ADDRESS 0x058850u
#define func_058864_ADDRESS 0x058864u
#define func_058886_ADDRESS 0x058886u
#define func_058894_ADDRESS 0x058894u
#define func_0588D6_ADDRESS 0x0588D6u
#define func_0588F4_ADDRESS 0x0588F4u
#define func_05890A_ADDRESS 0x05890Au
#define func_058936_ADDRESS 0x058936u
#define func_058958_ADDRESS 0x058958u
#define func_05898C_ADDRESS 0x05898Cu
#define func_0589B0_ADDRESS 0x0589B0u
#define func_0589E6_ADDRESS 0x0589E6u
#define func_058A02_ADDRESS 0x058A02u
#define func_058BEE_ADDRESS 0x058BEEu
#define func_05908A_ADDRESS 0x05908Au
#define func_0590FC_ADDRESS 0x0590FCu
#define func_059108_ADDRESS 0x059108u
#define func_059142_ADDRESS 0x059142u
#define func_059712_ADDRESS 0x059712u
#define func_05973C_ADDRESS 0x05973Cu
#define func_059764_ADDRESS 0x059764u
#define func_05978E_ADDRESS 0x05978Eu
#define func_0597B4_ADDRESS 0x0597B4u
#define func_05982A_ADDRESS 0x05982Au
#define func_0598B2_ADDRESS 0x0598B2u
#define func_05A6BE_ADDRESS 0x05A6BEu
#define func_05A6C0_ADDRESS 0x05A6C0u
#define func_05A6DC_ADDRESS 0x05A6DCu
#define func_05A6F2_ADDRESS 0x05A6F2u
#define func_05A6FE_ADDRESS 0x05A6FEu
#define func_05A70A_ADDRESS 0x05A70Au
#define func_05A71A_ADDRESS 0x05A71Au
#define func_05A726_ADDRESS 0x05A726u
#define func_05A732_ADDRESS 0x05A732u
#define func_05A742_ADDRESS 0x05A742u
#define func_05A76C_ADDRESS 0x05A76Cu
#define func_05A796_ADDRESS 0x05A796u
#define func_05A7A2_ADDRESS 0x05A7A2u
#define func_05A806_ADDRESS 0x05A806u
#define func_05A808_ADDRESS 0x05A808u
#define func_05A88E_ADDRESS 0x05A88Eu
#define func_05AFFE_ADDRESS 0x05AFFEu
#define func_05B05E_ADDRESS 0x05B05Eu
#define func_05B0AA_ADDRESS 0x05B0AAu
#define func_05B0D2_ADDRESS 0x05B0D2u
#define func_05B0DA_ADDRESS 0x05B0DAu
#define func_05B0F0_ADDRESS 0x05B0F0u
#define func_05B146_ADDRESS 0x05B146u
#define func_05B15C_ADDRESS 0x05B15Cu
#define func_05B192_ADDRESS 0x05B192u
#define func_05C20A_ADDRESS 0x05C20Au
#define func_05C21C_ADDRESS 0x05C21Cu
#define func_05C236_ADDRESS 0x05C236u
#define func_05C248_ADDRESS 0x05C248u
#define func_05C262_ADDRESS 0x05C262u

/* game_00.c: the game's functions, part 00 (in the order of their 68000 addresses) */
void func_001000(void);
void func_001102(uint32_t d7, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_left_caller);
void func_00110E(uint8_t d7, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_left_caller);
void func_001150(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_left_caller);
void func_001156(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_left_caller);
void func_00117A(uint8_t d0);
void func_00118C(void);
void unreached_0011f0(void);
void func_001202(uint16_t count, uint32_t a6, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2);
void func_001212(uint16_t count, uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t d6, uint32_t a1, uint32_t a2, uint32_t a6);
void unreached_001238(uint16_t count, uint32_t a6);
void func_00123C(uint16_t count, uint32_t d1, uint32_t d2, uint32_t a6);
void func_0016A8(uint32_t d7, uint32_t carry, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_left_caller);
void func_0016B8(uint32_t d7, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_left_caller);
void func_0017EA(uint32_t *p_d5, uint32_t *p_d6);
void func_001864(uint8_t count_2, uint32_t a5, uint32_t *p_a4, uint32_t *p_extend);
void func_001870(uint32_t a5, uint32_t *p_d5, uint32_t *p_a4, uint32_t *p_extend);
void func_0019A4(uint32_t d7, uint32_t carry, uint32_t *p_count, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_left_caller);
void unreached_001a54(uint32_t d0, uint32_t a3, uint32_t a4);
void func_001A56(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_left_caller);
void func_001A5C(uint16_t d0, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d7);
void func_001B30(uint16_t d0, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d7);
void func_001B32(uint16_t d0, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d7);
void func_001C30(uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a4);
void func_001C68(uint16_t d4, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_extend);
void func_001E90(void);
void func_001E9A(void);
void func_001EA4(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_left_caller);
void func_001EBC(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_left_caller);
void func_001ED4(void);
void unreached_001ed8(uint8_t d0);
void func_001EF2(void);
void func_001FC4(void);
void func_001FF2(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5);
uint32_t func_0020B2(uint32_t d6);
uint32_t func_002208(uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6);
void func_002254(void);
void func_00227A(void);
void func_0022D2(void);
void func_0022E6(void);
void func_0022F6(void);
void func_00233C(void);
void func_0023BA(uint32_t d0, uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint8_t d5, uint32_t d6, uint32_t a1, uint32_t a2);
void func_002430(void);
void func_00245C(void);
void func_00247A(void);
void func_002492(void);
void func_0024BA(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3);
void func_0025C0(void);
void func_0025C2(void);
void func_0025C4(void);
void func_0025CA(void);
void func_0025D2(void);
void func_0025D4(void);
void func_0025D6(void);
void func_0025D8(void);
void func_0025DA(void);
void func_0025DC(uint32_t d0, uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a1, uint32_t a2);
void func_002618(void);
void func_002660(void);
void func_002666(uint16_t d7);
void func_002684(uint32_t a5);
void unreached_002690(void);
void func_0026A2(void);
void func_0026FE(uint32_t a1);
void func_002730(void);
void func_0028B8(uint8_t d1, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
void func_002932(uint8_t d1, uint32_t a2, uint32_t a3);
void func_00296A(void);
void func_002984(void);
void func_0029A6(void);
void func_0029C4(void);
void func_0029F4(void);
void func_002A72(void);
void func_002AA8(void);
void func_002AC6(void);
void func_002C9C(void);
void func_002CE6(void);
void func_002D1E(void);
void func_002D3A(uint8_t d5, uint32_t a1, uint32_t a2);
void func_002D98(uint8_t d5, uint32_t a1, uint32_t a2);
void func_002DB2(uint8_t d5, uint32_t a1, uint32_t a2);
void func_002DEC(void);
void func_002E26(void);
void func_002E42(void);
void func_002E82(void);
void func_002EA2(void);
void func_002ECE(void);
void func_002F1C(void);
void func_002F4C(void);
void func_002F74(void);
void func_003072(void);
void func_0030DE(uint32_t d0, uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a1, uint32_t a2);
void func_003122(void);
void func_003286(void);
void func_0032DE(void);
void func_003302(void);
void func_00331C(void);
void func_00335E(void);
void func_00337C(void);
void func_003394(void);
void func_00339C(void);
void func_0033A4(void);
void func_0033B4(void);
void func_0033BA(void);
void func_0033DA(uint32_t a1, uint32_t a2);
void func_00340C(void);
void func_003456(void);
void func_003466(uint32_t a1, uint32_t a2);
void func_003474(void);
void func_0034A0(uint32_t a6);
void func_0034A6(uint32_t a4, uint32_t a6);
void func_003EC2(uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4);
void func_003ED0(uint32_t *p_d1, uint32_t *p_zero);
void func_003EEA(uint32_t *p_d2, uint32_t *p_zero);
void func_003F04(uint32_t *p_d3, uint32_t *p_zero);
void func_003F1E(uint32_t *p_d4, uint32_t *p_zero);
void unreached_003f38(void);
void func_003F3E(void);
void unreached_003f72(void);

/* game_01.c: the game's functions, part 01 (in the order of their 68000 addresses) */
void unreached_003f8c(void);
void func_003FA6(void);
void func_0040E6(void);
void func_0040F4(void);
void func_004102(void);
void func_004110(void);
void func_00411E(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6);
void func_0042A8(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d6);
void func_0042E4(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d6);
void func_004320(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d6);
void func_00435C(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d6);
void func_004398(void);
void func_0043B0(void);
void func_00465C(uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_left_caller);
void func_00466A(uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_left_caller);
void func_00467A(uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_left_caller);
void func_00468A(uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_left_caller);
void func_0046A8(uint32_t a3, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_left_caller);
void func_004854(uint32_t a3, uint32_t a6);
void func_00487C(uint32_t a3);
uint32_t func_0048D2(uint8_t d6, uint32_t a4);
void func_004946(uint32_t a3, uint32_t a5, uint32_t *p_d4, uint32_t *p_d6);
void func_004964(uint8_t d5, uint32_t a5, uint32_t *p_d4, uint32_t *p_d6);
void func_00497A(uint8_t d5, uint32_t *p_d4, uint32_t *p_d6);
void func_00498C(uint8_t d5);
void unreached_0049ba(uint8_t d5);
void func_004AF2(void);
void func_004B14(void);
void func_004B42(void);
void func_004BA0(void);
void func_004BCC(void);
void func_004BF2(void);
void func_004C08(void);
void func_004C36(void);
void func_004C52(void);
void func_004C98(void);
void func_004CCC(void);
void func_004D62(void);
void func_004D94(void);
void func_004DF2(void);
void func_004E42(void);
void func_004E7A(void);
void func_004EF0(void);
void func_004F12(void);
void func_004F26(void);
void func_004F88(void);
void func_004F9E(void);
void func_004FF2(void);
void func_005004(void);
void func_0050F8(uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a2);
void func_00518C(uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a2);
void func_0051BA(uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a2);
void func_005306(uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a2);
void func_005318(uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a2);
void func_0054C8(uint8_t d7, uint32_t a4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0056A0(uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a2);
void func_005728(uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a2);
void func_005758(void);
void func_005780(void);
void func_0057DA(uint32_t a0);
void unreached_005818(uint32_t a0);
void func_005838(uint32_t d0, uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a1, uint32_t a2);
void func_00586C(void);
void func_0058C0(uint32_t d0, uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a1, uint32_t a2);
void func_0058FC(void);
void func_00591E(void);
void func_005944(void);
void func_00596E(void);
void func_005976(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t a2);
void func_005994(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t a2);
void func_0059A0(void);
void func_0059A8(uint32_t d0, uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a1, uint32_t a2);
void func_0059CA(void);
void func_0059E8(void);
void func_005A24(uint32_t d0, uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a1, uint32_t a2);
void func_005A46(uint32_t d0, uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a1, uint32_t a2);
void func_005A6C(void);
void func_005AA6(uint32_t d0, uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a1, uint32_t a2);
void func_005AE8(void);
void func_005AF0(void);
void func_005B12(void);
void func_005B1A(uint32_t d0, uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a2);
void func_005B3C(uint32_t d0, uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a2);
void func_005B5E(void);
void func_005B80(void);
void func_005B88(void);
void func_005C3A(void);
void func_005C66(void);
void func_005CAE(void);
void func_005CEC(void);
void func_005D10(void);
void func_005D94(void);
void func_005DB2(void);
void func_005F3A(void);
void func_005FA0(void);
void func_005FEA(void);
void func_006014(void);
void func_00601C(void);
void func_006024(void);
void func_006044(void);
void func_00604E(void);
void func_00608C(void);
void func_0060B2(void);
void func_0060E0(void);
void func_006104(void);
void func_006156(void);
void func_00615C(void);
void func_006176(void);
void func_0061C8(void);
void func_0061E8(void);
void func_0061F0(void);
void func_0062A6(void);
uint32_t func_0062E8(void);
uint32_t func_0062F0(void);
void func_00630A(void);
void unreached_006326(void);
void func_00633E(void);
uint32_t func_006354(uint16_t count, uint32_t a6);
void func_00637E(uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a1);
void func_006390(void);

/* game_02.c: the game's functions, part 02 (in the order of their 68000 addresses) */
void func_0063AA(void);
void func_0063BA(void);
void func_0063C6(uint32_t *p_d0, uint32_t *p_d1);
void func_0063DC(uint32_t *p_d0, uint32_t *p_d1);
void func_0063F2(uint32_t *p_d0, uint32_t *p_d1);
void func_006408(uint32_t *p_d0, uint32_t *p_d1);
void func_00641C(uint32_t a6, uint32_t *p_count, uint32_t *p_d1);
uint32_t func_006426(uint32_t d0);
uint32_t func_006578(uint32_t d0);
uint32_t func_006588(uint32_t d0);
uint32_t func_0065E6(uint32_t d0);
uint32_t func_006644(uint32_t d0);
uint32_t func_006700(uint32_t d0);
uint32_t func_006732(uint32_t d0);
uint32_t func_006764(uint32_t d0);
uint32_t func_006796(uint32_t d0);
void func_0067C8(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t a2);
void func_0067F4(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t a2);
void func_00681E(void);
void func_006842(void);
void func_0068B0(void);
void func_0068DA(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4);
void func_006920(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t a2);
void func_006940(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t a2);
void func_006970(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t a2, uint32_t a5);
void func_00698E(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t a2, uint32_t a5);
void func_006A12(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t a2, uint32_t a5);
void func_006A34(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t a2, uint32_t a5);
void func_006A58(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t a2, uint32_t a5);
void func_006A9E(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t a2);
void func_006AC6(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4, uint16_t d7, uint32_t a2, uint32_t a5);
void func_006AE0(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4, uint16_t d7, uint32_t a2, uint32_t a5);
void func_006B1A(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t a2, uint32_t a5);
void func_006B36(void);
void func_006B6A(void);
void func_006BA8(void);
void func_006C34(void);
void func_006E4C(void);
void func_006FCE(void);
void func_0070AE(void);
uint32_t func_0070CA(uint32_t d0);
void func_007116(uint8_t d0, uint32_t a0, uint32_t a1);
void func_00712A(void);
void func_00714E(uint32_t d7);
void func_007366(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t a2, uint32_t a5);
uint32_t func_0073CC(void);
uint32_t func_00747E(uint32_t count);
void func_0074B4(void);
void func_007566(void);
void func_0075A4(void);
void func_0075C6(void);
void func_0075D2(uint16_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_a5);
void func_0075F8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d4);
uint32_t func_007784(uint32_t d4, uint32_t a0);
void func_0077E6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_a5);
void func_007A38(uint32_t a0);
void func_007A5C(uint32_t a0);
uint32_t func_007A68(uint32_t d4, uint16_t d7, uint32_t a0);
void func_007A90(void);
uint32_t func_007A92(uint32_t a0);
uint32_t func_007B94(uint32_t d4, uint32_t a0);
void func_007BD8(uint32_t a0);
void func_007C0E(uint32_t a0);
void func_007C3C(uint32_t a0);
void func_007C64(uint32_t a0);
void func_007C80(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_a5);
void func_007C9C(uint32_t a0, uint32_t *p_d4, uint32_t *p_a5);
void func_007D32(void);
void func_007D34(uint32_t a0, uint32_t *p_d4, uint32_t *p_a5);
void func_007D86(uint32_t a0);
void func_007DA8(uint16_t d7, uint32_t a0);
void func_007DBC(uint32_t a0);
void func_007E06(void);
void func_007E08(uint16_t d7, uint32_t a0);
void func_007E20(uint32_t a0);
void func_007E4C(void);
void func_007E4E(uint32_t a0);
void func_008476(uint8_t d7, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_count, uint32_t *p_a6);
void func_0084B6(uint32_t *p_d1, uint32_t *p_d2);
void func_0084C4(uint32_t d1, uint32_t d2, uint32_t *p_d0, uint32_t *p_count, uint32_t *p_a6);
void func_00852C(uint32_t d1, uint32_t d2, uint32_t *p_d0, uint32_t *p_a6);
void func_008530(uint32_t d1, uint32_t d2, uint32_t *p_count, uint32_t *p_a6);
void func_00863A(uint16_t d7, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a6);
void func_0086A8(uint8_t d7);
void func_0086B0(uint8_t d7);
void func_0086B8(uint8_t d7, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_0086F6(uint8_t d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_008744(uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_008756(uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_008766(uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_008776(uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_008786(uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void unreached_008796(void);
void func_0087C6(uint32_t a4, uint32_t a6);
void unreached_00880c(uint32_t a4, uint32_t a6);
void func_008814(uint32_t a4, uint32_t a6);
void func_00881E(uint32_t a4, uint32_t a6);
void func_008828(uint32_t a4, uint32_t a6);
void func_008834(uint32_t a4, uint32_t a6);
uint32_t func_008858(uint32_t a4);
uint32_t func_00885C(uint8_t d6, uint32_t a4);
void func_008864(uint32_t a6, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5);
void unreached_0088b0(uint32_t a4, uint32_t a6);
void func_0088C2(uint32_t a6, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5);
void func_0088D2(uint32_t a6, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5);
void func_0088E2(uint32_t a6, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5);
void func_0088F4(uint32_t a6, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5);
void func_008904(uint32_t a6, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5);
uint32_t func_008930(uint32_t a4);
void func_00893E(uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5);
void func_008948(uint32_t *p_d4, uint32_t *p_a4);
void func_00894E(uint8_t d7);
void func_00898C(uint8_t d7, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_008A06(uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_008B5A(uint16_t d7, uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_a6);
void func_008BEE(uint16_t d7, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_008C2E(uint8_t d6, uint32_t *p_count, uint32_t *p_a3, uint32_t *p_a4);
void unreached_008c5e(uint16_t d7, uint32_t a4);
void func_008C86(uint8_t d4, uint16_t d7, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_left_caller);
void func_008CB6(uint8_t d4, uint16_t d7, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_left_caller);

/* game_03.c: the game's functions, part 03 (in the order of their 68000 addresses) */
void func_008CCC(uint8_t d4, uint16_t d7, uint32_t a4, uint32_t *p_a5, uint32_t *p_left_caller);
void func_008CF4(uint16_t d7, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a6);
void func_008D06(uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a6, uint32_t *p_extend);
void func_008D0A(uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a6, uint32_t *p_extend);
void func_008D40(uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a6);
void func_008D5A(uint8_t d7, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_008DFE(uint8_t d7, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_008E1C(uint16_t d7, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_008E50(uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_left_caller);
void func_008E90(uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
uint32_t func_008EE4(uint32_t a4);
void func_008EEE(uint32_t *p_count, uint32_t *p_d6, uint32_t *p_a4);
void func_008F02(uint8_t d7, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_008F5E(void);
void func_008F60(uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a6);
void func_008FF4(uint16_t d7, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_00901E(uint8_t d5, uint32_t a5, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a6);
void func_009042(uint8_t d4, uint8_t d5, uint32_t a5, uint32_t *p_d6, uint32_t *p_a4);
void func_009046(uint8_t d4, uint32_t a5, uint32_t *p_d6, uint32_t *p_a4);
void func_009072(uint8_t d4, uint32_t a5, uint32_t *p_d6, uint32_t *p_a4);
void func_00934A(uint8_t d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a6);
uint32_t func_009364(uint8_t d5, uint32_t a4);
void func_0093A8(uint32_t a6, uint32_t *p_a4, uint32_t *p_a5);
void func_0093AA(uint32_t a6, uint32_t *p_a4, uint32_t *p_a5);
void func_0093B0(uint32_t a6);
void func_0093B8(uint8_t d4, uint16_t d5, uint32_t a6, uint32_t *p_a4, uint32_t *p_a5);
uint32_t func_0093CE(uint8_t d5, uint32_t a4, uint32_t a6);
void func_0093F6(uint8_t d7, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_009438(uint8_t d4, uint32_t a5, uint32_t *p_d6, uint32_t *p_a4);
uint32_t func_0094C8(uint32_t a4);
void unreached_009512(uint8_t d4, uint32_t a4, uint32_t a6);
void unreached_00951e(uint32_t a4, uint32_t a6);
void func_009522(uint16_t d7, uint32_t a4, uint32_t *p_d4, uint32_t *p_d6);
void unreached_00952e(uint32_t d4, uint16_t d7, uint32_t a4);
uint32_t func_00955E(uint32_t d4, uint32_t a4);
void unreached_009592(uint8_t d4, uint16_t d7, uint32_t a4);
void func_00959E(uint8_t d4, uint16_t d7, uint32_t a4);
void func_0095EE(uint8_t d4, uint32_t a4);
void func_009622(uint8_t d4, uint16_t d7, uint32_t a4);
uint32_t func_009724(void);
uint32_t func_009728(void);
void unreached_00972c(uint8_t d5, uint32_t a6);
uint32_t func_009752(uint8_t d5, uint8_t d6, uint8_t d7, uint32_t a4);
void func_0097AC(uint8_t d7, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d6, uint32_t *p_a6);
void func_0097E8(uint8_t d7, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d6, uint32_t *p_a6);
void func_009824(uint32_t d1, uint32_t d2, uint32_t *p_d0, uint32_t *p_a6);
void func_00982A(uint32_t d1, uint32_t d2, uint32_t *p_d0, uint32_t *p_a6);
void func_00982E(uint32_t d1, uint32_t d2, uint32_t *p_count, uint32_t *p_a6);
void func_009860(void);
void func_00989E(uint8_t d7, uint32_t *p_d4, uint32_t *p_d6);
uint32_t func_0098C6(uint32_t d6, uint8_t d7, uint32_t a4);
void func_009912(uint32_t *p_d4, uint32_t *p_d6);
void func_009960(uint16_t d0, uint32_t a4, uint32_t extend);
void func_009968(uint16_t d0, uint32_t a4);
uint32_t func_009970(uint16_t d0, uint32_t a4);
uint32_t func_009978(uint8_t d0, uint32_t a4, uint32_t extend);
void func_009984(uint16_t d7, uint32_t *p_a4, uint32_t *p_extend);
void func_00A34C(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4);
void func_00A356(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4);
void func_00A360(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4);
void func_00A36A(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4);
void func_00A398(void);
void func_00A3BA(void);
void func_00A4C6(uint32_t d7, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4);
void func_00A50C(void);
void func_00A586(void);
void func_00A59C(void);
void func_00A5C4(void);
void func_00A7EC(void);
void func_00A946(uint8_t d2, uint8_t d4, uint8_t d5, uint32_t a0);
void func_00A9F6(uint32_t a0, uint32_t a4);
void func_00AA9C(void);
void func_00ABEA(uint8_t d0, uint32_t a0);
void func_00AC1C(void);
void func_00ACF0(void);
void func_00AD12(void);
void func_00AD30(void);
void func_00ADAA(void);
void func_00ADC0(void);
void func_00ADE0(void);
void func_00AE0C(void);
void func_00AE96(uint8_t d4, uint32_t a4, uint32_t a6);
void func_00B180(void);
uint32_t func_00B18C(uint8_t d7, uint32_t a6);
uint32_t func_00B1AA(uint8_t d7, uint32_t a6);
uint32_t func_00B1B2(uint8_t d7);
void func_00B1D0(uint8_t d6);
void unused_dispatch_105d02(void);
void func_00B230(void);
void func_00B258(void);
void func_00B260(void);
void func_00B282(uint16_t d7);
void func_00B29E(void);
void func_00B2BA(void);
void func_00B2C4(void);
void func_00B2D0(void);
void func_00B2D8(void);
void func_00B2E0(void);
void func_00B308(void);
void func_00B33C(void);
void func_00B366(void);
void func_00B370(void);
void func_00B37A(void);
void func_00B382(void);
void func_00B38A(void);
void func_00B3B2(void);
void func_00B3D0(void);
void func_00B3EA(void);
void func_00B3F4(void);
void func_00B3FE(void);
void func_00B406(void);
void func_00B40E(void);
void func_00B436(void);
void func_00B454(void);
void func_00B46E(void);
void func_00B478(void);
void func_00B482(void);
void func_00B48A(void);
void func_00B492(void);
void func_00B4BA(void);

/* game_04.c: the game's functions, part 04 (in the order of their 68000 addresses) */
void func_00B4D8(void);
void func_00B4F2(void);
void func_00B4FC(void);
void func_00B506(void);
void func_00B50E(void);
void func_00B516(void);
void func_00B53E(void);
void func_00B55C(void);
void func_00B576(void);
void func_00B580(void);
void func_00B58A(void);
void func_00B592(void);
uint32_t func_00B59A(uint32_t a6);
uint32_t func_00B5AA(uint32_t d4);
void unreached_00b680(void);
void unreached_00b6b0(void);
void unreached_00b6d0(void);
void func_00B6E8(uint32_t *p_a4, uint32_t *p_extend);
void unreached_00b720(void);
void unreached_00b8d0(void);
void func_00B92C(void);
void func_00B95E(void);
void func_00B96A(uint8_t d3);
void func_00B98C(uint8_t d3);
void func_00B9AE(void);
void func_00B9C2(void);
void func_00B9D8(void);
void func_00B9F8(void);
void func_00BA00(uint8_t d3);
void func_00BA1A(uint8_t d3);
void func_00BA34(void);
void func_00BA3E(void);
void func_00BA48(void);
void func_00BA68(uint8_t d3);
void func_00BA82(uint8_t d3);
void func_00BA9C(void);
void func_00BAA6(void);
void func_00BAB0(void);
void func_00BAE2(void);
void func_00BAEA(uint16_t d3);
void func_00BB0A(uint16_t d3);
void func_00BB2A(void);
void func_00BB34(void);
void func_00BB3E(void);
void func_00BB5E(uint8_t d3);
void func_00BB78(uint8_t d3);
void func_00BB92(void);
void func_00BB9C(void);
void func_00BBA6(void);
void func_00BBC6(uint16_t d3);
void func_00BBE0(uint16_t d3);
void func_00BBFA(void);
void func_00BC04(void);
void func_00BC0E(void);
void func_00BC2E(uint16_t d3);
void func_00BC48(uint16_t d3);
void func_00BC62(void);
void func_00BC6C(void);
void func_00BC76(void);
void func_00BC96(uint16_t d3);
void func_00BCB0(uint16_t d3);
void func_00BCCA(void);
void func_00BCD4(void);
void func_00BCDE(void);
void func_00BCFE(uint16_t d3);
void func_00BD18(uint16_t d3);
void func_00BD32(void);
void func_00BD3C(void);
void func_00BD46(void);
void func_00BD66(uint8_t d3);
void func_00BD80(uint8_t d3);
void func_00BD9A(void);
void func_00BDA4(void);
void func_00BDAE(void);
void func_00BDCE(uint8_t d3);
void func_00BDEC(uint8_t d3);
void func_00BE0C(uint32_t extend);
void func_00BE16(void);
void func_00BE20(uint32_t *p_d3, uint32_t *p_a6, uint32_t *p_extend);
void func_00BE38(uint32_t *p_d3, uint32_t *p_d4);
uint32_t func_00BF0A(void);
uint32_t func_00BF58(void);
uint32_t func_00BFA6(void);
uint32_t func_00BFB4(uint32_t extend);
uint32_t func_00BFE2(void);
void func_00BFF0(uint32_t *p_a4, uint32_t *p_extend);
void func_00C004(uint32_t extend);
void func_00C2E4(uint32_t d0, uint32_t a5, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a6);
void func_00C2F0(uint32_t d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_00C310(uint32_t d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_00C330(uint32_t d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_00C350(uint32_t d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_00C370(uint32_t a6, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2);
void func_00C37A(uint32_t d7, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5, uint32_t *p_a6);
void func_00C382(uint32_t a6, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_00C388(uint32_t d6, uint32_t d7, uint32_t a6);
void func_00C38C(uint8_t d3, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_00C3D2(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_00C3F4(uint32_t d0, uint16_t d2, uint8_t d3, uint32_t a5, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a6);
void func_00C49A(uint8_t d3, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a6);
void func_00C4CC(uint16_t d6, uint16_t d7, uint32_t a2, uint32_t *p_d0, uint32_t *p_a1, uint32_t *p_a4);
void func_00C506(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a4, uint32_t *p_a6);
void func_00C54A(uint16_t d0, uint16_t count, uint16_t d2, uint32_t *p_count_2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a4, uint32_t *p_a6);
void func_00C56A(void);
void func_00C57C(uint16_t d0, uint16_t count, uint16_t d2, uint32_t *p_count_2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a4, uint32_t *p_a6);
void func_00C5AC(uint16_t d0, uint16_t count, uint16_t d2, uint32_t *p_count_2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a4, uint32_t *p_a6);
void func_00C5DC(uint16_t d0, uint16_t count, uint16_t d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a4, uint32_t *p_a6);
void func_00C5E2(uint16_t d0, uint16_t count, uint16_t d2, uint32_t *p_count_2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a4, uint32_t *p_a6);
void func_00C616(uint32_t *p_count, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_00C69C(uint32_t a4, uint32_t *p_count, uint32_t *p_a2, uint32_t *p_a5);
void func_00C6D0(uint32_t *p_count, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_00C75C(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_00C7BC(uint32_t a1, uint32_t a2);
void unreached_00c862(uint32_t a6);
void unreached_00c872(void);
void func_00C874(void);
void func_00C89E(void);
void func_00C8BC(void);
void func_00C90A(void);
void func_00C938(void);

/* game_05.c: the game's functions, part 05 (in the order of their 68000 addresses) */
void func_00CA02(void);
uint32_t func_00CA20(void);
void func_00CA58(void);
void func_00CA86(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_00CB86(uint16_t d1, uint16_t d3, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_00CC00(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count, uint32_t *p_a4);
void func_00CCA0(uint32_t a6, uint32_t *p_count, uint32_t *p_d1, uint32_t *p_count_2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_00CD22(uint32_t *p_a3, uint32_t *p_a5);
void func_00CD40(uint32_t *p_count, uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_carry);
uint32_t func_00CDA6(uint32_t count);
void func_00CDC4(void);
void func_00CDE0(uint32_t a6);
void func_00CE32(uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_a6);
uint32_t func_00CE6A(uint32_t a6);
void func_00CEA4(uint32_t *p_count, uint32_t *p_d4);
void func_00CF2E(void);
uint32_t func_00CFC2(void);
uint32_t func_00D008(void);
void func_00D04E(uint32_t a6, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5);
void func_00D050(uint8_t d4, uint32_t a6, uint32_t *p_d5, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5);
void func_00D0AC(uint32_t *p_count, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_00D0AE(uint32_t *p_count, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5);
void unreached_00d0c6(uint16_t count, uint32_t a4, uint32_t a6);
void func_00D120(uint32_t *p_count, uint32_t *p_d7, uint32_t *p_a4);
void unreached_00d13c(uint32_t a6);
void func_011C88(void);
void func_011C90(uint32_t d0, uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t d6, uint32_t a1, uint32_t a2, uint32_t a5);
void func_011CBE(uint32_t d0, uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t d6, uint32_t a1, uint32_t a2, uint32_t a5);
uint32_t func_011CEC(uint32_t d0);
void func_011E48(void);
void func_011EB6(void);
void func_011ED8(void);
void func_012010(uint32_t a4, uint32_t a5);
void func_01208A(uint8_t d5, uint32_t a4, uint32_t a5);
void func_0120C4(void);
void func_012222(uint32_t a4, uint32_t a5);
void func_012248(void);
void func_01236A(uint32_t a4, uint32_t a5);
void func_012394(void);
void func_012416(uint32_t a4, uint32_t a5);
void func_01244A(void);
void func_0124CC(uint32_t a4, uint32_t a5);
void func_01250C(void);
void func_012580(uint32_t a4, uint32_t a5);
void func_0125E8(uint16_t d6, uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a5, uint32_t *p_zero, uint32_t *p_negative, uint32_t *p_overflow, uint32_t *p_carry, uint32_t *p_extend);
void func_012660(uint16_t d6, uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a5, uint32_t *p_carry);
void func_0126D8(uint32_t a4, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_012740(uint32_t d6, uint32_t a4, uint32_t a5);
void func_01277C(void);
void func_0127C2(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a5);
void func_01283E(uint8_t d2, uint8_t d3, uint32_t d5, uint32_t extend, uint32_t *p_count, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a4, uint32_t *p_a5);
void func_012908(uint32_t d6, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d7, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_012918(uint32_t *p_count, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5);
void func_012B0C(void);
void func_012B1C(void);
void func_012B2C(void);
void func_012B36(void);
void func_012B3E(void);
void func_012B48(void);
void func_012B58(void);
void func_012B68(uint8_t d4, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_count, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5);
void func_012E42(uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_count, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_012EE2(void);
void func_012EF4(uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_count, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_012FC4(void);
void func_012FE6(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_013032(uint32_t *p_d0, uint32_t *p_count, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_left_caller);
void func_01306E(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_left_caller);
void func_013184(uint32_t a0, uint32_t a4, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_a6);
void unreached_0135d0(uint8_t d0, uint32_t a0);
void unreached_0135e8(uint32_t a0);
void unreached_01361e(uint32_t a0);
void func_013638(uint32_t a0);
void stream_handler_013652(uint32_t a0);
void stream_handler_013668(uint32_t a4, uint32_t *p_a5, uint32_t *p_a6);
uint32_t stream_handler_013688(uint32_t a4, uint32_t a6);
uint32_t stream_handler_013690(uint32_t a4, uint32_t a6);
void stream_handler_01369a(uint32_t a4);
void stream_handler_0136a2(uint32_t a4);
void stream_handler_0136aa(uint32_t a4);
void stream_handler_0136b2(uint32_t a4);
void stream_handler_0136ba(uint32_t a4);
void stream_handler_0136c2(uint32_t a4);
void stream_handler_0136ca(uint32_t a4);
void stream_handler_0136d2(uint32_t a4);
void stream_handler_0136da(uint32_t a4);
uint32_t stream_handler_0136e2(uint32_t a0, uint32_t a6);
uint32_t stream_handler_0136f4(uint32_t a4, uint32_t a6);
void stream_handler_013706(uint32_t *p_a5, uint32_t *p_a6);
void stream_handler_013714(uint32_t *p_d5, uint32_t *p_a5, uint32_t *p_a6);
uint32_t stream_handler_01372a(uint32_t a4, uint32_t a6);
uint32_t stream_handler_013732(uint32_t a4, uint32_t a6);
void stream_handler_01373a(uint32_t a4);
void stream_handler_013742(uint32_t a4);
void stream_handler_01374a(uint32_t a0, uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_a6);
void stream_handler_0137c4(uint32_t a0, uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_a6);
void stream_handler_013818(uint32_t a0);
void stream_handler_01382e(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_left_caller);
void unreached_013852(uint32_t a0);
void func_013858(uint32_t a0, uint32_t *p_count, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_013882(uint32_t a0, uint32_t a4, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0138A6(uint32_t a4, uint32_t a5);
void func_0138CC(uint32_t a0, uint32_t a4, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_013966(uint32_t a4, uint32_t a5);
void func_013998(uint32_t a4);
void func_0139A0(uint32_t a4);
void func_0139AC(uint32_t a4);
void func_0139B8(uint32_t a0, uint32_t a4, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0139D4(uint32_t a0, uint32_t a4, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_013A52(uint8_t d0, uint16_t d2, uint16_t d3, uint32_t a4, uint32_t a6, uint32_t *p_count, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a5);
void func_013A70(uint8_t d0, uint16_t d2, uint16_t d3, uint32_t a4, uint32_t a6, uint32_t *p_count, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a5);
void func_013A76(uint8_t d0, uint16_t count, uint16_t d2, uint16_t d3, uint32_t a4, uint32_t a6, uint32_t *p_count_2, uint32_t *p_d6);
void func_013AFA(uint32_t a5, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_carry);
void func_013B84(void);
void func_013B8A(void);
void func_013BD2(uint32_t d0, uint32_t a1, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5);
void func_013BDE(uint32_t d0, uint32_t a1, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5);
void func_013C36(uint32_t a0);
uint32_t func_013C4C(uint32_t d7, uint32_t a0);
void func_013C7E(uint32_t a0);

/* game_06.c: the game's functions, part 06 (in the order of their 68000 addresses) */
void func_013CB0(uint32_t a0);
void func_013CDC(uint32_t a0, uint32_t *p_count, uint32_t *p_d7, uint32_t *p_a6);
void func_013D08(uint32_t a0, uint32_t a6);
void func_013D4C(uint32_t a0, uint32_t a6, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_extend);
void func_013D4E(uint32_t a4, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_extend);
void func_013D5C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_013D5E(uint32_t a4, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_extend);
void func_013DB4(uint32_t a4, uint32_t a5, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a6, uint32_t *p_carry, uint32_t *p_extend);
void func_013EB6(uint32_t a4, uint32_t a5, uint32_t *p_d2, uint32_t *p_count, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a6, uint32_t *p_carry, uint32_t *p_extend);
void func_013FDC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d6);
void func_014108(uint16_t d6, uint32_t a0);
uint32_t func_014142(uint32_t a0);
void func_014180(uint32_t a0, uint32_t *p_count, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d6);
void func_0141BE(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d6);
void func_0141FE(uint8_t d1, uint32_t a4);
void func_014226(uint32_t a4);
void unreached_014282(uint32_t a4);
void func_014288(uint32_t a4);
void func_0142B2(uint32_t a4);
void func_0142EC(uint32_t a4);
void func_014308(uint32_t a4);
uint32_t func_01431C(uint32_t a0);
uint32_t func_014346(uint32_t d7, uint32_t a0);
void func_014386(uint32_t *p_count, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0);
void func_01444C(uint32_t a0);
void func_014452(uint32_t a0, uint32_t a6);
void func_0144D6(uint32_t a4, uint32_t *p_d4, uint32_t *p_d7);
void unreached_014500(uint32_t a4);
uint32_t func_014526(uint32_t d7);
void unreached_014560(uint32_t a0, uint32_t a6);
uint32_t func_01456E(uint32_t a0, uint32_t a6);
void unreached_0145a2(uint8_t d0, uint16_t d1, uint32_t a0);
uint32_t func_0145BA(uint32_t d7, uint32_t a0);
void func_0145EE(uint32_t a4);
void func_0145F4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a4);
void func_0145F6(uint32_t a0, uint32_t a4, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7);
void func_014604(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7);
void func_01465A(uint16_t d4, uint16_t d5, uint16_t d6, uint16_t d7, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3);
void func_01465E(uint16_t d4, uint16_t d5, uint16_t d6, uint16_t d7, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3);
void func_014668(uint32_t a0, uint32_t a6, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_zero);
void func_014696(uint32_t a4, uint32_t *p_d7, uint32_t *p_a6, uint32_t *p_zero);
uint32_t func_0146C0(void);
void func_01472C(uint16_t d7, uint32_t a0);
void unreached_014746(uint16_t d7, uint32_t a0);
void unreached_014760(uint32_t a0, uint32_t a6);
void func_014762(uint32_t a0, uint32_t a4, uint32_t a6);
void unreached_01477c(uint32_t a0, uint32_t a6);
void func_01477E(uint32_t a0, uint32_t a4, uint32_t a6, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7);
void func_014798(uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7);
void func_0147D0(uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7);
void func_0148FA(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_014904(uint16_t d5, uint32_t a4, uint32_t *p_d4, uint32_t *p_d6);
void func_014912(uint16_t d5, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a6);
void unreached_014930(uint32_t a0);
void unreached_014d42(uint32_t a0);
void func_014D6E(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3);
void func_014D72(uint16_t d3, uint8_t d4, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2);
uint32_t func_014DC8(uint8_t d0, uint32_t d1);
void func_0179D2(void);
void func_0179F8(void);
void func_017A36(void);
void func_017A54(void);
void func_017A94(void);
void func_017AAE(void);
void unreached_017ab0(void);
void func_017AC6(void);
void func_017AD2(void);
void func_017B0E(void);
void func_017B30(void);
void func_017BD8(void);
void func_017C0C(void);
void func_017C24(void);
void func_017C42(uint16_t d7);
void func_017C6C(void);
void func_017CC0(void);
void func_017CD8(void);
void func_017CE6(void);
void func_017D02(void);
void func_017D22(void);
void func_017D78(uint8_t d1, uint8_t d2, uint32_t a2);
void func_017D98(uint8_t d1, uint8_t d2, uint32_t a2);
uint32_t func_017DE8(uint8_t d1, uint32_t a2, uint32_t a3);
void func_017E38(uint8_t d1, uint16_t d2, uint32_t a2);
void func_017E58(void);
void unreached_017e5a(uint8_t d1, uint16_t d2, uint32_t a2);
void func_017E6A(uint8_t d1, uint8_t d2, uint32_t a2);
void func_017E7C(uint8_t d1, uint8_t d2, uint32_t a2);
void func_017E8E(uint8_t d1, uint8_t d2, uint32_t a2);
void func_017EA0(void);
void unreached_017ea2(uint8_t d1, uint8_t d2, uint32_t a2);
uint32_t func_017EB2(uint8_t d1, uint32_t a2, uint32_t a3);
void func_017EFC(void);
void func_017F1E(void);
void func_017F74(void);
void func_017FD0(void);
void func_01803C(uint8_t d1, uint32_t a6);
void func_01806E(uint8_t d1, uint32_t a6);
void func_0180D4(uint8_t d1, uint32_t a6);
void func_018102(uint8_t d1, uint32_t a6);
void func_018152(uint32_t a6);
void func_01815C(uint8_t d0);
void func_01817A(uint32_t a6);
void func_018182(uint32_t a6);
void func_01818A(uint32_t a6);
void func_018192(uint32_t a6);
void func_01819A(void);
void func_0181A2(void);
void func_0181AA(uint32_t a5, uint32_t a6);
void func_0181E6(uint8_t d7);
void func_0181EC(uint8_t d7, uint32_t a0);
void func_018212(void);
void func_018250(void);
void func_018274(void);
void func_0182CE(uint8_t d1, uint8_t d2, uint32_t a2);
void func_0182E4(void);
void unreached_0182e6(uint8_t d1, uint8_t d2, uint32_t a2);
void func_018304(uint8_t d1, uint8_t d2, uint32_t a2);
void func_01833A(uint8_t d1, uint32_t a2);
void func_01839C(uint8_t d1, uint32_t a2);
void func_0183FA(void);

/* game_07.c: the game's functions, part 07 (in the order of their 68000 addresses) */
void func_0184DE(void);
void func_018500(void);
void func_01852A(uint8_t d7);
void unreached_018596(uint8_t d7);
void func_0185A2(void);
void func_01864A(void);
void func_0186A6(uint32_t a6);
void func_0186AE(uint32_t a6);
void func_0186C6(uint8_t d1, uint32_t a6);
void func_0186F0(uint8_t d1, uint32_t a6);
void func_018714(uint32_t a6);
void func_01872C(uint8_t d1, uint32_t a6);
void func_0187BE(uint32_t a5, uint32_t a6);
void func_0187D8(uint32_t d7);
uint32_t func_0187FC(uint32_t d7, uint32_t a0);
uint32_t func_018824(uint32_t d7, uint32_t a0);
void func_01884C(void);
void func_0188D4(uint8_t d7);
void func_0188DE(void);
void func_018900(void);
void func_018918(void);
void func_01897A(void);
void func_0189A4(void);
void func_0189BC(void);
void func_0189E4(void);
void func_018A16(void);
void func_018A26(void);
void func_018A46(void);
void func_018A4E(void);
void func_018A64(void);
void func_018A88(void);
void func_018A9C(void);
void func_018AB2(void);
void func_018AD8(void);
void func_018AEE(void);
void func_018B14(void);
void func_018BC4(uint32_t d0, uint8_t d7, uint32_t a1);
void func_018BDC(uint32_t *p_d0, uint32_t *p_a1);
void func_018BF6(uint8_t d1, uint32_t a2);
void func_018E50(void);
void func_018E66(void);
void func_018EA8(void);
void func_018ED0(void);
void func_018F1E(uint16_t d7);
void func_018F5C(void);
void func_018F74(void);
void func_018F8C(void);
void func_018FB0(uint8_t d7);
void func_018FB8(void);
void func_01901A(void);
uint32_t func_01903C(uint8_t d1, uint8_t d6, uint32_t a2);
void func_019052(void);
void func_019434(uint32_t *p_count_2, uint32_t *p_count, uint32_t *p_a5, uint32_t *p_a6);
void func_019578(uint16_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_left_caller);
uint32_t func_0196A6(uint32_t count, uint16_t d1);
void func_0196CE(uint16_t d7, uint32_t *p_count, uint32_t *p_d1, uint32_t *p_count_2, uint32_t *p_a5);
void func_019750(uint32_t *p_count, uint32_t *p_carry);
void unreached_019758(uint32_t d0);
void func_01977A(void);
void func_01979A(uint32_t *p_count, uint32_t *p_a5, uint32_t *p_carry);
void func_0197DE(uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_a5, uint32_t *p_carry);
void func_0197EE(uint16_t d7, uint32_t *p_d3, uint32_t *p_d6);
void func_019892(void);
void func_01989E(void);
void func_0198AA(uint8_t a1, uint8_t a2, uint16_t a3, uint32_t *p_d3, uint32_t *p_d6, uint32_t *p_d7);
void func_019902(uint32_t *p_count, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3);
void func_019924(uint32_t *p_count, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3);
void func_01996A(uint32_t *p_d3, uint32_t *p_count, uint32_t *p_d6, uint32_t *p_a1);
uint32_t func_0199B0(void);
void unreached_0199fe(uint16_t d0, uint32_t a6);
void unreached_019a50(uint32_t a6);
void func_01BDBE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_01BDFC(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01BE9C(uint32_t a0);
void func_01BEA8(uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01BEC6(uint32_t a0);
void func_01BED2(uint32_t a0);
void func_01BEF0(uint32_t a0);
void func_01BEF8(uint32_t a0);
void func_01BF04(uint32_t a0);
void func_01BF10(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01BFC6(void);
void func_01BFC8(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C070(uint32_t a0);
void func_01C07A(uint32_t a0);
void func_01C084(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C12C(uint32_t a0);
void func_01C136(uint32_t a0);
void func_01C140(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C166(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C188(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C1A0(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C204(uint32_t a0);
void func_01C210(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C236(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C258(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C27E(uint32_t a0);
void func_01C28E(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C2B0(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C2E6(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C35A(uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C386(uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C3B2(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C3DA(uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C476(uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C49C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2);
void func_01C4BE(uint32_t d3, uint32_t d4, uint32_t d5, uint32_t d6, uint32_t a0, uint32_t a1, uint32_t a2, uint8_t sr_system);
void func_01C4FC(void);
void func_01C4FE(void);
void func_01C500(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C520(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C540(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C574(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C59C(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C5D6(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C5F4(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C656(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C65C(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C6BC(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C716(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);

/* game_08.c: the game's functions, part 08 (in the order of their 68000 addresses) */
void func_01C73E(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C744(uint32_t a0);
void func_01C766(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C76C(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_01C79C(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C81E(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C888(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C8C8(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C8E4(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C8F4(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C910(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C920(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C934(uint32_t a0);
void func_01C950(uint32_t a0);
void func_01C96A(uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01C992(uint32_t a0);
uint32_t func_01C9B4(uint32_t d0, uint32_t a0);
uint32_t func_01C9F6(uint32_t d0, uint32_t a0);
void func_01CA26(void);
uint32_t func_01CA28(uint32_t d0);
void func_01CA3C(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01CA64(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_01CAAA(uint32_t a0);
void func_01CAE4(uint32_t a0);
void func_01CAF8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_01CB14(uint32_t a0, uint32_t a6, uint8_t sr_system, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_01CBD8(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_01CCC4(uint32_t a0);
void func_01CCD2(uint32_t a0);
void func_01CCD6(uint32_t a0);
void func_01CCE0(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01CD40(uint16_t d4, uint32_t a0);
void func_01CD42(uint32_t a0);
void func_01CD5A(uint32_t a0);
void func_01CD62(uint32_t a0);
void func_01CD6C(void);
void func_01CD6E(uint32_t a0);
void func_01CD78(uint32_t a0);
void func_01CD82(uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_01CE08(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_01CEB8(uint16_t d4, uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d6, uint32_t *p_a1);
void func_01CEFC(uint16_t d4, uint32_t d7, uint32_t a0, uint32_t carry, uint32_t *p_d0, uint32_t *p_d6, uint32_t *p_a1);
void func_01CF42(uint32_t a0, uint32_t a1, uint32_t *p_d0, uint32_t *p_d6);
uint32_t func_01CF66(uint32_t a0);
uint32_t func_01CFA2(uint32_t a0);
void func_01CFF2(uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_01D080(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_01D1A0(uint16_t d4, uint32_t a0);
void func_01D1A2(uint16_t d4, uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d6, uint32_t *p_a1);
void func_01D21C(uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_01D2A0(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_01D2AA(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_01D34A(uint16_t d4, uint16_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d6, uint32_t *p_a1);
void func_01D35A(uint16_t d4, uint16_t d7, uint32_t a0, uint32_t carry, uint32_t *p_d0, uint32_t *p_d6, uint32_t *p_a1);
void func_01D35E(uint16_t d4, uint16_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d6, uint32_t *p_a1);
void func_01D366(uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_01D3EA(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_01D3F4(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_01D494(uint16_t d4, uint16_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d6, uint32_t *p_a1);
void func_01D4A4(uint16_t d4, uint16_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d6, uint32_t *p_a1);
void func_01D4AA(uint16_t d4, uint16_t d7, uint32_t a0, uint32_t carry, uint32_t *p_d0, uint32_t *p_d6, uint32_t *p_a1);
void func_01D4AE(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_01D4DE(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void unreached_01d508(uint16_t d2, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t a0, uint32_t a2, uint8_t sr_system);
void func_01D540(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_01D546(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_01D54A(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01D56C(uint32_t a0);
void func_01D5BC(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01D620(uint32_t a0);
void func_01D62A(uint32_t a0);
void func_01D634(uint16_t d5, uint32_t a0);
void func_01D63A(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_01D66A(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01D698(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_01D6A0(uint32_t a0);
void func_01D6E0(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_01D6E8(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_01D718(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01D73C(uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01D794(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_01D79A(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_01D79E(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01D7C4(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01D816(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_01D842(uint32_t a0, uint32_t *p_d6, uint32_t *p_a1);
void func_01D86A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_01D86E(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01D894(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01D8CE(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01D910(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01D96E(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_01D9A8(uint32_t count, uint32_t a0);
void func_01D9C6(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01D9EE(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_01DA14(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01DA6A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01DADE(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01DB18(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01DB5A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01DB66(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_01DB72(uint32_t count, uint32_t a0);
void func_01DB7E(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01DB8A(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_01DB96(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_01DBC4(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01DC06(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01DC5A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t extend, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_01DC60(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t extend, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_01DC64(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t extend, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01DCC0(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01DCCA(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01DCF2(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01DD2C(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01DD3A(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01DDA0(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01DDC8(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01DDFC(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01DE08(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_01DE36(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);

/* game_09.c: the game's functions, part 09 (in the order of their 68000 addresses) */
void func_01DE72(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01DECC(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_01DED2(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_01DED6(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01DF1A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01DF42(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01DF7C(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01DF92(uint16_t d1, uint32_t a0, uint8_t sr_system, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_01DFBA(uint32_t a0);
void func_01DFCE(uint16_t d1, uint32_t a0, uint8_t sr_system, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
uint32_t func_01DFEE(uint32_t d0, uint32_t a0);
void func_01E002(uint32_t a0, uint32_t *p_d0, uint32_t *p_carry);
void func_01E026(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_01E04E(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01E076(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01E0AC(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01E0D8(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01E1CC(void);
void func_01E1CE(uint16_t d1, uint32_t a0, uint8_t sr_system, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_01E1F6(uint16_t d1, uint32_t a0, uint8_t sr_system, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_01E2EA(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01E32A(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_01E350(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t extend, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01E45E(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01E470(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01E512(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01E516(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01E582(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01E5AA(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01E5EC(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01E618(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01E63E(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01E65C(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01E668(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01E690(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01E6B8(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01E6E0(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01E744(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01E768(uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01E780(uint32_t a0, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_extend);
void func_01E7AC(uint32_t a0, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_extend);
void func_01E7C6(uint32_t a0, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_carry, uint32_t *p_extend);
void func_01E7EA(uint32_t a0, uint32_t a1, uint32_t *p_d6, uint32_t *p_carry, uint32_t *p_extend);
void func_01E814(uint32_t a0, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_carry);
void func_01E83E(uint32_t a0, uint32_t a1, uint32_t *p_d6, uint32_t *p_carry);
void func_01E888(uint32_t a0, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a1, uint32_t *p_carry);
void func_01E898(uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a1, uint32_t *p_carry);
uint32_t func_01E8FE(uint32_t d6, uint8_t d7, uint32_t a1);
uint32_t func_01E920(uint32_t d7, uint32_t a0);
uint32_t func_01E934(void);
void func_01E956(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_01E9C6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_01E9DC(uint32_t a0, uint32_t a6, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_01EA96(uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_01EB6E(uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01EB88(uint32_t a0);
void func_01EB94(uint32_t a0);
void func_01EBA0(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01EBE2(uint32_t a0);
void func_01EBE4(uint32_t a0);
void func_01EC02(uint32_t a0);
void func_01EC0A(uint32_t a0);
void func_01EC16(void);
void func_01EC18(uint32_t a0);
void func_01EC24(uint32_t a0);
void func_01EC30(uint32_t a0, uint32_t a5);
void func_01EC4C(uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_carry);
void func_01ECEE(uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_01EE24(uint32_t d7, uint32_t a0, uint32_t carry, uint32_t *p_d0, uint32_t *p_d6, uint32_t *p_a1);
void func_01EE54(uint32_t a0, uint32_t a1, uint32_t *p_d0, uint32_t *p_d6);
void func_01EE92(uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_01F032(uint32_t a0);
void func_01F034(uint32_t d7, uint32_t a0, uint32_t carry, uint32_t *p_d0, uint32_t *p_d6, uint32_t *p_a1);
void func_01F070(uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_01F194(uint16_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d6, uint32_t *p_a1);
void func_01F1AA(uint16_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d6, uint32_t *p_a1);
void func_01F1B2(uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_01F2D6(uint16_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d6, uint32_t *p_a1);
void func_01F2E8(uint16_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d6, uint32_t *p_a1);
void func_01F2F2(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01F31E(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01F342(uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01F37A(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01F3A8(uint32_t a0);
void func_01F43C(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01F4A0(uint32_t a0);
void func_01F4AC(uint32_t a0);
void unreached_01f4b8(uint16_t d5, uint32_t a0);
void func_01F4BE(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01F4EA(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01F516(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01F51E(uint32_t a0);
void func_01F55E(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01F58A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01F5EC(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01F66E(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01F69A(uint32_t a0);
void func_01F6B6(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01F6DE(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01F718(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01F75A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01F7BC(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_01F7F6(uint32_t count, uint32_t a0);
void func_01F814(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01F83E(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_01F864(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01F8BC(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01F930(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01F96A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01F9AC(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01F9B8(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_01F9C4(uint32_t count, uint32_t a0);
void func_01F9D0(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01F9DC(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_01F9E8(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01FA12(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01FA54(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01FAA8(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t extend, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01FB06(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01FB10(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);

/* game_10.c: the game's functions, part 10 (in the order of their 68000 addresses) */
void func_01FB54(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01FBC0(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01FBE8(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01FC1E(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01FC2C(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01FC92(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01FCBA(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01FCEA(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01FCF6(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01FD20(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01FD58(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01FD80(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void unreached_01fdd2(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t a0, uint32_t a2, uint8_t sr_system);
void func_01FDDE(uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01FE06(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01FE3E(uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01FE60(uint32_t a0, uint32_t *p_d0, uint32_t *p_d4);
void func_01FEB6(uint32_t a0);
void func_01FED8(uint16_t d1, uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_01FF00(uint32_t a0);
void func_01FF14(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
uint32_t func_01FF34(uint32_t d6, uint32_t a0);
void func_01FF4C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_01FF74(uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01FF9C(uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01FFAC(uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_01FFB0(uint32_t a0);
void func_01FFCE(uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_01FFF6(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_02001A(uint32_t a0);
void func_02002A(uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_02003A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_020062(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void unreached_020100(uint32_t a0);
void unreached_02010c(uint32_t a0);
void func_020118(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_020172(uint16_t d5, uint32_t a0, uint32_t *p_d4, uint32_t *p_d6);
void func_020184(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t extend, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_020294(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0202A6(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_02034A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_02034E(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0203AA(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0203D2(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_020416(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_020444(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_02046A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_020488(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void unreached_020494(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t d6, uint32_t a0, uint32_t a2, uint8_t sr_system);
void func_0204BC(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t a0, uint32_t a2);
void func_0204E4(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_02050C(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_020578(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_02059C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_0205C6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_0205F4(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_02065A(uint32_t a0);
void func_020666(uint32_t a0);
void func_020684(uint32_t a0);
void func_02068C(uint32_t a0);
void func_020698(uint32_t a0);
void func_0206A4(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_020732(uint16_t d5, uint32_t a0);
void func_020736(void);
void func_020738(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0207CC(uint32_t a0);
void func_0207D6(uint32_t a0);
void func_0207E0(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_020874(uint32_t a0);
void func_02087E(uint32_t a0);
void func_020888(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0208AE(uint32_t a0);
void func_0208C0(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_020924(uint32_t a0);
uint32_t func_020930(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_02094C(uint32_t a0);
void func_02097C(void);
uint32_t func_02097E(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_02099A(uint32_t a0);
uint32_t func_0209AE(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_0209CA(uint32_t a0);
uint32_t func_0209E0(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_0209FC(uint32_t a0);
void func_020A12(uint16_t d7, uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_020A2E(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_020AA2(void);
void func_020AA4(void);
void unreached_020aa6(uint32_t a0);
void func_020ABC(void);
void func_020ABE(uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_020AF2(uint32_t a0);
uint32_t func_020AFE(uint32_t a0, uint32_t a6);
void func_020B30(uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_020CB8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3);
void func_020CD2(uint32_t a0);
void func_020D00(uint32_t a0);
void func_020D1C(void);
void func_020D1E(uint32_t a0);
void func_020D28(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_count);
void func_020D7A(uint32_t a0);
void unreached_020d98(uint32_t d3, uint32_t d4, uint32_t d5, uint16_t d7, uint32_t a0, uint32_t a2, uint8_t sr_system);
void func_020DCC(uint32_t a0);
void func_020DFA(uint32_t a0);
void func_020E1C(uint32_t d3, uint32_t d4, uint32_t d5, uint32_t a0, uint32_t a2, uint8_t sr_system);
uint32_t func_020E76(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_020E92(uint32_t a0);
void func_020EDA(uint32_t a0);
void func_020EF0(uint8_t d7, uint32_t a0);
void func_020F0A(uint32_t a0);
void func_020F16(uint32_t a0);
void func_020F3C(void);
void func_020F3E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_020F62(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_020F8A(uint32_t a0);
void func_020F9E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_count_2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_020FBE(uint32_t a0, uint32_t *p_count, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_020FCC(uint32_t d5, uint32_t a0);
uint32_t func_021008(uint32_t d5, uint32_t a0);
void func_0210A6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_0210D6(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);

/* game_11.c: the game's functions, part 11 (in the order of their 68000 addresses) */
void func_02110A(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6);
void func_02116A(uint32_t a0);
void func_0211C2(uint32_t a0);
void func_0211D2(uint32_t a0);
void func_0211F6(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_02120E(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6);
void func_02125C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_02127C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_0212EA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_021318(uint32_t a0);
void func_021346(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_02136C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_0213A4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_0213EE(uint32_t a0);
void func_021402(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_021466(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_0214B0(uint32_t d5, uint32_t a0);
void func_0214EC(uint32_t a0);
uint32_t func_021502(uint32_t d5, uint32_t a0);
void func_02152A(uint32_t a0);
void func_02153C(void);
uint32_t func_02153E(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_02155E(uint32_t a0);
void func_021594(void);
void func_021596(uint32_t a0);
void func_0215C6(uint32_t d3, uint32_t d4, uint32_t d5, uint32_t a0, uint32_t a2, uint8_t sr_system);
void func_021636(uint32_t a0);
void func_02164A(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_021662(uint32_t a0);
void func_021696(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_021702(void);
uint32_t func_021704(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_021718(uint32_t a0);
void func_021740(void);
uint32_t func_021742(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_021756(uint32_t a0);
uint32_t func_021776(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_021796(uint32_t a0);
uint32_t func_02179E(uint32_t a0);
void func_0217DC(uint32_t a0);
uint32_t func_0217FA(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_02181A(uint32_t a0);
uint32_t func_021826(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_02184E(uint32_t a0);
void func_021898(void);
uint32_t func_02189A(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_0218C2(uint32_t a0);
uint32_t func_0218E4(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_02190C(uint32_t a0);
void func_02192E(uint16_t d7, uint32_t a0);
void func_021942(uint32_t a0);
void func_021948(void);
uint32_t func_02194A(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_021966(uint32_t a0);
void func_0219EE(uint32_t a0);
void func_021A16(void);
void func_021A18(void);
void func_021A1A(uint32_t a0);
uint32_t func_021A5C(uint32_t a0, uint32_t left_caller);
void func_021A72(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_021A9E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_021ACE(uint32_t a0);
void func_021ADA(uint32_t a0);
void func_021AFA(uint32_t a0);
void func_021B0E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
uint32_t func_021B50(uint32_t d5, uint32_t a0);
void func_021B7E(uint32_t a0);
void func_021BA4(uint32_t a0);
void func_021BB6(uint32_t a0);
void func_021BCE(uint32_t a0);
void func_021BFC(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_021C30(uint32_t a0);
void func_021C42(uint32_t a0);
void func_021C6C(uint32_t a0);
void func_021C8E(uint32_t a0);
void func_021CC2(uint32_t *p_d0, uint32_t *p_count, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_021D0E(uint32_t a0);
void func_021D30(uint32_t *p_d0, uint32_t *p_count, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_021D8E(uint32_t a0);
void func_021DAC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_021DEC(uint32_t a0);
void func_021E10(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_021E24(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6);
void func_021E88(uint32_t a0);
void func_021EE6(uint32_t a0);
void func_021EF6(uint32_t a0);
void func_021F0A(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_021F22(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6);
void func_021F7C(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_021FA0(uint32_t a0);
void func_021FB0(uint32_t a0);
void func_021FEA(uint32_t a0);
void func_022026(uint32_t *p_d0, uint32_t *p_count, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
uint32_t func_0220A2(uint32_t d5, uint32_t a0);
void func_0220CA(uint32_t a0);
uint32_t func_0220E0(uint32_t d5, uint32_t a0);
void func_022102(uint32_t a0);
void func_022132(uint32_t a0);
void func_02215A(void);
void func_02215C(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_a2);
uint32_t func_022170(uint32_t a0);
uint32_t func_02219E(uint32_t a0, uint32_t a2);
uint32_t func_0221C2(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_0221DE(uint32_t a0);
void func_022266(uint32_t a0);
void func_02227A(uint32_t a0);
void func_0222A8(void);
void func_0222AA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_0222E2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_022312(uint32_t a0);
void func_02231E(uint32_t a0);
uint32_t func_022336(uint32_t d5, uint32_t a0);
void func_022358(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_022386(uint32_t a0);
void func_02239C(uint32_t a0);
void func_0223A8(uint32_t a0);
void func_0223C0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0223D8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_02251A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a5);
uint32_t func_0225B0(uint8_t d6, uint32_t a0);

/* game_12.c: the game's functions, part 12 (in the order of their 68000 addresses) */
void func_0225D0(uint32_t a0);
void func_0225F4(uint32_t a0);
void func_022610(uint32_t a0);
void func_022620(uint32_t a0);
void func_022664(uint32_t a0);
void func_022678(uint32_t a0);
void func_0226AE(uint32_t a0);
void func_0226D2(uint32_t a0);
void func_0226EE(uint32_t a0);
void func_02270A(uint32_t a0);
void func_022726(uint32_t a0);
void func_022738(uint32_t a0);
void func_022754(uint32_t a0);
void func_022770(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0227B6(uint32_t a0);
void func_0227C6(uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_022812(uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_022842(uint32_t a0);
void func_022860(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0228CA(uint32_t a0);
void func_0229A0(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0229DE(uint32_t a0);
void func_022A14(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_022A6A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_022AD4(uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_022B06(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_022B76(uint32_t d5, uint32_t a0);
void func_022C16(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_022C54(uint32_t a0);
void func_022CAE(uint32_t a0);
void func_022CFC(uint32_t a0);
void func_022D2A(uint32_t a0);
uint32_t func_022D3E(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_022D56(uint32_t a0);
void func_022D96(uint32_t a0);
void func_022DCC(uint32_t a0);
uint32_t func_022DE0(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_022DF8(uint32_t a0);
void func_022E2C(uint32_t a0);
void func_022E68(uint32_t a0);
void func_022E88(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_022E9C(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_022ED6(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
uint32_t func_022F22(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_022F3E(uint32_t a0);
void func_022F76(void);
uint32_t func_022F78(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_022F94(uint32_t a0);
uint32_t func_022FA8(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_022FC4(uint32_t a0);
void func_023034(uint32_t a0);
void func_02303E(uint32_t a0);
void func_02306A(void);
void func_02306C(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_02308C(uint32_t d5, uint32_t a0);
void func_0230B8(uint32_t a0);
void func_0230CA(uint32_t a0);
uint32_t func_0230E2(uint32_t d5, uint32_t a0);
void func_02310A(uint32_t a0);
void func_023144(uint32_t a0);
void func_02315E(uint32_t a0);
uint32_t func_023176(uint32_t d6, uint32_t a0);
void func_0231B0(uint32_t a0);
uint32_t func_0231C2(uint32_t d6, uint32_t a0);
void func_0232E6(uint32_t a0);
void func_02331A(uint32_t a0);
void func_023328(uint32_t a0);
void func_02333E(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_023386(uint32_t a0);
void func_0233A8(uint32_t a0);
void func_0233C8(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_023426(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_023464(uint32_t a0);
uint32_t func_023476(uint32_t d5, uint32_t a0);
void func_02349E(uint32_t a0);
void func_0234F6(uint32_t a0);
void func_02352A(uint32_t a0);
void func_023542(uint32_t a0);
void func_023552(uint32_t a0);
void func_02356E(uint32_t a0);
void func_02357E(void);
void func_023580(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_0235AC(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_0235D8(uint32_t d3, uint32_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_023620(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_02364C(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_023678(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_0236A4(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_0236D0(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_0236FC(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_023728(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a1, uint32_t *p_a5);
void func_023754(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_02376A(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_02377E(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_023792(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0237A6(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a5);
void func_0237BA(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0237CE(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0237E0(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t a6, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a5);
void func_0237EA(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0237FE(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_023810(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t a6, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_023844(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
uint32_t func_023856(uint32_t a0, uint32_t a1);
void func_023874(void);
void func_023876(uint32_t a0);
void func_02387A(void);
void func_02387C(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_02388C(uint32_t a0, uint32_t *p_d7, uint32_t *p_a1);
uint32_t func_0238A0(uint32_t a0, uint32_t a1);
void func_0238E4(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_023926(uint32_t a0);
void func_023942(uint32_t a0);
uint32_t func_02394C(uint32_t count, uint32_t a0);
void func_023992(uint32_t a0);
void unreached_0239f6(uint32_t a0);
void func_0239FE(uint32_t a0, uint32_t *p_count, uint32_t *p_a1);
uint32_t func_023A26(uint32_t count, uint32_t a0);
uint32_t func_023A2E(uint32_t count, uint32_t a0);
uint32_t func_023A34(uint32_t count, uint32_t a0);

/* game_13.c: the game's functions, part 13 (in the order of their 68000 addresses) */
uint32_t func_023A38(uint32_t count, uint32_t a0);
void func_023A72(uint32_t a0);
uint32_t func_023A98(uint32_t a0);
uint32_t func_023AD2(uint8_t d0, uint32_t a1);
void func_023AE4(uint32_t a0);
void func_023AF0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_023B32(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_023B3E(uint32_t a0);
void func_023B6C(uint32_t a0);
void func_023B80(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_023BB2(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
uint32_t func_023BBE(uint32_t d6, uint32_t a0);
void func_023BF4(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_023C08(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_023C1A(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count);
void func_023C72(uint32_t a0);
void func_023C9C(uint32_t a0);
void func_023CBC(void);
void func_023CBE(uint32_t a0);
void func_023CD4(uint32_t a0);
void func_023CF0(uint32_t a0);
void func_023D18(uint32_t a0);
void func_023D20(uint32_t a0, uint32_t a2);
void stream_handler_023d3c(uint32_t a0, uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_a6);
void func_023D64(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count);
void stream_handler_023db0(uint32_t a0, uint32_t a4);
void stream_handler_023db4(uint32_t a4);
void stream_handler_023dba(uint32_t a4);
uint32_t func_023DC0(uint32_t d0, uint32_t a0);
void func_023DDA(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_023DFA(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_023E16(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_023E32(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_023E62(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_023E7E(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_023E8C(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_023EAE(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_023EC2(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_023ED4(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_023EFE(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_023F6C(void);
void func_023F6E(uint16_t d6, uint16_t d7, uint32_t a0);
void func_023F78(uint16_t d6, uint32_t d7, uint32_t a0);
void func_023F96(uint8_t d1, uint32_t a0);
void func_023FC2(uint32_t d3, uint32_t d4, uint32_t d5, uint32_t d6, uint32_t a0, uint32_t a1, uint32_t a2, uint8_t sr_system);
uint32_t func_023FCA(uint32_t d7, uint32_t a0);
uint32_t func_023FEC(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_024008(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_024024(uint32_t a0);
uint32_t func_024034(uint32_t a0);
uint32_t func_024046(uint32_t a0, uint32_t a6);
void func_024096(void);
void func_024098(uint32_t a0);
void func_0240A4(uint32_t d3, uint32_t d4, uint32_t d5, uint32_t d6, uint32_t a0, uint32_t a1, uint32_t a2, uint8_t sr_system);
uint32_t func_0240AC(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_0240C0(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_0240D4(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_0240E8(uint32_t a0);
uint32_t func_0240F0(uint32_t a0);
uint32_t func_0240F8(uint32_t a0);
void func_024126(void);
void unreached_024128(uint16_t d7, uint32_t a0);
void unreached_02413c(uint16_t d7, uint32_t a0);
uint32_t func_024150(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_024164(uint32_t d4, uint16_t d7, uint32_t a0);
void func_024178(uint32_t a0);
void func_024180(uint32_t a0);
uint32_t func_024188(uint32_t a0);
uint32_t func_024190(uint32_t a0);
void func_0241B8(void);
void func_0241BA(uint32_t a0);
void func_0241C6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_0242B4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_0242CA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_0242D4(uint32_t a0, uint32_t a6, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_0242F2(uint8_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5, uint32_t *p_a6);
void func_02430A(uint32_t a0);
void func_024320(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
uint32_t func_024354(uint32_t a0, uint32_t a2);
void func_02436E(uint32_t a0);
uint32_t func_024398(uint32_t a0, uint32_t a2);
void func_0243C2(uint32_t a0, uint32_t *p_count, uint32_t *p_a2);
void func_0243E2(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a1);
void func_024402(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a1);
void func_024422(uint32_t a0, uint32_t *p_count, uint32_t *p_count_2);
void func_024466(uint32_t a0, uint32_t *p_count, uint32_t *p_count_2);
void func_0244B8(void);
void func_0244BA(uint32_t a0);
void func_0244CC(uint32_t a0);
void func_0244EE(uint32_t d3, uint32_t d4, uint32_t d5, uint32_t d6, uint32_t a0, uint32_t a1, uint32_t a2, uint8_t sr_system);
uint32_t func_0244F6(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_024512(uint32_t a0);
void func_02456C(void);
void func_02456E(uint32_t a0);
void func_024594(uint32_t d3, uint32_t d4, uint32_t d5, uint32_t d6, uint32_t a0, uint32_t a1, uint32_t a2, uint8_t sr_system);
uint32_t func_02459C(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_0245B8(uint32_t a0);
void func_0245F0(void);
void func_0245F2(uint32_t a0);
void func_024614(uint32_t d3, uint32_t d4, uint32_t d5, uint32_t d6, uint32_t a0, uint32_t a1, uint32_t a2, uint8_t sr_system);
void func_02461C(uint32_t a0, uint32_t *p_d1, uint32_t *p_a1);
void func_024620(uint32_t a0, uint32_t *p_d1, uint32_t *p_a1);
uint32_t func_024624(uint32_t d1, uint32_t a0, uint32_t a1);
uint32_t func_02465C(uint32_t a0, uint32_t a2);
void func_024676(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6);
uint32_t func_0246A0(uint32_t d6, uint32_t d7, uint32_t a0);
void func_0246E8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2);
void func_02471A(uint8_t d0, uint32_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
uint32_t func_0247C6(uint32_t count, uint32_t a0);
void stream_handler_0247fa(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5);
void func_024818(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_024834(uint32_t a0, uint32_t *p_count, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
void func_024878(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0248E0(uint32_t a0);
void func_0248FE(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
uint32_t func_02497E(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_02499A(uint32_t a0);
void func_0249BC(void);
void func_0249BE(void);
void func_0249C0(void);

/* game_14.c: the game's functions, part 14 (in the order of their 68000 addresses) */
void func_0249C2(uint32_t a0);
void func_0249D8(uint32_t a0);
uint32_t func_0249EE(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_024A0E(uint32_t d4, uint16_t d7, uint32_t a0);
void func_024A2E(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
uint32_t func_024A4E(uint32_t a0);
uint32_t func_024A62(uint32_t a0);
uint32_t func_024A76(uint32_t a0);
void func_024AAC(uint32_t a0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_024AE6(void);
void func_024AE8(uint32_t a0);
void func_024B12(uint32_t d3, uint32_t d4, uint32_t d5, uint32_t a0, uint32_t a2, uint8_t sr_system);
void func_024B62(uint32_t a0);
void func_024B68(uint32_t a0);
uint32_t func_024B84(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_024B9C(uint32_t a0);
void func_024BCA(void);
uint32_t func_024BCC(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_024BE0(uint32_t a0);
void func_024C42(void);
uint32_t func_024C44(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_024C60(uint32_t a0);
void func_024C8E(uint32_t a0);
void func_024C9E(void);
uint32_t func_024CA0(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_024CB8(uint32_t a0);
void func_024CE8(void);
void func_024CEA(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_a1);
void func_024D16(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_a1);
void func_024D42(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_a1);
uint32_t func_024D6E(uint32_t a0);
uint32_t func_024D7A(uint32_t a0);
uint32_t func_024D80(uint32_t a0);
uint32_t func_024D8A(uint8_t d0, uint32_t a0);
uint32_t func_024DD8(uint32_t a0, uint32_t a1);
void func_024DDE(uint32_t a0);
uint32_t func_024DEE(uint32_t a0, uint32_t a1);
void func_024E10(uint32_t a0);
void func_024E38(uint32_t a0);
void func_024E5A(uint32_t a0);
void func_024E6A(uint32_t a0);
void func_024E7A(uint32_t a0);
void func_024EDA(uint32_t a0);
void func_024EEA(uint32_t a0);
void func_024EFA(uint32_t a0);
void func_024F24(uint32_t d3, uint32_t d4, uint32_t d5, uint32_t a0, uint32_t a2, uint8_t sr_system);
void func_024F72(uint32_t a0);
void func_024F80(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_024F9C(uint32_t a0);
void func_024FE6(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_024FF8(uint32_t a0);
void func_025056(uint32_t a0);
void func_025092(uint8_t d0, uint8_t d2);
uint32_t func_0250B4(uint32_t d6, uint32_t d7, uint32_t a0, uint32_t a6);
void func_0250D6(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_0250F6(uint32_t a0);
void func_025164(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_02516C(uint32_t a0);
void func_0251B4(uint32_t a0);
void func_025230(uint32_t a0);
uint32_t func_025248(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_025260(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_025278(uint32_t a0);
uint32_t func_02527E(uint32_t a0);
void func_0252BA(uint32_t a0);
void func_0252EA(uint32_t a0);
void func_0253CC(uint16_t d6, uint8_t d7, uint32_t a0, uint32_t a6);
uint32_t func_025458(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_02546C(uint32_t a0);
void func_0254B8(uint32_t a0);
uint32_t func_0254D0(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_0254E4(uint32_t a0);
uint32_t func_025530(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_025544(uint32_t a0);
uint32_t func_025590(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_0255A4(uint32_t a0);
uint32_t func_0255F0(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_025604(uint32_t a0);
void func_025650(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_025668(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
uint32_t func_025680(uint32_t a0);
void func_0256CE(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_025772(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
uint32_t func_025830(uint32_t a0, uint32_t a1);
uint32_t func_02583E(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_02585E(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_02587E(uint32_t a0);
uint32_t func_02588C(uint32_t a0);
void func_0258A2(uint32_t a0);
void func_0258F2(uint32_t a0);
uint32_t func_025910(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_02592C(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_02595C(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_025978(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_025994(uint32_t a0);
uint32_t func_02599C(uint32_t a0);
uint32_t func_0259CE(uint32_t a0);
uint32_t func_0259D4(uint32_t a0);
uint32_t func_0259E2(uint32_t a0);
void func_025A3E(void);
void func_025A40(void);
void func_025A42(void);
void stream_handler_025a44(uint32_t a0, uint32_t a4);
void stream_handler_025a4c(uint32_t a4, uint32_t *p_a5, uint32_t *p_a6);
void stream_handler_025a5a(uint32_t a4);
void func_025A60(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_025A7C(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_025A98(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_025AB4(uint32_t a0);
uint32_t func_025ABC(uint32_t a0);
uint32_t func_025AC2(uint32_t a0, uint32_t a6);
uint32_t func_025AF2(uint32_t a0);
void func_025B48(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_025BAC(uint32_t a0);
void func_025BBA(void);
void func_025BBC(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_025BD4(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_025BEC(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_025C04(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_025C1C(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);

/* game_15.c: the game's functions, part 15 (in the order of their 68000 addresses) */
void func_025C34(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_025C4C(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_025C64(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_025C72(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_025C80(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_025C8E(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_025C9C(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_025CAA(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_025CB8(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_025CDC(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_025D06(uint32_t a0, uint32_t a1);
void func_025DD8(uint32_t a0);
void func_025DE6(uint32_t a0);
void unreached_025e00(uint32_t a0);
void func_025E14(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_025E48(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
uint32_t func_025E6C(uint32_t a0);
void func_025EA2(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_025ED0(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_025EEA(void);
void func_025EEC(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_025EFA(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
uint32_t func_025FDC(uint32_t a0, uint32_t a1);
uint32_t func_025FFE(uint32_t a0, uint32_t a1);
uint32_t func_026016(uint32_t a0, uint32_t a1);
void func_026028(uint32_t a0);
void func_026062(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_02608A(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void stream_handler_0260dc(uint32_t a4);
void func_0260E4(uint16_t d7, uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
uint32_t func_026124(uint32_t a0);
uint32_t func_026130(uint32_t a0);
uint32_t func_02613C(uint32_t a0);
void func_02617C(uint32_t a0);
void func_026190(uint32_t a0);
void func_0261B0(uint32_t a0);
void func_0261C4(uint32_t a0);
void func_0261E0(uint32_t a0);
void func_0261EE(uint32_t a0);
void func_026222(uint32_t a0);
void func_02623E(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_026256(void);
void func_026268(uint16_t d7, uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_0262A0(uint32_t a0);
void func_0262C6(uint32_t a0);
void func_0262D2(uint32_t a0);
void func_026300(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
uint32_t func_026322(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_026346(uint32_t a0);
void func_026388(uint32_t a0);
uint32_t func_0263A0(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_0263B4(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_0263C8(uint32_t a0);
uint32_t func_0263D0(uint32_t a0);
uint32_t func_0263F6(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_02640A(uint32_t a0);
void func_026430(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_02645C(uint32_t a0, uint32_t *p_count, uint32_t *p_a1);
void func_0264E2(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_026568(uint32_t a0);
void unreached_026584(void);
void func_026586(uint32_t a0);
void func_0265A2(uint32_t a0);
void func_0265AC(void);
void func_0265AE(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a1);
void func_0265D6(uint32_t a0, uint32_t *p_count, uint32_t *p_a1);
void func_02666C(uint32_t a0);
void func_0266AE(uint32_t a0);
void func_0266E6(uint32_t a0);
void func_026710(uint32_t a0);
uint32_t func_026726(uint32_t d6, uint32_t a0);
void func_0267A0(void);
void func_0267A2(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0267CA(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_026830(uint32_t a0);
void func_02684E(uint32_t a0);
void func_026876(uint32_t a0);
void func_026894(uint32_t a0);
void func_0268BC(uint32_t a0);
void func_0268C2(uint32_t a0);
void func_026902(void);
void unreached_026904(uint32_t a0);
uint32_t stream_handler_026908(uint32_t d0, uint32_t a0);
void func_0269BE(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_a1, uint32_t *p_a2);
uint32_t func_0269DE(uint32_t a0);
void func_026A5A(uint32_t a0, uint32_t *p_d1, uint32_t *p_a1, uint32_t *p_a2);
uint32_t func_026AAA(uint32_t a0, uint32_t a2);
uint32_t func_026AB4(uint32_t a0, uint32_t a2);
void func_026B00(uint32_t a0);
void func_026B14(void);
void func_026B46(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
uint32_t func_026B5E(uint32_t a0);
void func_026BBC(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_026C46(void);
void func_026C62(uint16_t d7, uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
uint32_t func_026C7E(uint32_t a0);
void func_026CC6(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
uint32_t func_026D26(uint32_t a0, uint32_t a1);
uint32_t func_026D3E(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_026D5E(uint32_t a0);
void func_026DA0(uint32_t a0);
void func_026DC6(uint32_t a0);
void func_026DD4(uint32_t a0);
void func_026DF8(void);
void func_026DFA(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_a1);
uint32_t func_026E0E(uint32_t a0);
uint32_t func_026E66(uint32_t a0, uint32_t a1);
void func_026E82(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_026EA6(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_02705A(uint32_t a0, uint32_t *p_count, uint32_t *p_d6, uint32_t *p_a5);
void func_02706E(uint32_t a0, uint32_t *p_d6, uint32_t *p_a1);
void func_027098(uint32_t a0);
void func_0270B8(uint32_t a0, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_carry);
void func_0270BE(uint32_t a0, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_carry);
void func_02712C(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_0272E4(uint32_t a0, uint32_t *p_d1, uint32_t *p_count, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0272FC(uint32_t a0, uint32_t *p_d3, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_02730A(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
void func_027322(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_02734C(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6);

/* game_16.c: the game's functions, part 16 (in the order of their 68000 addresses) */
uint32_t func_027368(uint32_t a0);
void func_02737A(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
void func_02739C(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
void func_0273B4(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_a1);
void func_0273C8(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_a1);
void func_0273DC(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_a1);
void func_0273F0(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_a1);
void func_027404(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_a1);
void func_027418(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_a1);
void func_02742C(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_a1);
void func_027440(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_a1);
void func_027454(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_027468(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4);
void func_02747E(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4);
void func_027494(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4);
void func_0274A8(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4);
void func_0274BC(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4);
void func_0274D0(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4);
void func_0274E4(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4);
void func_0274F8(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4);
uint32_t func_02750A(uint8_t d0, uint16_t d1, uint16_t d2, uint32_t a0);
uint32_t func_027536(uint32_t a0);
void func_027548(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
uint32_t func_027558(uint32_t a0);
void func_02756C(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
void func_027584(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
uint32_t func_02759C(uint32_t a0);
uint32_t func_0275B0(uint32_t a0);
uint32_t func_0275C0(uint32_t a0);
uint32_t func_027600(uint32_t d1, uint32_t a0);
void func_02763A(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
void func_027652(uint32_t a0);
void func_027690(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_0276B6(uint32_t a0);
void func_0276D2(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_02774C(uint32_t a0);
void func_027768(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_0277E2(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_a1);
uint32_t func_0277F6(uint32_t a0);
uint32_t func_027822(uint32_t a0, uint32_t a1);
uint32_t func_027852(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_02786E(uint32_t a0);
void func_0278C8(uint32_t a0);
void func_027914(uint32_t a0);
void func_02791E(void);
void func_02792E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2);
void func_027968(uint32_t a0, uint32_t *p_d0, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
void func_02798C(uint32_t a0, uint32_t *p_count, uint32_t *p_a1);
void func_0279A4(uint32_t a0);
void func_0279D8(uint32_t a0);
void func_027A02(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6);
void func_027A3C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
void func_027A70(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
void func_027ABC(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
void func_027AFA(uint32_t d7, uint32_t a0);
void unreached_027b2c(uint32_t a0);
void func_027B44(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6);
void func_027BA8(uint32_t a0);
void func_027BEC(uint32_t a0);
void func_027BFC(uint32_t d7, uint32_t a0);
void func_027C38(uint32_t a0);
void func_027C72(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
void func_027CB0(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6);
void func_027CEC(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6);
void func_027D28(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1);
uint32_t func_027D50(uint32_t a0);
uint32_t func_027D8A(uint32_t d0, uint32_t a0);
uint32_t func_027DE0(uint32_t d0, uint32_t a0);
uint32_t func_027E24(uint32_t d0, uint32_t a0);
void func_027E68(uint32_t a0);
uint32_t func_027EBA(uint32_t d0, uint32_t a0);
uint32_t func_027EE6(uint32_t d0, uint32_t a0);
uint32_t func_027F14(uint32_t d0, uint32_t a0);
uint32_t func_027F48(uint32_t d0, uint32_t a0);
void func_027F62(uint32_t a0);
void func_027F7E(uint32_t a0);
void func_027F8E(void);
void func_027F90(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2);
void func_027FB4(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_a1);
void func_028018(uint32_t a0, uint32_t *p_d0, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
void func_028060(uint32_t a0, uint32_t *p_count, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_a1, uint32_t *p_a2);
void func_0280DE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
void func_02810E(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
void func_028130(uint32_t a0, uint32_t *p_d0, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
void func_02818A(uint32_t a0);
void func_0281E2(uint32_t a0);
void func_0281F2(uint32_t a0, uint32_t *p_d0, uint32_t *p_a1);
void func_02820C(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
void func_028234(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6);
void func_02825C(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6);
void func_0282A0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_a1, uint32_t *p_a2);
void func_0282D0(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2);
void func_028310(uint32_t a0, uint32_t *p_count, uint32_t *p_d1, uint32_t *p_a1, uint32_t *p_a2);
void func_028344(uint32_t a0);
void func_028360(uint32_t a0);
uint32_t func_0283BA(uint32_t a0);
void func_028430(uint32_t a0);
void func_028464(uint32_t a0);
void func_0284C8(uint32_t a0, uint32_t *p_count, uint32_t *p_d1, uint32_t *p_a1, uint32_t *p_a2);
uint32_t stream_handler_028506(uint32_t d0, uint32_t a0, uint32_t a4);
void func_028526(uint32_t a0, uint32_t *p_d0, uint32_t *p_a1, uint32_t *p_carry);
uint32_t func_02856A(uint32_t a0);
void stream_handler_028580(uint32_t a0, uint32_t a4);
void stream_handler_02859a(uint32_t a0, uint32_t a4);
uint32_t func_0285A2(uint32_t d0, uint32_t a0);
void func_0285EC(uint32_t *p_count, uint32_t *p_a1);
uint32_t func_028624(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_028640(uint32_t a0);
void func_02866E(uint32_t a0);
void func_028674(void);
uint32_t func_028676(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_028692(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_0286AE(uint32_t a0);
uint32_t func_0286D2(uint32_t a0);
uint32_t func_0286F6(uint32_t a0);
void func_028756(void);
void func_028758(uint32_t a0);
void func_028786(void);
void func_028788(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_0287AC(uint32_t a0);

/* game_17.c: the game's functions, part 17 (in the order of their 68000 addresses) */
void func_0287D0(uint32_t a0);
void func_0287F6(uint32_t a0);
void func_028814(uint32_t a0);
void func_028826(uint32_t a0);
void func_028848(uint32_t a0);
void func_02886C(uint32_t a0);
void func_028886(uint32_t a0);
void func_02889E(uint32_t a0);
void func_0288B4(uint32_t a0);
void func_0288DC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_028900(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
void func_028928(uint32_t a0, uint32_t *p_d6, uint32_t *p_d7);
uint32_t func_02896E(uint32_t a0, uint32_t a1);
uint32_t func_0289C0(uint32_t a1);
void func_0289D4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_0289FE(uint32_t a0);
void func_028A0C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_028A48(uint32_t a0);
void func_028AA4(uint32_t a0);
void func_028AB0(void);
void func_028AB2(uint32_t a0);
void func_028AC8(uint32_t a0);
void func_028ADC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_028B12(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_028B2C(uint32_t a0);
void func_028B4C(uint32_t a0);
void func_028B90(uint32_t a0);
void func_028BA0(void);
void func_028BA2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
uint32_t stream_handler_028bd0(uint32_t d0, uint32_t a0);
uint32_t stream_handler_028bd6(uint32_t d0, uint32_t a0);
uint32_t func_028C0C(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_028C20(uint32_t a0);
void func_028C3C(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_028C5C(uint32_t a0, uint32_t *p_d1, uint32_t *p_count, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
void func_028CBC(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_028D20(uint32_t a0);
void func_028D42(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_028D5E(uint32_t a0);
void func_028D66(uint32_t a0);
void func_028D7C(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_028DA6(uint32_t a0, uint32_t *p_count, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
void func_028DDC(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_028DEE(uint32_t d7, uint32_t a0, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
void func_028E0E(uint32_t d7, uint32_t a0, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
void func_028E2A(uint32_t a0, uint32_t a1, uint32_t *p_d5, uint32_t *p_d6);
uint32_t func_028E7C(uint32_t d6, uint32_t d7, uint32_t a0);
void func_028EA4(uint32_t *p_a1, uint32_t *p_carry);
uint32_t func_028EC8(uint32_t a1);
uint32_t func_028EE4(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_028F00(uint32_t a0);
void func_028F3C(uint32_t a0);
void func_028F7A(void);
void func_028F7C(uint32_t a0);
uint32_t func_028F8C(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_028FA8(uint32_t a0);
void func_028FF6(void);
uint32_t func_028FF8(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_029014(uint32_t a0);
void func_029028(uint16_t d0, uint16_t d1, uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_029040(uint16_t d0, uint16_t d1, uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_029058(uint32_t a0);
uint32_t func_029066(uint32_t a0);
uint32_t func_02906C(uint32_t a0);
void func_0290A4(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0290D4(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_029116(uint32_t a0);
void func_02913C(uint32_t a0);
void func_029166(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_count, uint32_t *p_a2);
uint32_t func_0291B8(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_0291D4(uint32_t a0);
void func_02924C(uint32_t a0);
void func_029288(uint32_t a0);
void func_0292A4(void);
void func_0292A6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
void func_0292CE(uint32_t a0);
void func_0292F2(uint32_t a0);
void func_029314(uint32_t a0);
void func_029358(uint32_t a0);
void func_029370(uint32_t a0);
void func_0293A2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
void func_0293C2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
void func_029402(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6);
void func_02943E(uint32_t a0);
void func_02944A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
uint32_t func_02946C(uint32_t d0, uint32_t a0);
void func_02948E(uint32_t a0);
uint32_t func_02949E(uint32_t d0, uint32_t a0);
void func_0294D2(uint32_t a0);
void func_0294DE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_02950A(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_029516(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_029606(uint32_t a0);
void func_029626(uint32_t a0);
void func_02965C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d5, uint32_t *p_d6);
void func_02968E(uint32_t a0);
void func_02969A(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6);
void func_0296BA(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6);
uint32_t func_02971C(uint32_t d6, uint32_t a0);
void func_029754(void);
void func_02975E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1);
void func_02978E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1);
void func_0297DC(uint32_t a0);
void func_02980C(uint32_t a0);
void func_02983A(uint32_t a0);
void func_029850(uint32_t a0);
void func_029864(uint32_t a0);
void func_029874(void);
void func_029876(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_a1, uint32_t *p_carry);
void func_0298CE(uint8_t d1, uint32_t a0, uint32_t *p_d0, uint32_t *p_carry);
void func_0298EE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_a1, uint32_t *p_carry);
void func_029948(uint16_t d7, uint32_t a0);
void func_029968(uint32_t a0);
void func_029994(uint32_t a0);
void func_0299B2(uint32_t a0);
void func_0299C0(void);
uint32_t func_0299C2(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_0299E2(uint32_t a0);
void func_029A60(uint32_t a0);
void func_029AB6(uint32_t a0);

/* game_18.c: the game's functions, part 18 (in the order of their 68000 addresses) */
void func_029AD0(uint32_t a0);
void func_029ADA(void);
void func_029ADC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_029B58(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
uint32_t func_029B90(uint32_t a0, uint32_t a1);
uint32_t func_029BAA(uint32_t a0);
void func_029C06(uint32_t a0);
void func_029C32(uint32_t a0);
void func_029C48(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
uint32_t func_029C84(uint32_t a0, uint32_t a1);
uint32_t func_029CE6(uint32_t a0);
void func_029D30(uint32_t a0);
void func_029D8E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
uint32_t func_029DCA(uint32_t d7, uint32_t a0);
void func_029DFA(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_029E44(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
uint32_t func_029E7E(uint32_t a0);
void func_029E8E(uint8_t d0, uint32_t a0);
void func_029EB8(uint32_t d7, uint32_t a0);
uint32_t func_029EFC(uint32_t d0, uint32_t a0);
void func_029F5A(uint32_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void unreached_029fa6(void);
void func_029FB8(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
uint32_t func_02A018(uint32_t d0, uint32_t d7, uint32_t a0);
void func_02A0C0(uint16_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_a1);
void unreached_02a0fc(uint32_t a0);
uint32_t func_02A110(uint32_t d6, uint32_t a0);
void func_02A130(uint32_t a0, uint32_t *p_d6, uint32_t *p_carry);
void func_02A158(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_02A194(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1);
void func_02A1E4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
void func_02A212(uint32_t a0, uint32_t a4, uint32_t a6, uint32_t *p_d5, uint32_t *p_d6);
void func_02A26E(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6);
void func_02A2E0(uint32_t a0);
void func_02A310(uint32_t a0);
void func_02A32C(uint32_t a0);
void func_02A384(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_02A3C2(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_02A402(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
void func_02A422(uint32_t a0, uint32_t *p_d1, uint32_t *p_d5, uint32_t *p_d6);
void func_02A454(uint8_t d7, uint32_t a0);
void func_02A4AA(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6);
void unreached_02a530(uint32_t a0);
void func_02A558(uint32_t a0);
void func_02A57A(uint32_t a0);
void func_02A588(uint32_t a0);
void func_02A5A4(uint32_t a0);
void func_02A5B4(uint32_t a0);
void func_02A5C2(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_02A5E4(uint32_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_02A62E(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_02A68A(uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_02A6AC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_02A6F4(uint32_t a0, uint32_t *p_d4, uint32_t *p_d6);
void func_02A714(uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_02A73A(uint32_t a0);
void func_02A74A(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_02A778(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_02A7A8(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_02A7CE(uint32_t a0);
void func_02A7DE(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_02A80C(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_02A832(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_02A860(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_02A888(uint32_t a0);
void func_02A8AC(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_02A8E6(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_02A91A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_02A952(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_02A972(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_02A9CE(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_02AA36(uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_02AA58(uint32_t d0, uint32_t d7, uint32_t a0);
void func_02AA70(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_02AAA2(uint32_t d4, uint32_t a0);
void func_02AAE2(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_02AB2A(uint32_t a0);
void func_02AB40(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1);
void func_02AB58(uint32_t a0);
void func_02AB66(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1);
uint32_t func_02AB84(uint32_t d0, uint32_t d7, uint32_t a0);
void func_02AB9E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_02ABDC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d6);
void func_02AC28(uint32_t *p_count, uint32_t *p_d6);
void func_02AC4C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_02AD24(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_02ADAE(uint32_t a0, uint32_t *p_d1, uint32_t *p_a1, uint32_t *p_a2);
void func_02ADDA(uint32_t a0);
void func_02ADF4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_02AE28(uint32_t a0);
void func_02AE64(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_02AE7E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_02AF1C(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_02AF5E(uint32_t a0);
void func_02AF70(void);
void func_02AF72(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_02AF9C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1);
void func_02AFDC(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_02B038(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_02B08E(uint32_t a0);
void func_02B0BE(uint32_t a0);
void func_02B0E2(uint32_t a0, uint32_t *p_d0, uint32_t *p_a1, uint32_t *p_carry);
void func_02B106(uint32_t a0, uint32_t a1, uint32_t *p_d0, uint32_t *p_carry);
void func_02B12A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_a1, uint32_t *p_carry);
void func_02B17C(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_a1);
uint32_t func_02B198(uint32_t a0);
void func_02B1D8(uint32_t a0);
uint32_t func_02B1FE(uint32_t a0);
uint32_t func_02B222(uint32_t a0);
void func_02B236(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void stream_handler_02b314(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5);
void func_02B332(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_02B34A(uint32_t a0);
void func_02B37E(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_02B3B6(uint32_t a0);
uint32_t func_040FE2(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_04100A(uint32_t a0);
void func_041034(void);
void func_041036(void);
uint32_t func_041038(uint32_t d4, uint16_t d7, uint32_t a0);

/* game_19.c: the game's functions, part 19 (in the order of their 68000 addresses) */
uint32_t func_041060(uint32_t a0);
uint32_t func_04106E(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_041096(uint32_t a0);
uint32_t func_0410A6(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_0410CE(uint32_t a0);
uint32_t func_0410DE(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_0410FA(uint32_t a0);
void func_041124(uint32_t d7, uint32_t a0);
void func_041142(void);
uint32_t func_041144(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_041160(uint32_t a0);
uint32_t func_041168(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_041184(uint32_t a0);
void func_0411AC(uint32_t a0);
void func_0411D4(uint32_t d7, uint32_t a0);
void func_0411FC(uint32_t a0);
uint32_t func_04120A(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_04121E(uint32_t a0);
void func_041254(void);
void func_041256(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d6);
uint32_t func_04126A(uint32_t a0);
uint32_t func_0412C6(uint32_t d6, uint32_t a0);
void func_0413A8(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d6);
uint32_t func_0413BC(uint32_t a0);
void func_0413C6(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d6);
uint32_t func_0413DA(uint32_t a0);
void func_0413E4(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_041404(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_041456(uint32_t a0);
void func_041462(uint32_t a0);
void func_041492(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_0414B0(uint32_t a0, uint32_t a4, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_0414D8(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_0414E8(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d6);
uint32_t func_0414FC(uint32_t a0);
uint32_t func_041530(uint32_t d6, uint32_t a0);
void func_04157E(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d6);
uint32_t func_041592(uint32_t a0);
uint32_t func_0415C4(uint32_t d6, uint32_t a0);
uint32_t func_041618(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_041640(uint32_t a0);
void func_0416A2(void);
void func_0416A4(void);
void func_0416A6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_0416C2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_0416EC(uint32_t a0);
void func_041704(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
uint32_t func_041720(uint32_t d6, uint32_t a0);
void func_041776(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_041782(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_041790(uint32_t a0);
void unreached_0417c6(uint32_t a0);
void func_0417E6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_041846(uint32_t a0);
void func_041868(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_041894(uint32_t a0);
void func_0418AE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_0418E0(uint32_t a0);
void func_041942(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_041980(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_041986(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_04199E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_0419F8(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d6);
uint32_t func_041A0C(uint32_t a0);
uint32_t func_041A40(uint32_t d6, uint32_t a0);
uint32_t func_041A5A(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_041A72(uint32_t a0);
void func_041AA6(uint32_t a0);
void func_041AE0(void);
void func_041AE2(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d6);
void func_041AF6(uint32_t a0, uint32_t *p_d4, uint32_t *p_d6);
void func_041AFE(uint32_t a0, uint32_t *p_d4, uint32_t *p_d6);
uint32_t func_041B60(uint32_t a0);
uint32_t func_041B82(uint32_t a0);
void func_041BB2(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d6);
void func_041BC6(uint32_t a0, uint32_t *p_d4, uint32_t *p_d6);
uint32_t func_041BD2(uint32_t a0);
uint32_t func_041BF6(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_041C16(uint32_t a0);
void func_041C60(void);
uint32_t func_041C62(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_041C82(uint32_t a0);
uint32_t func_041CBE(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_041CDE(uint32_t a0);
void func_041D64(void);
void func_041D66(uint16_t d7, uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_041D7A(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_041DF2(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
uint32_t func_041E1A(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_041E2E(uint32_t a0);
void func_041E72(void);
void func_041E74(uint32_t d0, uint16_t d7, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
uint32_t func_041E98(uint32_t a0);
void func_041F28(uint32_t d0, uint32_t *p_count, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_041F66(uint32_t d0, uint32_t *p_count, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_041F8E(uint32_t d0, uint32_t *p_count, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_041FA2(uint32_t d0, uint32_t *p_count, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_041FB4(void);
void func_041FB6(uint32_t d0, uint32_t *p_count, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_041FFA(uint16_t d7, uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
uint32_t func_042016(uint32_t a0);
void func_0420CA(uint32_t a0);
void func_0420CC(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_0420FC(uint32_t a0);
void func_04210E(uint32_t a0);
void func_042134(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_042154(uint32_t a0);
void func_042190(uint32_t a0);
void func_0421A4(uint32_t a0);
void func_0421B0(uint32_t a0);
void func_0421EE(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_04222E(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_042242(uint32_t a0);
void func_042292(void);
uint32_t func_042294(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_0422A8(uint32_t a0);
uint32_t func_0422B0(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_0422CC(uint32_t a0);
void func_0422FA(uint32_t a0);
void func_042318(uint32_t a0);

/* game_20.c: the game's functions, part 20 (in the order of their 68000 addresses) */
void func_042324(uint32_t a0);
uint32_t func_04233C(uint32_t d4, uint16_t d7, uint32_t a0);
void func_042348(uint32_t a0);
uint32_t func_04235C(uint32_t a0);
uint32_t func_042362(uint32_t a0);
void func_04237A(void);
uint32_t func_04238C(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_0423A2(uint32_t a0);
uint32_t func_0423B0(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_0423C6(uint32_t a0);
void func_0423E8(void);
void func_042400(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
uint32_t func_04242C(uint32_t a0);
void func_04247C(uint32_t a0);
void func_0424BE(uint32_t a0);
void func_0424E2(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_042564(uint32_t a0);
uint32_t func_042570(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_042590(uint32_t a0);
void func_0425B6(uint32_t a0);
uint32_t func_0425C4(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_042600(uint32_t a0);
void func_042650(uint32_t a0);
void func_042666(uint32_t a0);
void func_042692(uint32_t a0);
void func_04269E(uint32_t a0);
uint32_t func_0426C8(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_042708(uint32_t a0);
void func_04272C(uint32_t a0);
void func_04273E(uint32_t a0);
void func_042750(uint32_t a0);
void func_04276C(uint32_t a0);
void func_042778(uint32_t a0);
void func_04278C(uint16_t d7, uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
uint32_t func_0427B2(uint32_t a0);
void func_042806(void);
void func_042808(uint32_t a0);
void func_042810(uint32_t a0);
void func_04283C(uint32_t a0);
void func_04284E(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_042968(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
uint32_t func_042984(uint32_t a0);
void func_0429B4(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_0429E4(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_042A5C(uint32_t a0);
uint32_t func_042A62(uint32_t d4, uint16_t d7, uint32_t a0);
uint32_t func_042A76(uint32_t a0);
void func_042A9C(uint32_t a0);
void func_042AAA(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
uint32_t func_042ACA(uint32_t a0);
void func_042B36(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_0449EC(uint16_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a2, uint32_t *p_a5);
void func_044A08(uint32_t a0);
void func_044A34(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a2, uint32_t *p_a5);
void func_044AA2(uint32_t a0);
void func_044AB2(void);
void func_044AB4(uint16_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a2, uint32_t *p_a5);
void func_044AD0(uint32_t a0);
void func_044AFC(uint16_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a2, uint32_t *p_a5);
void func_044B18(uint32_t a0);
void func_044B2A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a2, uint32_t *p_a5);
void func_044B6A(uint16_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a2, uint32_t *p_a5);
void func_044B86(uint32_t a0);
void func_044BC0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a2, uint32_t *p_a5);
void func_044C82(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5);
void func_044CD6(uint16_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a2, uint32_t *p_a5);
void func_044CF2(uint32_t a0);
void func_044D40(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a2, uint32_t *p_a5);
void unreached_0456f0(uint32_t a0);
uint32_t func_0456F6(uint32_t a0, uint32_t a2);
void func_045702(uint32_t a0, uint32_t *p_d1, uint32_t *p_count, uint32_t *p_a2);
void func_045736(uint32_t a0, uint32_t *p_d1, uint32_t *p_count, uint32_t *p_a2);
void func_045786(uint32_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count, uint32_t *p_a2);
uint32_t func_0457E4(uint32_t d6, uint32_t a0, uint32_t a2);
uint32_t func_045808(uint32_t d6, uint32_t a0, uint32_t a2);
void func_045830(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2);
uint32_t func_045842(uint32_t a0, uint32_t a2);
void func_045858(uint32_t a0, uint32_t *p_d5, uint32_t *p_count, uint32_t *p_a2);
void func_04588C(uint32_t a0);
uint32_t func_0458AA(uint32_t a0, uint32_t a2);
void func_0458BA(uint32_t a0, uint32_t a2);
uint32_t func_0458CC(uint32_t a0, uint32_t a2);
uint32_t func_0458DA(uint32_t a0, uint32_t a2);
uint32_t func_045904(uint32_t a0, uint32_t a2);
void func_045920(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2);
void func_045946(uint16_t d6, uint32_t *p_d5, uint32_t *p_d7);
uint32_t func_045958(uint32_t a0, uint32_t a2);
void unreached_045984(uint32_t a0, uint32_t a2);
void func_04599A(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2);
void func_0459AA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_045A8E(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_045B56(uint32_t a0);
void func_045B6A(uint32_t a0);
void func_045B7E(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_045C1A(uint16_t d4, uint32_t a0);
void func_045C1C(uint32_t a0);
void func_045C4A(uint32_t a0);
void func_045C52(uint32_t a0);
void func_045C66(uint32_t a0);
void func_045C7A(void);
void func_045C7C(uint32_t a0);
void func_045C90(uint32_t a0);
void func_045CA4(uint32_t a0);
void func_045CB8(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_045D7C(uint16_t d4, uint32_t d6, uint32_t d7, uint32_t a0);
uint32_t func_045DC0(uint32_t d6, uint32_t a0);
void func_045E40(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_045FB2(uint16_t d4, uint32_t a0);
uint32_t func_045FB4(uint16_t d4, uint32_t d6, uint32_t d7, uint32_t a0);
void func_045FE6(uint16_t d0, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_0460BA(uint32_t d6, uint32_t a0);
uint32_t func_0460D4(uint32_t d6, uint32_t a0);
uint32_t func_0460D8(uint32_t d6, uint32_t a0);
void func_0460E0(uint16_t d0, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_0461B4(uint32_t d6, uint32_t a0);
uint32_t func_0461CE(uint32_t d6, uint32_t a0);
uint32_t func_0461D4(uint32_t d6, uint32_t a0);
void func_0461D8(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046204(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046278(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);

/* game_21.c: the game's functions, part 21 (in the order of their 68000 addresses) */
void func_0462EA(uint32_t a0);
void func_046374(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0463D8(uint32_t a0);
void func_0463EC(uint32_t a0);
void func_046400(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04642C(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04646E(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046478(uint32_t a0);
void func_0464B8(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0464BE(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0464EA(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046586(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046642(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0466A6(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0466D2(uint32_t a0);
void func_0466F0(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046744(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0467A8(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0467E2(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04681C(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046882(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_0468BC(uint32_t count, uint32_t a0);
void func_0468DA(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04690E(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_046936(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046996(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046A0A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046A44(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046A7E(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046A8A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_046A96(uint32_t count, uint32_t a0);
void func_046AA2(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046AAE(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_046ABA(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046AE4(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046B1E(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046B78(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t extend, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046BE4(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046C4E(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046C76(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046CA6(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046D1A(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046D42(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046D6C(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046DDA(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046E04(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046E18(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046E40(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046E58(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_046E84(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_046EB8(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046F0E(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046F78(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046FA2(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046FAC(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_046FBE(uint16_t d0, uint16_t d2, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_047064(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_047070(uint8_t d4, uint32_t a0, uint32_t a5);
uint32_t func_047098(uint32_t a0, uint32_t left_caller);
void func_0470CE(uint32_t a0);
void func_0470E4(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a5);
void func_0470E8(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count, uint32_t *p_d7, uint32_t *p_a5);
void func_047158(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04715C(uint32_t d3, uint32_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count, uint32_t *p_a5);
uint32_t func_04719A(uint32_t count, uint32_t a0);
void func_0471C6(uint32_t a0, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_carry);
void func_0471CE(uint32_t a0, uint32_t *p_d6, uint32_t *p_carry);
void func_0471D6(uint32_t a0, uint32_t *p_d6, uint32_t *p_carry);
void func_0471DC(uint32_t a0, uint32_t a6, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_carry);
void func_047226(uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_carry, uint32_t *p_extend);
void func_047258(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a5);
void func_04727E(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0472A6(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0472CC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_047304(uint32_t a0);
void func_04732C(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_04736E(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6);
void func_0473AC(uint32_t a0);
void func_0473B2(uint32_t a0);
void func_047400(uint32_t a0);
void func_04741A(uint32_t a0);
void func_047428(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_047440(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6);
void func_047478(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04749E(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0474C2(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_047532(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_047536(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_047590(uint32_t d6, uint32_t a0);
void func_04760C(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_047630(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6);
void func_047672(uint32_t a0);
void func_047678(uint32_t a0);
void func_0476CC(uint32_t a0);
void func_0476DC(uint32_t a0);
void func_0476E8(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_047714(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_047716(uint32_t d7, uint32_t a0);
uint32_t func_04777E(uint32_t d6, uint32_t a0);
void func_0477AE(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0477DA(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_047806(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_047820(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_047884(uint32_t a0);
void func_0478E0(uint32_t a0);
void func_04793E(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_047958(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6);
void func_047998(uint32_t a0);
void func_0479AC(uint32_t a0);
void func_0479FA(uint32_t a0);
void func_047A14(uint16_t d7, uint32_t a0);
void func_047A1C(uint32_t d7, uint32_t a0);
void func_047A4E(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_047A66(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6);
void func_047A9E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_047AC4(uint32_t a0);
void func_047B38(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_047B3A(uint32_t a0);
uint32_t func_047B8C(uint32_t d6, uint32_t a0);
void func_047B96(uint32_t a0);

/* game_22.c: the game's functions, part 22 (in the order of their 68000 addresses) */
void func_047C16(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_047C40(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6);
void func_047C80(uint32_t a0);
void func_047C84(uint32_t a0);
void func_047CD2(uint32_t a0);
void func_047CEC(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6);
void func_047D10(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_047D28(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6);
void func_047D60(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_047D86(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
uint32_t func_047DBE(uint32_t d6, uint32_t a0);
void func_047DCA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
uint32_t func_047E0A(uint32_t d6, uint32_t a0, uint32_t a1);
void func_047E62(uint32_t a0);
void func_047E88(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
uint32_t func_047EC0(uint32_t d6, uint32_t a0);
void func_047F02(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_047F2E(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_047F54(uint32_t d6, uint32_t a0);
void func_047F56(uint32_t a0);
uint32_t func_047FA8(uint32_t d6, uint32_t a0);
void func_047FC8(uint32_t a0);
void func_047FD4(uint32_t a0);
void func_047FEE(uint32_t a0);
void func_047FF2(uint32_t a0);
void func_048046(uint32_t a0);
void func_04805C(uint32_t a0);
void func_048066(uint32_t a0);
void func_048072(uint32_t a0);
void func_048086(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0480B8(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0480DC(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0480EE(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_048102(uint32_t a0);
void func_04815E(uint32_t a0);
void func_04819C(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_0481B6(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6);
void func_0481EE(uint32_t a0);
void func_048202(uint32_t a0);
void func_048250(uint32_t a0);
void func_048260(uint16_t d7, uint32_t a0);
void func_048268(uint32_t d7, uint32_t a0);
void func_04829A(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_0482B2(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6);
void func_0482EA(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04830C(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_048364(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0483E4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0483EC(uint16_t d5, uint16_t d6, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4);
void func_04840C(uint32_t a0);
void func_04841E(uint32_t d5, uint32_t d6, uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4);
uint32_t func_04843C(uint32_t d4, uint32_t a0);
void func_0484D0(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0485BC(void);
void func_0485BE(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0485E6(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0486FA(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_048770(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t extend, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_048898(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_048950(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04895E(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0489BA(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0489E2(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_048A2C(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_048A68(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_048A8E(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_048AAC(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_048ABA(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_048AE2(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_048AE8(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_048AEE(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_048B16(uint32_t a0);
void func_048B2A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_048B30(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_048B58(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_048BD6(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_048C1C(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t extend, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_048D24(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_048D2A(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_048D30(uint32_t a0, uint32_t *p_d6, uint32_t *p_a1);
void func_048D54(uint32_t a0, uint32_t *p_d6, uint32_t *p_a1);
void func_048D90(uint32_t a0, uint32_t *p_d6, uint32_t *p_a1);
void func_048DFC(uint32_t a0);
void func_048E3E(uint32_t a0);
void func_048E4A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_048E92(uint32_t a0);
void func_048EBC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
uint32_t func_048EE0(uint32_t d6, uint32_t a0);
uint32_t func_048F04(uint32_t d6, uint32_t a0);
void func_048F24(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_048F80(uint32_t a0);
void func_048F8E(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_048FB6(uint32_t a0);
void func_048FFC(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_04904A(uint32_t a0);
void func_04909E(uint32_t a0);
void func_0490E4(void);
void func_0490E6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_0491D2(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0492B8(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0492DA(uint32_t a0);
void unreached_0492fa(uint16_t d4, uint32_t a0);
void unreached_04931a(uint32_t a0);
void unreached_04932e(uint32_t a0);
void func_049342(uint32_t a0);
void func_049344(uint32_t a0);
void func_049372(uint32_t a0);
void func_04937A(uint32_t a0);
void func_04938E(void);
void func_049390(void);
void func_049392(uint32_t a0);
void func_0493A6(uint32_t a0);
void func_0493BA(uint16_t d0, uint16_t d2, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_049478(uint16_t d0, uint32_t a0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void unreached_04947a(uint16_t d0, uint32_t d1, uint32_t d3, uint16_t d4, uint32_t d7, uint32_t a0);
void func_0494AC(uint16_t d0, uint32_t a0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0494E0(uint16_t d0, uint16_t d2, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0495D2(uint32_t a0);
void unreached_0495f2(uint16_t d4, uint32_t a0);
void unreached_049612(uint32_t a0);

/* game_23.c: the game's functions, part 23 (in the order of their 68000 addresses) */
void unreached_049626(uint32_t a0);
void func_04963A(uint32_t a0);
void func_04963C(uint16_t d0, uint32_t a0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void unreached_04963e(uint16_t d0, uint32_t d1, uint32_t d3, uint16_t d4, uint32_t d7, uint32_t a0);
void func_04966C(uint16_t d0, uint32_t a0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_049670(uint16_t d0, uint16_t d2, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_049744(uint16_t d0, uint32_t a0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04975E(uint16_t d0, uint32_t a0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_049762(uint16_t d0, uint32_t a0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04976A(uint16_t d0, uint16_t d2, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04983E(uint16_t d0, uint32_t a0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_049858(uint16_t d0, uint32_t a0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04985E(uint16_t d0, uint32_t a0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_049862(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04988E(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0498D0(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_049946(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0499AA(uint32_t a0);
void func_0499BE(uint32_t a0);
void func_0499D2(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_0499FE(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_049A40(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_049A4A(uint32_t a0);
void func_049A8A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_049A90(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_049ABC(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_049AFE(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_049B6E(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_049BD2(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_049BFE(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_049C28(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_049C5E(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_049CC2(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_049CFC(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_049D36(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_049D9C(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_049DD6(uint32_t count, uint32_t a0);
void func_049DF4(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_049E20(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_049E48(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_049EA8(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_049F1C(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_049F56(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_049F90(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_049F9C(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_049FA8(uint32_t count, uint32_t a0);
void func_049FB4(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_049FC0(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_049FCC(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_049FF6(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04A030(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04A08A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t extend, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04A0F0(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04A15A(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04A182(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04A1AC(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04A21A(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04A242(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04A26C(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04A2DA(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04A304(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04A318(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04A340(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04A358(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_04A384(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_04A3B8(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04A40E(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04A478(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04A4A2(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04A4A6(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04A4B8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_04A4E4(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04A50A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_04A51E(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04A57C(uint32_t a0);
void func_04A5D8(uint32_t a0);
void func_04A5E4(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_04A602(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6);
void func_04A63A(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2);
void func_04A6BE(uint32_t a0);
void func_04A6D6(uint32_t a0);
void func_04A6EE(uint32_t a0);
void func_04A70C(uint32_t a0, uint32_t *p_d4, uint32_t *p_d6);
void func_04A742(uint32_t a0);
void func_04A74A(uint32_t a0);
void func_04A76C(uint32_t a0, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_carry);
void func_04A7BE(uint16_t d0, uint32_t a0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04A7EE(uint16_t d0, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04A81A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04A83C(uint16_t d0, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04A88E(uint32_t a0);
void func_04A8BC(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04A9A2(void);
void func_04A9A4(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04A9CC(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04AACA(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04AB40(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t extend, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04AC0E(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04AC2E(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04AC90(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04ACB8(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04ACF6(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04AD32(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04AD52(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04AD6C(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04AD72(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04AD9A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04ADA0(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04ADA6(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04ADBC(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04ADD6(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04ADDC(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04AE04(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04AE78(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04AEBE(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t extend, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04AF86(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04AF8C(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04AF92(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5);
void func_04B05E(void);
void func_04B060(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_left_caller);

/* game_24.c: the game's functions, part 24 (in the order of their 68000 addresses) */
void func_04B09C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_left_caller);
void unreached_04b0d0(uint32_t a0);
void func_04B0F8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_left_caller);
void func_04B0FE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_left_caller);
void func_04B14A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_left_caller);
void func_04B150(void);
void func_04B152(void);
void func_04B154(void);
void func_04B156(void);
void func_04B158(uint32_t a0);
void func_04B172(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
uint32_t func_04B1A2(uint32_t d6, uint32_t a0);
void func_04B1D6(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_04B1FA(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6);
void func_04B23A(uint32_t a0);
void func_04B24E(uint32_t a0);
void func_04B296(uint32_t a0);
void func_04B2A6(uint32_t a0);
void func_04B2B4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_left_caller);
uint32_t func_04B2EE(uint32_t a0);
void func_04B30C(uint32_t a0);
void func_04B31C(uint32_t d7, uint32_t a0);
void func_04B33E(uint32_t a0);
void func_04B36E(uint16_t d5, uint16_t d6, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4);
void func_04B374(uint32_t d5, uint32_t d6, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4);
void func_04B3A4(uint32_t a0);
void func_04B3D8(uint32_t a0);
void func_04B3F4(void);
uint32_t func_04B3F6(uint32_t a0, uint32_t a1);
void func_04B416(uint32_t a0);
void unreached_04b432(uint32_t a0);
uint32_t func_04B43E(uint32_t a0);
void func_04B4E6(uint32_t a0);
void func_04B4FA(uint32_t a0);
void func_04B51E(uint32_t a0);
void func_04B540(uint32_t a0);
void func_04B58E(uint32_t a0);
void func_04B5B6(void);
void unreached_04b5b8(uint16_t d0, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t d6, uint32_t a0, uint32_t a2);
void func_04B61A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_left_caller);
void func_04B642(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04B6B2(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04B6F8(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t extend, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_04B7DE(uint32_t a0, uint32_t left_caller);
void func_04B7FA(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count);
void func_04B850(uint32_t a0);
void func_04B894(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04B964(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04BA32(uint32_t a0);
void func_04BA46(uint32_t a0);
void func_04BA5A(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04BABC(uint32_t a0);
void func_04BABE(uint32_t a0);
void func_04BAEC(uint32_t a0);
void func_04BAF4(uint32_t a0);
void func_04BB08(uint32_t a0);
void func_04BB1C(uint32_t a0);
void func_04BB30(uint32_t a0);
void func_04BB44(uint32_t a0, uint32_t a5);
void func_04BB68(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_04BC32(uint32_t d6, uint32_t a0);
void func_04BCB2(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04BDF2(uint32_t a0);
uint32_t func_04BDF4(uint32_t d6, uint32_t a0);
void func_04BDF8(uint16_t d0, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_04BECC(uint32_t d6, uint32_t a0);
uint32_t func_04BEEA(uint32_t d6, uint32_t a0);
void func_04BEF2(uint16_t d0, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_04BFC6(uint32_t d6, uint32_t a0);
uint32_t func_04BFE0(uint32_t d6, uint32_t a0);
void func_04BFEA(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04C016(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04C08A(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04C10E(uint32_t a0);
void func_04C1A4(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04C208(uint32_t a0);
void func_04C21C(uint32_t a0);
void func_04C230(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04C25C(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04C29E(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04C2A8(uint32_t a0);
void func_04C2E8(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04C2EE(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04C31A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04C390(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04C464(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04C4C8(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04C4F4(uint32_t a0);
void func_04C512(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04C566(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04C5CA(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_04C63E(uint32_t d6, uint32_t a0);
void func_04C668(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04C6FA(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04C722(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04C752(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04C7C6(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04C7EE(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04C818(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04C886(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04C8B0(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04C8F4(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04C92E(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04C988(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void unreached_04c9fc(uint16_t d0, uint16_t d2, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t a0, uint32_t a2, uint8_t sr_system);
void func_04CAA2(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04CAD2(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_04CB0C(uint32_t d6, uint32_t a0);
void func_04CB2A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_04CB2E(uint32_t a0);
void func_04CB56(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04CB7C(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04CBAE(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04CC3C(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04CC42(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_04CC8C(uint32_t d6, uint32_t a0);
void func_04CC98(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04CCC4(uint32_t d7, uint32_t a0);
void func_04CD08(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04CD34(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);

/* game_25.c: the game's functions, part 25 (in the order of their 68000 addresses) */
void func_04CD6E(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04CD8A(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04CE22(uint32_t a0);
void func_04CE76(uint32_t a0);
void func_04CEB2(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_04CEDC(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6);
void func_04CF32(uint32_t a0);
void func_04CF46(uint32_t a0);
void func_04CF92(uint32_t a0);
void func_04CFA2(uint32_t a0);
void func_04CFAC(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04CFD8(uint32_t a0);
void func_04D00E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_04D010(uint32_t a0);
void func_04D070(uint32_t a0);
void func_04D0AC(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6);
void func_04D102(uint32_t a0);
void func_04D150(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04D17C(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
uint32_t func_04D1A2(uint32_t d6, uint32_t a0);
void func_04D1A4(uint32_t a0);
uint32_t func_04D1E4(uint32_t d6, uint32_t a0);
void func_04D238(uint32_t d7, uint32_t a0);
void func_04D29E(uint32_t a0);
void func_04D2AA(uint32_t a0);
void func_04D2F2(uint32_t a0);
void func_04D310(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04D338(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void unreached_04d412(uint32_t a0);
void func_04D44C(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04D4C2(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t extend, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04D602(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04D6BA(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04D6C8(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04D724(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04D74C(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04D796(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04D7D2(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04D7F8(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04D816(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void unreached_04d824(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t d6, uint32_t a0, uint32_t a2, uint8_t sr_system);
void func_04D84C(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t a0, uint32_t a2, uint8_t sr_system);
void func_04D852(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t a0, uint32_t a2, uint8_t sr_system);
void func_04D858(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t a0, uint32_t a2);
void func_04D880(uint32_t a0);
void func_04D894(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t d6, uint32_t a0, uint32_t a2, uint8_t sr_system);
void func_04D89A(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04D8C2(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04D936(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04D97C(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t extend, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04DA84(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04DA8A(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04DA90(void);
void func_04DAC8(void);
void func_04DAFE(void);
void func_04DB4A(void);
void func_04DB4C(void);
void func_04DB9A(void);
void func_04DCDC(void);
void func_04DD02(void);
void func_04DDE8(void);
void func_04DDF8(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_04DF12(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
void func_04DFF8(uint32_t d1, uint8_t d7, uint32_t *p_d3, uint32_t *p_d4);
void func_04E042(uint32_t d1, uint32_t *p_d3, uint32_t *p_d4);
void func_04E04E(void);
void func_04E0C2(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
void func_04E190(uint32_t d1, uint8_t d7, uint32_t *p_d3, uint32_t *p_d4);
void func_04E1DC(uint8_t d0, uint32_t a3, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a2, uint32_t *p_a5);
void func_04E25A(void);
void func_04E278(void);
void func_04E280(void);
void func_04E292(uint32_t a3, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_a2);
void func_04E2B4(uint32_t a3, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_a2);
void func_04E2EE(void);
void func_04E2F0(void);
void func_04E302(void);
void func_04E30C(void);
void func_04E316(void);
void func_04E33C(void);
void func_04E346(void);
void func_04E350(void);
void func_04E362(void);
void func_04E374(void);
void func_04E37E(void);
void func_04E388(uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a5);
void func_04E3A0(void);
void func_04E3AA(void);
void func_04E3B4(void);
void func_04E3C6(void);
void func_04E3D8(void);
void func_04E3E2(void);
void func_04E3EC(void);
void func_04E422(void);
void func_04E438(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_04E530(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_a6);
void func_04E566(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_a6);
uint32_t func_04E5A2(uint32_t a6);
void func_04E5DE(void);
void func_04E5F8(void);
void func_04E608(void);
void func_04E630(void);
void func_04E658(uint32_t *p_d1, uint32_t *p_d6, uint32_t *p_d7);
void func_04E6A6(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_04E7B0(uint32_t *p_d0, uint32_t *p_d1);
void func_04E7E6(uint32_t *p_d0, uint32_t *p_d1);
void func_04E820(uint32_t *p_d1, uint32_t *p_d6, uint32_t *p_d7);
void func_04E8B0(uint32_t *p_d1, uint32_t *p_d6, uint32_t *p_d7);
void func_04E8C0(uint32_t d3, uint32_t d4, uint32_t *p_d1, uint32_t *p_d6);
void func_04E8D6(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_04EA60(uint32_t a1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_04EAA2(uint32_t a1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6);
void func_04EAE8(uint32_t d2, uint16_t d3, uint8_t d7, uint32_t a2, uint32_t a3, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1);
void func_04EB8E(uint32_t a1, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d6);
void func_04EBCA(uint32_t a1, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d6);
void func_04EC0A(uint32_t d2, uint16_t d3, uint16_t d4, uint8_t d5, uint8_t d7, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d6, uint32_t *p_a1);
void func_04EC98(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3);
void func_04ECD0(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3);
void func_04ECFA(uint16_t d1, uint8_t d7, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_a2, uint32_t *p_a3);
void func_04ED2C(uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4);

/* game_26.c: the game's functions, part 26 (in the order of their 68000 addresses) */
void func_04ED6A(uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4);
void func_04EDAC(uint8_t d7, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_a2, uint32_t *p_a3);
void func_04EDF4(uint32_t *p_d2, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_04EE32(uint32_t *p_d2, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_04EE70(uint8_t d1, uint8_t d5, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t *p_d2, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_a6);
void func_04EEC0(uint32_t a4, uint32_t *p_a1, uint32_t *p_a6);
void func_04EEE4(uint32_t a4, uint32_t *p_count, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a6);
uint32_t func_04EEFE(uint8_t d1, uint32_t count_2);
void func_04EF0A(uint8_t d1, uint8_t d5, uint32_t a0, uint32_t a2, uint32_t *p_d6, uint32_t *p_a5);
void func_04EF2C(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5);
void func_04EF66(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5);
void func_04EFA0(uint8_t d1, uint8_t d5, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t *p_d2, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5);
uint32_t func_04F028(uint32_t a1, uint32_t a4);
uint32_t func_04F052(uint32_t a1);
void func_04F078(uint32_t *p_d2, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_04F0EC(uint32_t a4, uint32_t *p_a1, uint32_t *p_a6);
void func_04F110(uint32_t a4, uint32_t *p_count, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a6);
void func_04F124(uint32_t *p_d2, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
uint32_t func_04F1DA(uint32_t a1, uint32_t a4);
void func_04F204(uint8_t d1, uint32_t a0, uint32_t a2, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_04F21A(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_04F222(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_04F22A(uint32_t *p_d6, uint32_t *p_a4);
void func_04F23C(uint32_t *p_d2, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_04F250(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void unreached_04f270(void);
void func_04F272(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_04F292(uint32_t a1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_04F2AC(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_04F30E(uint8_t d5, uint32_t a1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_04F316(uint8_t d5, uint32_t a1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_04F32C(uint32_t a1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_04F346(void);
void func_04F3C2(uint8_t d5, uint32_t a1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count, uint32_t *p_a4);
void func_04F462(void);
void func_04F464(uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4);
void func_04F476(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_04F48A(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void unreached_04f49c(void);
void func_04F49E(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_04F4B0(uint32_t a1, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_04F4DE(uint32_t a1, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_04F528(uint32_t a1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5);
void func_04F538(uint32_t a1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_04F552(void);
void func_04F5AE(void);
void func_04F5B8(void);
void func_04F82C(uint8_t d0, uint16_t d5, uint32_t a0, uint32_t a1, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d7, uint32_t *p_a2);
void func_04F850(uint16_t d5, uint32_t a0, uint32_t a1, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d7, uint32_t *p_a2);
void func_04F868(uint16_t d5, uint32_t a0, uint32_t a1, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d7, uint32_t *p_a2);
void func_04F8BE(uint32_t a0);
void func_04F8C4(uint32_t a0);
void func_04F9EA(uint32_t a0, uint32_t *p_d1, uint32_t *p_count);
void func_04FA02(uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t d7, uint32_t a2, uint32_t a5);
void func_04FA18(uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t d7, uint32_t a2, uint32_t a5);
void func_04FA2E(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5);
void func_04FB00(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5);
void func_04FB26(uint32_t a0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_carry);
uint32_t func_04FB76(uint32_t a0);
uint32_t func_04FB9C(uint32_t a5);
uint32_t func_04FBBA(uint32_t a0, uint32_t a5);
uint32_t func_04FC18(uint32_t a0, uint32_t negative);
void func_04FC2A(uint32_t *p_d0, uint32_t *p_count, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5);
void func_04FC50(uint32_t a0, uint32_t *p_d0, uint32_t *p_count, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5);
uint32_t func_04FD9C(uint32_t d7, uint32_t a0);
uint32_t func_04FDC8(uint32_t d7, uint32_t a0);
void func_04FDF0(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5);
void func_04FE16(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5);
void func_04FEE0(uint32_t a0);
void func_04FF58(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_04FF90(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_04FF9A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_04FFD0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_04FFD8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_05000E(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_0500B6(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_0500C2(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_050110(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_050140(uint32_t a0, uint32_t *p_count, uint32_t *p_carry);
void func_05016C(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_0501C4(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_0501E6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a1, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_0501EC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a1, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_05022E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a1, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_05026A(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_0502C0(uint32_t a0, uint32_t *p_count, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_0503A6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_carry);
void func_0504B2(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_carry);
void func_050508(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2);
void func_050532(uint32_t a0, uint32_t *p_d0, uint32_t *p_a5);
void func_05054C(uint32_t a0, uint32_t a1, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_a2);
void func_050852(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_0508A2(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_0508EE(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_050924(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_050974(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_050986(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_0509DE(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_050AD8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
uint32_t func_050B5E(uint32_t a0);
void func_050B64(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_a6);
void func_050B68(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_a6);
void func_050B8E(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
uint32_t func_050BDC(uint32_t d0, uint32_t d1, uint32_t d2, uint32_t a0, uint32_t a1);
void func_050C6C(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_050CFE(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_050D5E(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_050D84(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_050D96(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_050DCC(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_050DF0(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_050E20(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_carry);
void func_050E2C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_count, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_carry);
void func_050EB0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d7);
void func_050ED6(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count);
void unreached_05106c(uint16_t d0, uint16_t d1);
uint32_t func_051078(uint32_t d6, uint32_t a0);
void func_0510B2(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_negative);
uint32_t func_0510CA(uint32_t d0, uint32_t d2);
uint32_t func_0510D2(uint32_t d1, uint32_t d2);

/* game_27.c: the game's functions, part 27 (in the order of their 68000 addresses) */
void func_0510DA(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_051442(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_051486(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_0514EA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_05150E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_051574(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_051594(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
uint32_t func_051624(uint32_t d0, uint16_t d5, uint32_t a0, uint32_t a5);
void func_05163C(uint32_t a0, uint32_t a5, uint32_t *p_d0, uint32_t *p_a6);
void func_051696(void);
void func_0516A0(uint32_t a0, uint32_t a5, uint32_t *p_d0, uint32_t *p_zero);
void func_0516D8(uint16_t d5, uint32_t a0, uint32_t a5);
void func_0516F8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
uint32_t func_05179A(uint32_t d0, uint16_t d5, uint32_t a0, uint32_t a5);
void func_0517CE(uint16_t d5, uint32_t a0, uint32_t a5);
void func_051804(uint16_t d5, uint32_t a0, uint32_t a5);
void func_051822(uint16_t d5, uint32_t a0, uint32_t a5);
void func_051850(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_0518A4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_05191C(uint32_t a0);
uint32_t func_0519AC(uint32_t d7, uint32_t a0);
void func_0519BA(uint32_t a0);
void func_0519C6(uint32_t a0);
void func_051A0E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_051B7E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_051BF0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_051C2A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_051E42(uint32_t a0);
void func_051E68(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_051E70(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_051F54(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_051FA0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
uint32_t func_052052(uint32_t a0);
uint32_t func_05206A(uint32_t a0);
uint32_t func_05209A(uint8_t d0, uint32_t d2, uint32_t a0);
void func_052106(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_05221A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_05233A(uint32_t a0, uint32_t *p_d0, uint32_t *p_carry);
void func_0523DA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_052400(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_05242A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_052450(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_052456(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
uint32_t func_05247A(uint32_t d0, uint32_t a0, uint32_t a1);
uint32_t func_0524E6(uint32_t a0);
void func_0524F8(uint32_t a0);
void func_05251A(uint32_t a0);
void func_052534(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_05267E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
uint32_t func_052758(uint32_t a0);
uint32_t func_052830(uint32_t a0);
void func_05283C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_052884(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
uint32_t func_052972(uint32_t a0);
void func_052996(uint32_t a0, uint32_t *p_d0, uint32_t *p_carry);
void func_05299A(uint32_t a0, uint32_t *p_d0, uint32_t *p_carry);
void func_052A82(uint8_t d0, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_052B5E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
uint32_t func_052C4E(uint32_t a0);
void func_052C72(uint32_t a0, uint32_t *p_d0, uint32_t *p_carry);
void func_052D52(uint8_t d0, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_052E2C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_052E4E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_052E82(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_052F88(uint32_t a0, uint32_t *p_d0, uint32_t *p_carry);
uint32_t func_052F98(uint32_t a0);
void func_052FC8(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3);
void func_0530D4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_0531D8(uint32_t a0, uint32_t *p_d0, uint32_t *p_carry);
uint32_t func_0531E6(uint32_t a0);
void func_053216(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3);
void func_05331E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_05342E(uint32_t a0, uint32_t *p_d0, uint32_t *p_carry);
uint32_t func_053438(uint32_t a0);
void func_053544(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3);
void func_05366C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_05377C(uint32_t a0, uint32_t *p_d0, uint32_t *p_carry);
uint32_t func_053786(uint32_t a0);
void func_05388E(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3);
void func_0539B2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_0539D0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_0539DE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_053A0A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_053A1A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_053A38(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_053A56(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_053A6C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_053A88(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_053AA6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_053ABC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_053AE8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_053B02(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_053B1C(uint32_t a0);
uint32_t func_053B3C(uint8_t d2, uint32_t d3, uint32_t a0);
void func_053B4A(uint32_t a0, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_053BF2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_053C5C(uint32_t a0, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_053C9C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_053CB2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d7, uint32_t *p_a6, uint32_t *p_carry);
void func_053CF6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d7, uint32_t *p_a6);
void func_053D2A(uint32_t a0, uint32_t *p_d0, uint32_t *p_carry);
void func_053D3E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_a2, uint32_t *p_carry);
void func_053D78(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_053DA0(uint16_t d0, uint32_t a0);
void func_053E62(uint32_t d0, uint32_t a5, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a6);
void func_053E66(uint32_t a5, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a6);
void func_053EAE(uint32_t d0, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_053F10(uint32_t d0, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_053F14(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_053F16(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_053FBA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_053FC8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void unreached_053fe8(uint32_t d0, uint32_t d1, uint32_t d4, uint32_t d7, uint32_t a0, uint32_t a5);
void func_053FF4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_054014(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_054020(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_05403E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_05408E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_05409C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_0540BE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);

/* game_28.c: the game's functions, part 28 (in the order of their 68000 addresses) */
void func_0540CA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_0540D6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_0540E2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_0540EE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_05410E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_05412C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_054176(void);
void func_054192(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_05419E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_0541AA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_0541B6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_0541C2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_0541CC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_054238(uint32_t a0);
void func_05424E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_054254(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_05428E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
uint32_t func_0542DE(uint32_t a0);
void func_054306(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_054346(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_0543C2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_0543D2(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_0543F8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_054410(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_054434(void);
void func_054436(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_054458(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_054468(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_054496(uint32_t a0, uint32_t extend, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_0544A8(uint32_t a0, uint32_t extend, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_054526(uint32_t *p_d0, uint32_t *p_d2);
void func_054568(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_0545DA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_0545EC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_054692(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_carry);
void func_054738(uint32_t a0);
void func_054746(uint32_t a0);
void func_054752(uint32_t a0);
void func_05475E(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_05478A(uint32_t a0);
void func_05479C(uint32_t a0);
void func_0547AE(void);
void func_0547B0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_054898(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_0548D2(uint8_t d0, uint32_t a0);
void func_054956(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_054992(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_0549CE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_a6);
void func_0549E8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_a6);
void func_054A28(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_054A6A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_054A86(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_a6);
void func_054AB2(uint32_t a0);
void func_054AD2(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_054B5A(uint32_t a1, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
uint32_t func_054C26(uint32_t a0);
void func_054C34(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_054C3E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
uint32_t func_054C78(uint32_t a0);
void func_054C94(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_054CA0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_054CDC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_054CFC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
uint32_t func_054D2A(uint32_t a0);
void func_054D52(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_054D80(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_054D8C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_054D9A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_054DC0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_054DC8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_054DCE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_054DDE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_054E02(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_054E36(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_054E3E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_054E44(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_054E56(uint32_t a0);
void unreached_054e80(uint32_t d4, uint32_t a0);
void func_054EBC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_a6);
void func_0550AA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_0550AE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_0550E8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_055116(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_055128(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_055154(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_05517E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_0551DE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_0551F2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a2, uint32_t *p_a6);
void func_0551FC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a2, uint32_t *p_a6);
void func_055216(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_055234(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a6);
void func_055240(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_05524C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
uint32_t func_055268(uint8_t d0, uint32_t a0);
void func_055278(uint32_t d0, uint32_t d1, uint32_t d2, uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_0552D6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d5, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_0552EA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6);
void func_0552FC(uint32_t d0, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_05530E(uint32_t a0, uint32_t a1, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_055326(uint32_t a0, uint32_t a1, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_count_2, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_05535C(uint32_t a0, uint32_t a3, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_count, uint32_t *p_a5, uint32_t *p_a6);
void func_0553B8(uint32_t count, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_0553F6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d7, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_055444(uint32_t a0);
void func_05544A(void);
void func_05544C(uint32_t a0);
void func_055452(void);
void func_05545E(void);
void func_05546A(uint32_t a0);
void func_055490(void);
void func_05549C(void);
void func_0554A8(void);
void func_0554B4(void);
void func_0554C0(void);
void func_0554CC(uint32_t a0, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_0554D4(uint32_t a0, uint32_t *p_count, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_0554D8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_0554E4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_055500(uint32_t a0, uint32_t *p_count, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_count_2, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_055518(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);

/* game_29.c: the game's functions, part 29 (in the order of their 68000 addresses) */
void func_055526(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_05552E(uint32_t a0, uint32_t *p_count, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a1, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_055532(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a1, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_05553E(uint32_t a0, uint32_t *p_count, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a1, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_05554C(uint8_t d7, uint32_t a0, uint32_t a3, uint32_t *p_count, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_count_2, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a1, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
uint32_t func_0555F0(uint8_t d7, uint32_t a0, uint32_t a1, uint32_t a5);
void func_05561E(uint32_t a0, uint32_t a5, uint32_t *p_d0, uint32_t *p_a6);
void func_05565E(uint32_t a0, uint32_t a5, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_a6);
uint32_t func_0556A2(uint32_t d1, uint32_t a0);
void func_0556F0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
uint32_t func_05573C(uint32_t d0, uint32_t a0);
void func_05578E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_0557E4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_0557EC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_05583E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a4);
void func_055862(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a4);
void func_05586C(uint16_t d4, uint16_t d5, uint32_t a0, uint32_t *p_count, uint32_t *p_d1, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a4);
void func_0558DE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_0559B6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_0559E2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_055A2E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_055B2E(void);
void func_055BAC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_055C06(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_055C20(uint32_t a0);
void func_055C34(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_a6);
void func_055C4E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_a6);
void func_055CD4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_055D10(uint32_t a0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_carry);
void func_055D36(uint32_t a0);
void func_055D46(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_055D90(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_055D9E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_055E1E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_055E9E(uint8_t d0, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_055EB6(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3);
void func_055F24(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_055F5A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_a6);
void func_055F60(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_055FAA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count, uint32_t *p_a6);
void func_055FC8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_a6);
void func_056034(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3);
void func_05608C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_056126(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
uint32_t func_056196(uint32_t d1, uint32_t a0);
uint32_t func_05619A(uint16_t d0, uint32_t d1, uint32_t a0);
void func_0561BE(uint32_t a0, uint32_t *p_d1, uint32_t *p_carry);
void func_0561D0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_a6);
void func_056202(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_056230(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_056266(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_a6);
void func_05629A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_a6);
void func_0562C4(void);
void func_0562C6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_056390(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_0563CA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_056408(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_05642E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_056442(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_a6);
void func_056456(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_056470(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_05648E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_a6);
void func_0564A2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_a6);
void func_0564AE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_a6);
void func_0564DC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_056524(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_05653E(uint32_t a0);
void func_05654A(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_0565B0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count, uint32_t *p_a6);
void func_0565D4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_0565E8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_056634(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_056654(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_count, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_056692(uint32_t a0, uint32_t *p_d0, uint32_t *p_d7, uint32_t *p_a6);
void func_056698(uint32_t a0, uint32_t *p_d0, uint32_t *p_count, uint32_t *p_a6, uint32_t *p_carry);
void func_0566E4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_056738(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_056774(uint32_t a0, uint32_t *p_count, uint32_t *p_a6);
void func_05677E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_056794(uint32_t a0);
void func_0567A6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_count, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_0567D0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d7, uint32_t *p_a6);
void func_0567DA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_0567F6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_056822(uint32_t a0);
void func_056838(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_056862(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_count, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_05688E(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_0568A0(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_0568C8(uint32_t *p_d0, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a6);
void func_05690A(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_05695A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_056968(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6);
void func_0569AA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d7, uint32_t *p_a6);
void func_0569B6(uint32_t a0, uint32_t *p_count, uint32_t *p_a6);
void func_0569DA(uint16_t d7, uint32_t a2, uint32_t a5, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6);
void func_056B72(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6);
void func_056B82(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6);
void func_056BA6(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6);
void func_056BBA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_056BDC(uint32_t a0);
void func_056C04(uint32_t a0, uint32_t *p_count, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6);
void func_056C5C(uint32_t a0, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a5);
void func_056C72(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6);
void func_056C92(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6);
void func_056D3A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6);
void func_056D48(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_056D6A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_a6);
void func_056DBC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_056DD8(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_a6);
void func_056E18(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6);
void func_056E30(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_a6);
void func_056E4C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6);
void func_056E52(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6);
void func_056E70(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6);
void func_056E9C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6);
void func_056ECA(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6);
void func_056F28(uint32_t a0);
void func_056F3C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6);
void func_056F7C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_a6);

/* game_30.c: the game's functions, part 30 (in the order of their 68000 addresses) */
uint32_t func_056FF6(uint32_t d1, uint32_t a0);
void func_057054(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_057078(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_057082(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_05719E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_0571C2(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6);
void func_05721A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_057240(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a0, uint32_t *p_a6);
void func_05728E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a6);
void func_0572E8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6);
void func_057342(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a1);
void func_057398(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a6, uint32_t *p_carry);
void func_0573C4(uint32_t a0);
void func_0573CA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6);
void func_0573E0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void unreached_057458(uint32_t d4, uint32_t a0);
void func_057460(uint32_t a0);
void func_057482(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_057490(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_a6);
void func_0574D4(void);
void unreached_0574d6(uint32_t d4, uint32_t a0);
uint32_t func_0574EC(void);
void func_057504(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6);
void func_05750C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_057518(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_057558(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6);
void func_057564(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_057574(void);
void func_057576(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_05757C(uint32_t a0, uint32_t a1, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_0575B2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_0575FE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_05762C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_a6);
void func_057654(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_a6);
void func_05768C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_a6);
void func_0576DC(uint32_t a0);
void func_0576F6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_0576FE(uint32_t a0);
void func_05770E(uint32_t a0, uint32_t *p_a1, uint32_t *p_carry);
void func_057726(uint32_t a0);
void func_057738(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6);
void func_05774C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6);
void func_057762(uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6);
void func_05777E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_05779C(uint32_t d7, uint32_t a2, uint32_t a5, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6);
void func_057880(uint32_t d7, uint32_t a2, uint32_t a5, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6);
void func_0578E0(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6);
void func_0578F4(uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6);
void func_05790C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_a6);
void func_057976(uint32_t a0, uint32_t *p_d0, uint32_t *p_d6);
void func_05799A(uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6);
void func_0579D6(uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6);
void func_0579E2(uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6);
void func_057A16(uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6);
void func_057A3A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_057A70(uint16_t d7, uint32_t a2, uint32_t a5, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6);
void func_057A92(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6);
void func_057AA8(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_057B3E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6);
void func_057BAC(uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6);
void func_057BE0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6);
void func_057C04(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_057C54(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6);
void func_057C88(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6);
void func_057CD0(uint32_t a0);
void func_057CDC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6);
void func_057D3E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_057D72(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_057DBA(uint32_t a0);
void func_057DCA(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6);
void func_057E56(uint32_t a0);
void func_057E80(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6);
void func_057E94(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6);
void func_057EB4(uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6);
void func_057F14(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6);
void func_057F3E(uint32_t a0);
void func_057F60(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6);
void func_057F86(uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6);
void func_057FA6(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6);
void func_057FC8(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3);
void func_057FD4(uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6);
void func_058018(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_058024(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_058076(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6);
void func_0580BE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6);
void func_058104(uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6);
void func_05812A(uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6);
void func_058158(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_058184(uint32_t a0);
void func_05818C(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a6);
uint32_t func_0581D2(uint16_t d3, uint32_t a0);
void func_058206(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6);
void func_05823A(uint32_t d7, uint32_t a2, uint32_t a5, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6);
void func_0582D8(uint32_t d7, uint32_t a2, uint32_t a5, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6);
void func_058380(uint16_t d7, uint32_t a2, uint32_t a5, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6);
void func_05839C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6);
void func_0583E0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6);
void func_0583EA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6);
void func_058420(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_05844A(uint16_t d7, uint32_t a2, uint32_t a5, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6);
void func_0584C6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6);
void func_05855C(uint32_t a0);
void func_058572(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6);
uint32_t func_0585C2(uint32_t a0);
void func_0585E4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6);
void func_058602(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6);
uint32_t func_058648(uint32_t d6);
void func_0586BC(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6);
void func_0586C0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5, uint32_t *p_a6);
uint32_t func_0586D2(uint32_t d0, uint32_t a0);
void func_05872A(uint32_t a0, uint32_t *p_d0, uint32_t *p_carry);
void func_05873C(uint32_t a0, uint32_t *p_d0, uint32_t *p_a6);
void func_058768(void);
uint32_t func_05876A(uint32_t a0);
void func_0587E0(uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6);
void func_0587FA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6);
void func_05882E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6);
void func_058850(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_a6);
void func_058864(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_a6);
void func_058886(uint32_t a0);

/* game_31.c: the game's functions, part 31 (in the order of their 68000 addresses) */
void func_058894(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_a6);
void func_0588D6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_a6);
uint32_t func_0588F4(uint32_t a0);
void func_05890A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6);
void func_058936(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_a6);
void func_058958(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_a6);
void func_058966(uint8_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_a6);
void func_05898C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_a6);
void func_0589B0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_a6);
void func_0589E6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_a6);
void func_058A02(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6);
void func_058A16(void);
void func_058A18(uint32_t count, uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t d7, uint32_t a2, uint32_t a5);
void func_058AE6(uint32_t a0, uint32_t *p_d0, uint32_t *p_count, uint32_t *p_a2, uint32_t *p_carry);
uint32_t func_058B1C(uint32_t a0);
void func_058B24(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4);
void func_058B2E(uint32_t a0, uint32_t a1, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4);
uint32_t func_058BA2(uint32_t a0);
void func_058BBE(uint32_t count, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a5);
void func_058BEE(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_058CE4(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a6, uint32_t *p_carry);
void func_05908A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
uint32_t func_0590EA(uint32_t a0);
void func_0590FC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_a2, uint32_t *p_carry);
void func_059108(uint32_t a0, uint32_t *p_d0, uint32_t *p_count, uint32_t *p_carry);
void func_059142(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_059204(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_05923A(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
uint32_t func_059270(uint8_t d3, uint32_t d4, uint16_t d7, uint32_t a0);
void func_059290(uint32_t a0, uint32_t a5, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a6, uint32_t *p_carry);
void func_0592E4(uint32_t a0, uint32_t a5, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a6);
void func_059348(uint32_t a0, uint32_t a1, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a6);
void func_05953E(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_05955E(uint32_t *p_count, uint32_t *p_a1, uint32_t *p_zero);
void func_059592(uint32_t a0, uint32_t *p_count, uint32_t *p_a4);
uint32_t func_0595C4(uint32_t a0);
void func_0595DC(uint32_t a0, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void unreached_05965c(uint32_t a0);
void func_059694(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_0596E0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4);
void func_059712(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_05973C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a4, uint32_t *p_carry);
void func_059764(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_carry);
void func_05978E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a4, uint32_t *p_carry);
void func_0597B4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a4, uint32_t *p_a6, uint32_t *p_carry);
void func_0597EE(uint32_t a0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a6);
void func_05982A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a4, uint32_t *p_a6, uint32_t *p_carry);
void func_059848(uint32_t a0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_a6);
void func_0598B2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a4, uint32_t *p_carry);
void func_0598EC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a4, uint32_t *p_carry);
void func_05992E(uint32_t a0);
void func_05993C(uint32_t a0);
void func_059958(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count, uint32_t *p_a6);
void func_0599C0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a6);
void func_059A26(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a6);
void func_059A8C(uint32_t a0, uint32_t a1, uint32_t a6, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4);
void func_059AD4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count, uint32_t *p_a6);
void func_059B3E(uint16_t d1, uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count, uint32_t *p_a6);
void func_059BAE(uint32_t a0, uint32_t *p_count, uint32_t *p_a6, uint32_t *p_carry);
void func_059BCC(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_a6);
void func_059C66(uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_a6, uint32_t *p_carry);
void func_059CD2(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_a6, uint32_t *p_carry);
void func_059D54(uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_a6);
void func_059DB0(uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_a6);
void func_059E0C(uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_a6);
void func_059E68(uint32_t a0);
void func_059EA2(uint32_t a0, uint32_t *p_count, uint32_t *p_carry);
void func_059EC6(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d7, uint32_t *p_a2);
void func_059ED6(uint32_t a0, uint32_t a6, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_a2);
void func_059F58(uint32_t a0, uint32_t *p_count, uint32_t *p_a6, uint32_t *p_carry);
void func_059F7C(uint32_t a1, uint32_t a2, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_a3);
void func_059FD2(uint32_t a6);
void func_05A01C(uint8_t d0, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_05A022(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_05A028(uint8_t d0, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_carry);
void func_05A02E(uint32_t d0, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_zero, uint32_t *p_negative, uint32_t *p_overflow, uint32_t *p_carry, uint32_t *p_extend);
void func_05A034(uint32_t d0, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_05A038(uint8_t d1, uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_zero, uint32_t *p_negative, uint32_t *p_overflow, uint32_t *p_carry, uint32_t *p_extend);
void func_05A04A(uint8_t d0, uint32_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_carry);
void func_05A04E(uint32_t d0, uint8_t d1, uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry);
void func_05A05A(uint8_t d1, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_zero, uint32_t *p_negative, uint32_t *p_overflow, uint32_t *p_carry, uint32_t *p_extend);
void func_05A1DC(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a5, uint32_t *p_a6);
uint32_t func_05A2E0(uint32_t d0, uint8_t d4);
void func_05A2E6(uint16_t d2, uint16_t d6, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d7);
void func_05A318(uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d7, uint32_t *p_carry);
void func_05A346(uint16_t d4, uint16_t d5, uint16_t d6, uint32_t *p_d0, uint32_t *p_d7, uint32_t *p_carry);
void func_05A3CE(uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_carry);
void func_05A432(uint16_t d7, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
uint32_t func_05A50C(uint32_t count);
void func_05A520(uint16_t d7, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_05A640(uint8_t d1, uint32_t a6, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a4, uint32_t *p_a5);
void func_05A666(uint32_t d0, uint16_t count, uint32_t a5, uint32_t a6, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_count_2, uint32_t *p_count_3, uint32_t *p_a4);
void func_05A6BE(void);
void func_05A6C0(uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_05A6DC(void);
void func_05A6F2(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_05A6FE(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_05A70A(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_05A71A(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_05A726(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_05A732(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_05A742(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_05A76C(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_05A796(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_05A7A2(void);
void func_05A806(void);
void func_05A808(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_05A88E(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_05A914(void);
void func_05ABA4(uint8_t d7, uint32_t *p_d0, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6);
void func_05ABBC(uint8_t d7, uint32_t *p_d0, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6);
void func_05ABE8(uint8_t d0, uint8_t d1, uint16_t d5, uint32_t *p_count, uint32_t *p_a6);
void func_05AC0E(uint32_t d7, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void unreached_05ac64(void);
void func_05ACA8(uint16_t d7, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a6);
void unreached_05acfa(void);
void func_05ACFC(uint16_t count, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a6);
void func_05AD4A(uint16_t d7, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a6);
void func_05ADBA(uint16_t d7);
void unreached_05adce(uint16_t d7);

/* game_32.c: the game's functions, part 32 (in the order of their 68000 addresses) */
void func_05AE0A(uint16_t d7);
void unreached_05ae1e(void);
void func_05AE3A(uint16_t d7);
uint32_t func_05AE4E(uint16_t count);
void func_05AEC2(uint32_t *p_d2, uint32_t *p_count, uint32_t *p_a6);
void func_05AF22(uint32_t *p_count, uint32_t *p_a4, uint32_t *p_a6);
void func_05AF46(uint32_t *p_d0, uint32_t *p_count, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_2, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_05AFCA(uint16_t d7, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_left_caller);
void func_05AFFE(uint8_t d7, uint32_t carry);
void func_05B024(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_left_caller);
void func_05B026(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_left_caller);
void func_05B028(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_05B05E(uint32_t *p_a1, uint32_t *p_a6);
void func_05B096(uint32_t a1);
void func_05B0AA(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_05B0D2(void);
uint32_t func_05B0DA(void);
uint32_t func_05B0F0(void);
void func_05B110(uint32_t *p_a1, uint32_t *p_zero);
uint32_t func_05B13A(uint32_t a1);
uint32_t func_05B146(void);
uint32_t func_05B15C(void);
void func_05B184(uint32_t a1);
uint32_t func_05B192(void);
uint32_t func_05B1C2(uint32_t a1);
void func_05B1D0(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_05B22A(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_05B2A2(uint32_t a1);
void func_05B2B6(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_05B30E(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void unreached_05b332(void);
void func_05B366(void);
void func_05B380(void);
void func_05B3A4(void);
uint32_t func_05B3B4(void);
uint32_t func_05B3D2(void);
void func_05B402(uint32_t a1);
uint32_t func_05B422(void);
uint32_t func_05B452(uint32_t a1);
void func_05B46C(uint8_t d5, uint32_t a1, uint32_t a2);
void func_05B656(void);
void func_05B68E(void);
void unreached_05b6a4(void);
void func_05B6DA(void);
void func_05B6F6(void);
void func_05B70E(void);
void func_05B758(void);
void unreached_05b78e(void);
void unreached_05b7a2(void);
void func_05B7B0(uint32_t a1);
void func_05B7BC(uint32_t a1, uint32_t a2);
void func_05B7D8(uint32_t a1, uint32_t a2);
void func_05B7FA(void);
void func_05B800(void);
void func_05B81E(void);
void func_05B832(void);
void func_05B868(void);
void func_05B880(void);
void func_05B8AC(void);
void func_05B8D0(void);
void func_05B8E8(void);
void func_05B90A(void);
void func_05B91A(uint32_t a1, uint32_t a2);
void func_05B922(uint32_t a1, uint32_t a2);
void func_05B934(void);
void func_05B944(void);
void func_05B962(void);
void func_05B98E(void);
void func_05B9A6(void);
void func_05BA02(void);
void func_05BA1A(uint32_t a1, uint32_t a2);
void func_05BA36(uint32_t a1, uint32_t a2);
void func_05BA5C(uint32_t a1, uint32_t a2);
void func_05BA8E(uint32_t a1, uint32_t a2);
void func_05BAC0(uint8_t d5);
void func_05BAEA(uint8_t d5);
void func_05BB14(uint8_t d5);
void func_05BB3E(uint8_t d5);
void func_05BB74(void);
void func_05BB8C(uint32_t a1, uint32_t a2);
void func_05BBB2(uint8_t d5);
void func_05BBDC(void);
void func_05BC10(void);
void func_05BCB4(void);
void func_05BD24(void);
void func_05BD42(void);
void func_05BD8A(void);
void func_05BDCC(void);
void func_05BE0E(void);
void func_05BE50(void);
void func_05BE90(void);
void func_05BEB4(void);
void func_05BED0(uint32_t *p_d7, uint32_t *p_carry);
void func_05BF00(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_05BF08(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6);
void func_05BF3C(void);
void func_05BF64(uint32_t a0);
void func_05BFB0(uint32_t a0);
void func_05BFBC(uint32_t a4, uint32_t *p_d0, uint32_t *p_d7, uint32_t *p_a6);
void func_05C02A(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_a5);
void func_05C066(uint32_t a0, uint32_t *p_d3, uint32_t *p_d4);
uint32_t func_05C078(void);
void func_05C0F4(void);
void func_05C10A(void);
void func_05C11C(uint32_t d0, uint32_t a2, uint32_t a5);
void func_05C152(uint32_t a6);
void func_05C20A(void);
uint32_t func_05C21C(void);
void func_05C236(void);
uint32_t func_05C248(void);
void func_05C262(void);
uint32_t func_05C274(uint32_t d6);
void func_05C292(uint32_t a6, uint32_t *p_d1, uint32_t *p_count, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5);
void func_05C312(uint32_t *p_a3, uint32_t *p_a5);
uint32_t func_05C340(uint32_t count);
void func_05C370(void);
void func_05C396(void);
void func_05C3B4(void);
void func_05C424(void);
void func_05C454(void);

/* game_33.c: the game's functions, part 33 (in the order of their 68000 addresses) */
void func_05C52C(void);
void func_05C55E(void);
void func_05C57E(void);
void func_05C594(void);
void func_05C5BC(void);
void func_05C5D6(void);
void func_05C5F2(void);
void func_05C616(void);
void func_05C63A(void);
void func_05C65E(void);
void func_05C674(void);
void func_05C6F2(void);
void func_05C722(void);
void func_05C750(uint32_t a6);
void func_05C76E(uint32_t a6);
void func_05C788(void);
void func_05C7AA(void);
void func_05C7CA(uint32_t a1);
void func_05C7F8(void);
void func_05C81C(void);
void func_05C84C(uint32_t a1);
void func_05C860(void);
void func_05C8CA(void);
void func_05C92E(void);
void func_05C99A(void);
void func_05CA0E(uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a1, uint32_t *p_a2);
void func_05CA2C(uint32_t a1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a2);
void func_05CA84(uint32_t a1);
void func_05CB44(void);
void func_05CB96(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_a2, uint32_t *p_a5);
void func_05CBBA(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_a2, uint32_t *p_a5);
void func_05CBDC(uint16_t d0, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_carry);
void func_05CC30(uint8_t d5, uint16_t d6, uint16_t d7, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_a2, uint32_t *p_a5);
void func_05CC7A(uint32_t *p_a3, uint32_t *p_carry);
uint32_t func_05CC98(uint32_t a3);
void func_05CCA4(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5);
void func_05CCE4(uint32_t a1, uint32_t *p_d2, uint32_t *p_carry);
void func_05CD36(uint32_t a1, uint32_t *p_d2, uint32_t *p_carry);
void func_05CD86(uint32_t a1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5);
void func_05CE66(uint32_t a1);
void unreached_05ce9e(void);
void func_05CEC0(void);
void func_05CF76(void);
void func_05CFE6(uint16_t d0, uint8_t d5, uint8_t d6, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6);
void func_05D03E(void);
uint32_t func_05D102(uint16_t d1, uint16_t d4, uint32_t a5, uint32_t a6);
void func_05D122(void);
void func_05D134(uint8_t d5, uint32_t a1, uint32_t a2);
void func_05D15A(uint8_t d5, uint32_t a1, uint32_t a2);
void func_05D224(void);
void unreached_05d22c(void);
void func_05D23C(void);
void func_05D29C(uint32_t a6);
void unreached_05d2a0(uint32_t a6);
void func_05D2A2(uint8_t d5, uint32_t a6);
uint32_t func_05D2C8(uint8_t d5, uint8_t d6, uint8_t d7, uint32_t a4);
void func_05D322(uint32_t a1, uint32_t a2);
void func_05D356(void);
void func_05D39C(void);
void func_05D3BC(void);
void func_05D3D8(void);
void func_05D3FC(uint32_t a1, uint32_t a2);
void func_05D414(uint32_t a1, uint32_t a2);
void func_05D440(void);
void func_05D450(uint32_t *p_a1, uint32_t *p_carry);
void func_05D472(uint32_t *p_a1, uint32_t *p_carry);
void func_05D4A4(uint32_t *p_a1, uint32_t *p_carry);
void func_05D4D4(uint32_t *p_a1, uint32_t *p_carry);
void func_05D4F0(void);

#endif
