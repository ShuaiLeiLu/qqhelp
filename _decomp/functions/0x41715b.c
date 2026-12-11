// rea decompile_all
// name: FUN_0041715b
// address: 0x41715b
// body: available
// range: 0x41715b-0x4171b9 inclusive
// range: 0x4171bd-0x4171e9 inclusive
// range: 0x41727c-0x4172f7 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Exceeded maximum restarts with more pending */

int FUN_0041715b(undefined4 param_1,char *param_2,int param_3)

{
  char *pcVar1;
  bool bVar2;
  ushort uVar3;
  undefined1 auVar4 [16];
  undefined1 auVar5 [16];
  undefined1 auVar6 [16];
  undefined1 auVar7 [11];
  undefined1 auVar8 [11];
  undefined1 auVar9 [12];
  undefined1 auVar10 [12];
  undefined1 auVar11 [13];
  undefined1 auVar12 [13];
  undefined1 auVar13 [14];
  undefined1 auVar14 [14];
  int iVar15;
  int iVar16;
  int iVar17;
  char cVar18;
  char cVar19;
  char cVar20;
  char cVar21;
  char cVar22;
  char cVar23;
  char cVar24;
  char cVar25;
  char cVar26;
  char cVar27;
  char cVar28;
  char cVar29;
  char cVar30;
  byte bVar31;
  char cVar32;
  char cVar34;
  char cVar35;
  char cVar36;
  undefined1 auVar33 [16];
  
  cVar18 = (char)param_1;
  iVar15 = 0;
  switch(param_3) {
  case 0:
    goto switchD_004171e3_caseD_0;
  case 1:
    goto switchD_004171e3_caseD_1;
  case 2:
    goto switchD_004171e3_caseD_2;
  case 3:
    goto switchD_004171e3_caseD_3;
  case 4:
    goto switchD_004171e3_caseD_4;
  case 5:
    goto switchD_004171e3_caseD_5;
  case 6:
    goto switchD_004171e3_caseD_6;
  case 7:
    goto switchD_004171e3_caseD_7;
  case 8:
    goto switchD_004171e3_caseD_8;
  case 9:
    goto switchD_004171e3_caseD_9;
  case 10:
    goto switchD_004171e3_caseD_a;
  case 0xb:
    goto switchD_004171e3_caseD_b;
  case 0xc:
    goto switchD_004171e3_caseD_c;
  case 0xd:
    goto switchD_004171e3_caseD_d;
  case 0xe:
    goto switchD_004171e3_caseD_e;
  case 0xf:
    break;
  default:
    auVar33 = ZEXT416(CONCAT22((short)((uint)param_1 >> 0x10),CONCAT11(cVar18,cVar18)));
    auVar33 = pshuflw(auVar33,auVar33,0);
    cVar32 = auVar33[0];
    cVar34 = auVar33[1];
    cVar35 = auVar33[2];
    cVar18 = -(param_2[2] == cVar35);
    cVar36 = auVar33[3];
    cVar19 = -(param_2[3] == cVar36);
    cVar20 = -(param_2[4] == cVar32);
    cVar21 = -(param_2[5] == cVar34);
    cVar22 = -(param_2[6] == cVar35);
    cVar23 = -(param_2[7] == cVar36);
    cVar24 = -(param_2[8] == cVar32);
    cVar25 = -(param_2[9] == cVar34);
    cVar26 = -(param_2[10] == cVar35);
    cVar27 = -(param_2[0xb] == cVar36);
    cVar28 = -(param_2[0xc] == cVar32);
    cVar29 = -(param_2[0xd] == cVar34);
    cVar30 = -(param_2[0xe] == cVar35);
    bVar31 = -(param_2[0xf] == cVar36);
    auVar33[1] = -(param_2[1] == cVar34);
    auVar33[0] = -(*param_2 == cVar32);
    auVar33[2] = cVar18;
    auVar33[3] = cVar19;
    auVar33[4] = cVar20;
    auVar33[5] = cVar21;
    auVar33[6] = cVar22;
    auVar33[7] = cVar23;
    auVar33[8] = cVar24;
    auVar33[9] = cVar25;
    auVar33[10] = cVar26;
    auVar33[0xb] = cVar27;
    auVar33[0xc] = cVar28;
    auVar33[0xd] = cVar29;
    auVar33[0xe] = cVar30;
    auVar33[0xf] = bVar31;
    auVar4[1] = -(param_2[1] == cVar34);
    auVar4[0] = -(*param_2 == cVar32);
    auVar4[2] = cVar18;
    auVar4[3] = cVar19;
    auVar4[4] = cVar20;
    auVar4[5] = cVar21;
    auVar4[6] = cVar22;
    auVar4[7] = cVar23;
    auVar4[8] = cVar24;
    auVar4[9] = cVar25;
    auVar4[10] = cVar26;
    auVar4[0xb] = cVar27;
    auVar4[0xc] = cVar28;
    auVar4[0xd] = cVar29;
    auVar4[0xe] = cVar30;
    auVar4[0xf] = bVar31;
    auVar13[1] = cVar19;
    auVar13[0] = cVar18;
    auVar13[2] = cVar20;
    auVar13[3] = cVar21;
    auVar13[4] = cVar22;
    auVar13[5] = cVar23;
    auVar13[6] = cVar24;
    auVar13[7] = cVar25;
    auVar13[8] = cVar26;
    auVar13[9] = cVar27;
    auVar13[10] = cVar28;
    auVar13[0xb] = cVar29;
    auVar13[0xc] = cVar30;
    auVar13[0xd] = bVar31;
    auVar11[1] = cVar20;
    auVar11[0] = cVar19;
    auVar11[2] = cVar21;
    auVar11[3] = cVar22;
    auVar11[4] = cVar23;
    auVar11[5] = cVar24;
    auVar11[6] = cVar25;
    auVar11[7] = cVar26;
    auVar11[8] = cVar27;
    auVar11[9] = cVar28;
    auVar11[10] = cVar29;
    auVar11[0xb] = cVar30;
    auVar11[0xc] = bVar31;
    auVar9[1] = cVar21;
    auVar9[0] = cVar20;
    auVar9[2] = cVar22;
    auVar9[3] = cVar23;
    auVar9[4] = cVar24;
    auVar9[5] = cVar25;
    auVar9[6] = cVar26;
    auVar9[7] = cVar27;
    auVar9[8] = cVar28;
    auVar9[9] = cVar29;
    auVar9[10] = cVar30;
    auVar9[0xb] = bVar31;
    auVar7[1] = cVar22;
    auVar7[0] = cVar21;
    auVar7[2] = cVar23;
    auVar7[3] = cVar24;
    auVar7[4] = cVar25;
    auVar7[5] = cVar26;
    auVar7[6] = cVar27;
    auVar7[7] = cVar28;
    auVar7[8] = cVar29;
    auVar7[9] = cVar30;
    auVar7[10] = bVar31;
    uVar3 = (ushort)(SUB161(auVar33 >> 7,0) & 1) | (ushort)(SUB161(auVar4 >> 0xf,0) & 1) << 1 |
            (ushort)(SUB141(auVar13 >> 7,0) & 1) << 2 | (ushort)(SUB131(auVar11 >> 7,0) & 1) << 3 |
            (ushort)(SUB121(auVar9 >> 7,0) & 1) << 4 | (ushort)(SUB111(auVar7 >> 7,0) & 1) << 5 |
            (ushort)((byte)(CONCAT19(bVar31,CONCAT18(cVar30,CONCAT17(cVar29,CONCAT16(cVar28,CONCAT15
                                                  (cVar27,CONCAT14(cVar26,CONCAT13(cVar25,CONCAT12(
                                                  cVar24,CONCAT11(cVar23,cVar22))))))))) >> 7) & 1)
            << 6 | (ushort)((byte)(CONCAT18(bVar31,CONCAT17(cVar30,CONCAT16(cVar29,CONCAT15(cVar28,
                                                  CONCAT14(cVar27,CONCAT13(cVar26,CONCAT12(cVar25,
                                                  CONCAT11(cVar24,cVar23)))))))) >> 7) & 1) << 7 |
            (ushort)((byte)(CONCAT17(bVar31,CONCAT16(cVar30,CONCAT15(cVar29,CONCAT14(cVar28,CONCAT13
                                                  (cVar27,CONCAT12(cVar26,CONCAT11(cVar25,cVar24))))
                                                  ))) >> 7) & 1) << 8 |
            (ushort)((byte)(CONCAT17(bVar31,CONCAT16(cVar30,CONCAT15(cVar29,CONCAT14(cVar28,CONCAT13
                                                  (cVar27,CONCAT12(cVar26,CONCAT11(cVar25,cVar24))))
                                                  ))) >> 0xf) & 1) << 9 |
            (ushort)((byte)(CONCAT15(bVar31,CONCAT14(cVar30,CONCAT13(cVar29,CONCAT12(cVar28,CONCAT11
                                                  (cVar27,cVar26))))) >> 7) & 1) << 10 |
            (ushort)((byte)(CONCAT14(bVar31,CONCAT13(cVar30,CONCAT12(cVar29,CONCAT11(cVar28,cVar27))
                                                    )) >> 7) & 1) << 0xb |
            (ushort)((byte)(CONCAT13(bVar31,CONCAT12(cVar30,CONCAT11(cVar29,cVar28))) >> 7) & 1) <<
            0xc | (ushort)((byte)(CONCAT12(bVar31,CONCAT11(cVar30,cVar29)) >> 7) & 1) << 0xd |
            (ushort)((byte)(CONCAT11(bVar31,cVar30) >> 7) & 1) << 0xe | (ushort)(bVar31 >> 7) << 0xf
    ;
    if (uVar3 != 0) {
      iVar15 = 0;
      if (uVar3 != 0) {
        for (; (uVar3 >> iVar15 & 1) == 0; iVar15 = iVar15 + 1) {
        }
      }
      return iVar15 + 1;
    }
                    /* WARNING (jumptable): Sanity check requires truncation of jumptable */
    switch(param_3) {
    case 0:
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    default:
      iVar16 = param_3 + -0x10;
      iVar15 = (-(int)param_2 & 0xfU) - iVar16;
    }
    do {
      pcVar1 = param_2 + iVar15 + iVar16;
      cVar18 = -(pcVar1[2] == cVar35);
      cVar19 = -(pcVar1[3] == cVar36);
      cVar20 = -(pcVar1[4] == cVar32);
      cVar21 = -(pcVar1[5] == cVar34);
      cVar22 = -(pcVar1[6] == cVar35);
      cVar23 = -(pcVar1[7] == cVar36);
      cVar24 = -(pcVar1[8] == cVar32);
      cVar25 = -(pcVar1[9] == cVar34);
      cVar26 = -(pcVar1[10] == cVar35);
      cVar27 = -(pcVar1[0xb] == cVar36);
      cVar28 = -(pcVar1[0xc] == cVar32);
      cVar29 = -(pcVar1[0xd] == cVar34);
      cVar30 = -(pcVar1[0xe] == cVar35);
      bVar31 = -(pcVar1[0xf] == cVar36);
      auVar5[1] = -(pcVar1[1] == cVar34);
      auVar5[0] = -(*pcVar1 == cVar32);
      auVar5[2] = cVar18;
      auVar5[3] = cVar19;
      auVar5[4] = cVar20;
      auVar5[5] = cVar21;
      auVar5[6] = cVar22;
      auVar5[7] = cVar23;
      auVar5[8] = cVar24;
      auVar5[9] = cVar25;
      auVar5[10] = cVar26;
      auVar5[0xb] = cVar27;
      auVar5[0xc] = cVar28;
      auVar5[0xd] = cVar29;
      auVar5[0xe] = cVar30;
      auVar5[0xf] = bVar31;
      auVar6[1] = -(pcVar1[1] == cVar34);
      auVar6[0] = -(*pcVar1 == cVar32);
      auVar6[2] = cVar18;
      auVar6[3] = cVar19;
      auVar6[4] = cVar20;
      auVar6[5] = cVar21;
      auVar6[6] = cVar22;
      auVar6[7] = cVar23;
      auVar6[8] = cVar24;
      auVar6[9] = cVar25;
      auVar6[10] = cVar26;
      auVar6[0xb] = cVar27;
      auVar6[0xc] = cVar28;
      auVar6[0xd] = cVar29;
      auVar6[0xe] = cVar30;
      auVar6[0xf] = bVar31;
      auVar14[1] = cVar19;
      auVar14[0] = cVar18;
      auVar14[2] = cVar20;
      auVar14[3] = cVar21;
      auVar14[4] = cVar22;
      auVar14[5] = cVar23;
      auVar14[6] = cVar24;
      auVar14[7] = cVar25;
      auVar14[8] = cVar26;
      auVar14[9] = cVar27;
      auVar14[10] = cVar28;
      auVar14[0xb] = cVar29;
      auVar14[0xc] = cVar30;
      auVar14[0xd] = bVar31;
      auVar12[1] = cVar20;
      auVar12[0] = cVar19;
      auVar12[2] = cVar21;
      auVar12[3] = cVar22;
      auVar12[4] = cVar23;
      auVar12[5] = cVar24;
      auVar12[6] = cVar25;
      auVar12[7] = cVar26;
      auVar12[8] = cVar27;
      auVar12[9] = cVar28;
      auVar12[10] = cVar29;
      auVar12[0xb] = cVar30;
      auVar12[0xc] = bVar31;
      auVar10[1] = cVar21;
      auVar10[0] = cVar20;
      auVar10[2] = cVar22;
      auVar10[3] = cVar23;
      auVar10[4] = cVar24;
      auVar10[5] = cVar25;
      auVar10[6] = cVar26;
      auVar10[7] = cVar27;
      auVar10[8] = cVar28;
      auVar10[9] = cVar29;
      auVar10[10] = cVar30;
      auVar10[0xb] = bVar31;
      auVar8[1] = cVar22;
      auVar8[0] = cVar21;
      auVar8[2] = cVar23;
      auVar8[3] = cVar24;
      auVar8[4] = cVar25;
      auVar8[5] = cVar26;
      auVar8[6] = cVar27;
      auVar8[7] = cVar28;
      auVar8[8] = cVar29;
      auVar8[9] = cVar30;
      auVar8[10] = bVar31;
      uVar3 = (ushort)(SUB161(auVar5 >> 7,0) & 1) | (ushort)(SUB161(auVar6 >> 0xf,0) & 1) << 1 |
              (ushort)(SUB141(auVar14 >> 7,0) & 1) << 2 | (ushort)(SUB131(auVar12 >> 7,0) & 1) << 3
              | (ushort)(SUB121(auVar10 >> 7,0) & 1) << 4 | (ushort)(SUB111(auVar8 >> 7,0) & 1) << 5
              | (ushort)((byte)(CONCAT19(bVar31,CONCAT18(cVar30,CONCAT17(cVar29,CONCAT16(cVar28,
                                                  CONCAT15(cVar27,CONCAT14(cVar26,CONCAT13(cVar25,
                                                  CONCAT12(cVar24,CONCAT11(cVar23,cVar22))))))))) >>
                               7) & 1) << 6 |
              (ushort)((byte)(CONCAT18(bVar31,CONCAT17(cVar30,CONCAT16(cVar29,CONCAT15(cVar28,
                                                  CONCAT14(cVar27,CONCAT13(cVar26,CONCAT12(cVar25,
                                                  CONCAT11(cVar24,cVar23)))))))) >> 7) & 1) << 7 |
              (ushort)((byte)(CONCAT17(bVar31,CONCAT16(cVar30,CONCAT15(cVar29,CONCAT14(cVar28,
                                                  CONCAT13(cVar27,CONCAT12(cVar26,CONCAT11(cVar25,
                                                  cVar24))))))) >> 7) & 1) << 8 |
              (ushort)((byte)(CONCAT17(bVar31,CONCAT16(cVar30,CONCAT15(cVar29,CONCAT14(cVar28,
                                                  CONCAT13(cVar27,CONCAT12(cVar26,CONCAT11(cVar25,
                                                  cVar24))))))) >> 0xf) & 1) << 9 |
              (ushort)((byte)(CONCAT15(bVar31,CONCAT14(cVar30,CONCAT13(cVar29,CONCAT12(cVar28,
                                                  CONCAT11(cVar27,cVar26))))) >> 7) & 1) << 10 |
              (ushort)((byte)(CONCAT14(bVar31,CONCAT13(cVar30,CONCAT12(cVar29,CONCAT11(cVar28,cVar27
                                                                                      )))) >> 7) & 1
                      ) << 0xb |
              (ushort)((byte)(CONCAT13(bVar31,CONCAT12(cVar30,CONCAT11(cVar29,cVar28))) >> 7) & 1)
              << 0xc | (ushort)((byte)(CONCAT12(bVar31,CONCAT11(cVar30,cVar29)) >> 7) & 1) << 0xd |
              (ushort)((byte)(CONCAT11(bVar31,cVar30) >> 7) & 1) << 0xe |
              (ushort)(bVar31 >> 7) << 0xf;
      if (uVar3 != 0) {
        iVar17 = 0;
        if (uVar3 != 0) {
          for (; (uVar3 >> iVar17 & 1) == 0; iVar17 = iVar17 + 1) {
          }
        }
        return iVar16 + iVar15 + 1 + iVar17;
      }
      iVar17 = iVar15 + 0x10;
      bVar2 = iVar15 < -0x10;
      iVar15 = iVar17;
    } while (iVar17 == 0 || bVar2);
                    /* WARNING: Could not recover jumptable at 0x004171b3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    iVar15 = (**(code **)(&DAT_00417230 + iVar17 * 4))(iVar16 + iVar17,param_2 + param_3);
    return iVar15;
  }
  iVar15 = 1;
  if (cVar18 == param_2[param_3 + -0xf]) {
    return 1;
  }
switchD_004171e3_caseD_e:
  iVar15 = iVar15 + 1;
  if (cVar18 != param_2[param_3 + -0xe]) {
switchD_004171e3_caseD_d:
    iVar15 = iVar15 + 1;
    if (cVar18 != param_2[param_3 + -0xd]) {
switchD_004171e3_caseD_c:
      iVar15 = iVar15 + 1;
      if (cVar18 != param_2[param_3 + -0xc]) {
switchD_004171e3_caseD_b:
        iVar15 = iVar15 + 1;
        if (cVar18 != param_2[param_3 + -0xb]) {
switchD_004171e3_caseD_a:
          iVar15 = iVar15 + 1;
          if (cVar18 != param_2[param_3 + -10]) {
switchD_004171e3_caseD_9:
            iVar15 = iVar15 + 1;
            if (cVar18 != param_2[param_3 + -9]) {
switchD_004171e3_caseD_8:
              iVar15 = iVar15 + 1;
              if (cVar18 != param_2[param_3 + -8]) {
switchD_004171e3_caseD_7:
                iVar15 = iVar15 + 1;
                if (cVar18 != param_2[param_3 + -7]) {
switchD_004171e3_caseD_6:
                  iVar15 = iVar15 + 1;
                  if (cVar18 != param_2[param_3 + -6]) {
switchD_004171e3_caseD_5:
                    iVar15 = iVar15 + 1;
                    if (cVar18 != param_2[param_3 + -5]) {
switchD_004171e3_caseD_4:
                      iVar15 = iVar15 + 1;
                      if (cVar18 != param_2[param_3 + -4]) {
switchD_004171e3_caseD_3:
                        iVar15 = iVar15 + 1;
                        if (cVar18 != param_2[param_3 + -3]) {
switchD_004171e3_caseD_2:
                          iVar15 = iVar15 + 1;
                          if (cVar18 != param_2[param_3 + -2]) {
switchD_004171e3_caseD_1:
                            iVar15 = iVar15 + 1;
                            if (cVar18 != param_2[param_3 + -1]) {
switchD_004171e3_caseD_0:
                              iVar15 = 0;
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
  return iVar15;
}

