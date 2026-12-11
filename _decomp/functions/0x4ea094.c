// rea decompile_all
// name: FUN_004ea094
// address: 0x4ea094
// body: available
// range: 0x4ea094-0x4ea942 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004ea094(int param_1)

{
  int *piVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  byte bVar8;
  int aiStackY_18a8 [1519];
  undefined4 uVar9;
  undefined1 *puVar10;
  undefined4 uVar11;
  int iStack_d0;
  int aiStack_cc [4];
  int iStack_bc;
  int aiStack_b8 [4];
  int aiStack_a8 [4];
  undefined1 local_98 [8];
  undefined4 local_90;
  undefined4 local_8c;
  undefined1 local_67;
  undefined1 local_60 [36];
  undefined4 local_3c;
  undefined4 local_38;
  undefined1 auStack_34 [36];
  
  bVar8 = 0;
  uVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
  iVar4 = FUN_00566eac(uVar3,*(undefined4 *)(*(int *)(param_1 + 0x6c) + 8));
  if (iVar4 < 0) {
    FUN_0056e244(*(undefined4 *)(param_1 + 0x6c),s_BUTTON_004ea94c);
  }
  FUN_00407b80(0,0,&local_3c);
  local_90 = local_3c;
  local_8c = local_38;
  local_67 = 0;
  FUN_0050c810(local_98,*(undefined4 *)(param_1 + 0x3c),0);
  FUN_0050c930(local_98,local_60);
  FUN_0056cbe8(*(undefined4 *)(param_1 + 0x6c));
  piVar1 = *(int **)(*(int *)(param_1 + 0x6c) + 0x4c);
  (**(code **)(*piVar1 + 0x40))(piVar1,*(undefined4 *)(param_1 + 0x1c));
  piVar1 = *(int **)(*(int *)(param_1 + 0x6c) + 0x4c);
  (**(code **)(*piVar1 + 0x34))(piVar1,*(undefined4 *)(param_1 + 0x20));
  cVar2 = FUN_004ea954(param_1);
  if (cVar2 == '\0') {
    uVar7 = *(uint *)(param_1 + 0x1c);
    iVar4 = (int)uVar7 >> 1;
    if (iVar4 < 0) {
      iVar4 = iVar4 + (uint)((uVar7 & 1) != 0);
    }
    uVar7 = uVar7 & 0x80000001;
    if ((int)uVar7 < 0) {
      uVar7 = (uVar7 - 1 | 0xfffffffe) + 1;
    }
    FUN_00407b64(0,0,iVar4 + uVar7,aiStack_b8,*(undefined4 *)(param_1 + 0x20));
    uVar7 = *(uint *)(param_1 + 0x1c);
    iVar4 = (int)uVar7 >> 1;
    if (iVar4 < 0) {
      iVar4 = iVar4 + (uint)((uVar7 & 1) != 0);
    }
    FUN_00407b64(iVar4,0,uVar7,aiStack_a8,*(undefined4 *)(param_1 + 0x20));
    iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
    uVar3 = *(undefined4 *)(param_1 + 0x80);
    puVar10 = (undefined1 *)aiStack_b8;
    FUN_00407b80(*(undefined4 *)(param_1 + 0x24),*(undefined4 *)(param_1 + 0x28),&local_3c,puVar10,
                 uVar3);
    FUN_0050ef70(*(undefined4 *)(param_1 + 0x6c),local_60,1,0,0,1,
                 *(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c),&local_3c,puVar10,uVar3);
    if (*(int *)(iVar4 + 0x790c) < 0) {
      uVar3 = *(undefined4 *)(param_1 + 0x80);
      iVar5 = *(int *)(param_1 + 0x6c);
      uVar11 = FUN_0056d940(iVar5);
      iVar5 = FUN_0056c598(*(undefined4 *)(iVar5 + 0x44),*(undefined4 *)(iVar5 + 0x34),uVar11,uVar3)
      ;
      aiStack_cc[0] = iStack_bc;
      aiStackY_18a8[(uint)bVar8 * -2 + 0x5f8] = *(int *)(local_98 + (uint)bVar8 * -8 + -0x20);
      aiStackY_18a8[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 0x5f9] =
           *(int *)(local_98 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + -0x1c);
      (aiStackY_18a8 + (uint)bVar8 * -2 + (uint)bVar8 * -2 + 0x5f9)[(uint)bVar8 * -2 + 1] =
           *(int *)((int)(local_98 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + -0x1c) +
                   ((uint)bVar8 * -2 + 1) * 4);
      if ((*(int *)(param_1 + 0x80) == 2) && (*(char *)(*(int *)(iVar4 + 0xbc) + 5) != '\0')) {
        FUN_00407c24(aiStack_cc,1,1);
      }
      if (iVar5 < 0) {
        uVar11 = 0;
        uVar3 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
        FUN_0050b554(uVar3,0,aiStack_cc,uVar11);
      }
      else {
        uVar9 = 0;
        iVar6 = FUN_0043da8c(0 < *(int *)(param_1 + 0x80),
                             *(int *)(*(int *)(iVar4 + 0x7894) + 8 + iVar5 * 300) + -1);
        uVar3 = *(undefined4 *)(*(int *)(iVar4 + 0x7894) + iVar5 * 300 + 0x10 + iVar6 * 0x38);
        uVar11 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
        FUN_0050b554(uVar11,uVar3,aiStack_cc,uVar9);
      }
    }
    else {
      iVar5 = FUN_0055aa54(aiStack_b8,0);
      iVar6 = FUN_004b5f40(*(int *)(iVar4 + 0x788c) + *(int *)(iVar4 + 0x790c) * 0x38);
      iStack_d0 = iVar5 - iVar6 >> 1;
      if (iStack_d0 < 0) {
        iStack_d0 = iStack_d0 + (uint)((iVar5 - iVar6 & 1U) != 0);
      }
      iStack_d0 = iStack_d0 + aiStack_b8[0];
      iVar5 = FUN_0055aa68(aiStack_b8,0);
      iVar6 = FUN_004b5f78(*(int *)(iVar4 + 0x788c) + *(int *)(iVar4 + 0x790c) * 0x38);
      aiStack_cc[0] = iVar5 - iVar6 >> 1;
      if (aiStack_cc[0] < 0) {
        aiStack_cc[0] = aiStack_cc[0] + (uint)((iVar5 - iVar6 & 1U) != 0);
      }
      aiStack_cc[0] = aiStack_cc[0] + aiStack_b8[1];
      uVar11 = 1;
      iVar5 = *(int *)(iVar4 + 0x788c) + *(int *)(iVar4 + 0x790c) * 0x38;
      uVar3 = *(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c);
      FUN_0055af0c(uVar3,0,0,auStack_34);
      FUN_00525ecc(uVar3,&iStack_d0,*(undefined4 *)(param_1 + 0x80),auStack_34,iVar5,uVar11);
    }
    uVar3 = *(undefined4 *)(param_1 + 0x84);
    puVar10 = (undefined1 *)aiStack_a8;
    FUN_00407b80(*(undefined4 *)(param_1 + 0x24),*(undefined4 *)(param_1 + 0x28),&local_3c,puVar10,
                 uVar3);
    FUN_0050ef70(*(undefined4 *)(param_1 + 0x6c),local_60,1,0,0,1,
                 *(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c),&local_3c,puVar10,uVar3);
    if (*(int *)(iVar4 + 0x793c) < 0) {
      uVar3 = *(undefined4 *)(param_1 + 0x80);
      iVar5 = *(int *)(param_1 + 0x6c);
      uVar11 = FUN_0056d940(iVar5);
      iVar5 = FUN_0056c598(*(undefined4 *)(iVar5 + 0x44),*(undefined4 *)(iVar5 + 0x34),uVar11,uVar3)
      ;
      aiStack_cc[0] = aiStack_b8[3];
      aiStackY_18a8[(uint)bVar8 * -2 + 0x5f8] = *(int *)(local_98 + (uint)bVar8 * -8 + -0x10);
      aiStackY_18a8[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 0x5f9] =
           *(int *)(local_98 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + -0xc);
      (aiStackY_18a8 + (uint)bVar8 * -2 + (uint)bVar8 * -2 + 0x5f9)[(uint)bVar8 * -2 + 1] =
           *(int *)((int)(local_98 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + -0xc) +
                   ((uint)bVar8 * -2 + 1) * 4);
      if ((*(int *)(param_1 + 0x84) == 2) && (*(char *)(*(int *)(iVar4 + 0xbc) + 5) != '\0')) {
        FUN_00407c24(aiStack_cc,1,1);
      }
      if (iVar5 < 0) {
        uVar11 = 2;
        uVar3 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
        FUN_0050b554(uVar3,0,aiStack_cc,uVar11);
      }
      else {
        uVar9 = 2;
        iVar6 = FUN_0043da8c(0 < *(int *)(param_1 + 0x84),
                             *(int *)(*(int *)(iVar4 + 0x7894) + 8 + iVar5 * 300) + -1);
        uVar3 = *(undefined4 *)(*(int *)(iVar4 + 0x7894) + iVar5 * 300 + 0x10 + iVar6 * 0x38);
        uVar11 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
        FUN_0050b554(uVar11,uVar3,aiStack_cc,uVar9);
      }
    }
    else {
      iVar5 = FUN_0055aa54(aiStack_a8,0);
      iVar6 = FUN_004b5f40(*(int *)(iVar4 + 0x788c) + *(int *)(iVar4 + 0x793c) * 0x38);
      iStack_d0 = iVar5 - iVar6 >> 1;
      if (iStack_d0 < 0) {
        iStack_d0 = iStack_d0 + (uint)((iVar5 - iVar6 & 1U) != 0);
      }
      iStack_d0 = iStack_d0 + aiStack_a8[0];
      iVar5 = FUN_0055aa68(aiStack_a8,0);
      iVar6 = FUN_004b5f78(*(int *)(iVar4 + 0x788c) + *(int *)(iVar4 + 0x793c) * 0x38);
      aiStack_cc[0] = iVar5 - iVar6 >> 1;
      if (aiStack_cc[0] < 0) {
        aiStack_cc[0] = aiStack_cc[0] + (uint)((iVar5 - iVar6 & 1U) != 0);
      }
      aiStack_cc[0] = aiStack_cc[0] + aiStack_a8[1];
      uVar11 = 1;
      iVar4 = *(int *)(iVar4 + 0x788c) + *(int *)(iVar4 + 0x793c) * 0x38;
      uVar3 = *(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c);
      FUN_0055af0c(uVar3,0,0,auStack_34);
      FUN_00525ecc(uVar3,&iStack_d0,*(undefined4 *)(param_1 + 0x84),auStack_34,iVar4,uVar11);
    }
  }
  else {
    uVar7 = *(uint *)(param_1 + 0x20);
    iVar4 = (int)uVar7 >> 1;
    if (iVar4 < 0) {
      iVar4 = iVar4 + (uint)((uVar7 & 1) != 0);
    }
    uVar7 = uVar7 & 0x80000001;
    if ((int)uVar7 < 0) {
      uVar7 = (uVar7 - 1 | 0xfffffffe) + 1;
    }
    FUN_00407b64(*(undefined4 *)(param_1 + 0x78),0,*(undefined4 *)(param_1 + 0x1c),aiStack_b8,
                 iVar4 + uVar7);
    uVar7 = *(uint *)(param_1 + 0x20);
    iVar4 = (int)uVar7 >> 1;
    if (iVar4 < 0) {
      iVar4 = iVar4 + (uint)((uVar7 & 1) != 0);
    }
    FUN_00407b64(*(undefined4 *)(param_1 + 0x78),iVar4,*(undefined4 *)(param_1 + 0x1c),aiStack_a8,
                 uVar7);
    iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
    uVar3 = *(undefined4 *)(param_1 + 0x80);
    puVar10 = (undefined1 *)aiStack_b8;
    FUN_00407b80(*(int *)(param_1 + 0x24) + aiStack_b8[0],*(int *)(param_1 + 0x28) + aiStack_b8[1],
                 &local_3c,puVar10,uVar3);
    FUN_0050ef70(*(undefined4 *)(param_1 + 0x6c),local_60,1,0,0,0,
                 *(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c),&local_3c,puVar10,uVar3);
    if (*(int *)(iVar4 + 0x7924) < 0) {
      uVar3 = *(undefined4 *)(param_1 + 0x80);
      iVar5 = *(int *)(param_1 + 0x6c);
      uVar11 = FUN_0056d940(iVar5);
      iVar5 = FUN_0056c598(*(undefined4 *)(iVar5 + 0x44),*(undefined4 *)(iVar5 + 0x34),uVar11,uVar3)
      ;
      aiStack_cc[0] = iStack_bc;
      aiStackY_18a8[(uint)bVar8 * -2 + 0x5f8] = *(int *)(local_98 + (uint)bVar8 * -8 + -0x20);
      aiStackY_18a8[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 0x5f9] =
           *(int *)(local_98 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + -0x1c);
      (aiStackY_18a8 + (uint)bVar8 * -2 + (uint)bVar8 * -2 + 0x5f9)[(uint)bVar8 * -2 + 1] =
           *(int *)((int)(local_98 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + -0x1c) +
                   ((uint)bVar8 * -2 + 1) * 4);
      if ((*(int *)(param_1 + 0x80) == 2) && (*(char *)(*(int *)(iVar4 + 0xbc) + 5) != '\0')) {
        FUN_00407c24(aiStack_cc,1,1);
      }
      if (iVar5 < 0) {
        uVar11 = 1;
        uVar3 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
        FUN_0050b554(uVar3,0,aiStack_cc,uVar11);
      }
      else {
        uVar9 = 1;
        iVar6 = FUN_0043da8c(0 < *(int *)(param_1 + 0x80),
                             *(int *)(*(int *)(iVar4 + 0x7894) + 8 + iVar5 * 300) + -1);
        uVar3 = *(undefined4 *)(*(int *)(iVar4 + 0x7894) + iVar5 * 300 + 0x10 + iVar6 * 0x38);
        uVar11 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
        FUN_0050b554(uVar11,uVar3,aiStack_cc,uVar9);
      }
    }
    else {
      iVar5 = FUN_0055aa54(aiStack_b8,0);
      iVar6 = FUN_004b5f40(*(int *)(iVar4 + 0x788c) + *(int *)(iVar4 + 0x7924) * 0x38);
      iStack_d0 = iVar5 - iVar6 >> 1;
      if (iStack_d0 < 0) {
        iStack_d0 = iStack_d0 + (uint)((iVar5 - iVar6 & 1U) != 0);
      }
      iStack_d0 = iStack_d0 + aiStack_b8[0];
      iVar5 = FUN_0055aa68(aiStack_b8,0);
      iVar6 = FUN_004b5f78(*(int *)(iVar4 + 0x788c) + *(int *)(iVar4 + 0x7924) * 0x38);
      aiStack_cc[0] = iVar5 - iVar6 >> 1;
      if (aiStack_cc[0] < 0) {
        aiStack_cc[0] = aiStack_cc[0] + (uint)((iVar5 - iVar6 & 1U) != 0);
      }
      aiStack_cc[0] = aiStack_cc[0] + aiStack_b8[1];
      uVar11 = 1;
      iVar5 = *(int *)(iVar4 + 0x788c) + *(int *)(iVar4 + 0x7924) * 0x38;
      uVar3 = *(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c);
      FUN_0055af0c(uVar3,0,0,auStack_34);
      FUN_00525ecc(uVar3,&iStack_d0,*(undefined4 *)(param_1 + 0x80),auStack_34,iVar5,uVar11);
    }
    uVar3 = *(undefined4 *)(param_1 + 0x84);
    puVar10 = (undefined1 *)aiStack_a8;
    FUN_00407b80(*(int *)(param_1 + 0x28) + aiStack_a8[0],*(int *)(param_1 + 0x28) + aiStack_a8[1],
                 &local_3c,puVar10,uVar3);
    FUN_0050ef70(*(undefined4 *)(param_1 + 0x6c),local_60,1,0,0,0,
                 *(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c),&local_3c,puVar10,uVar3);
    if (*(int *)(iVar4 + 0x7954) < 0) {
      uVar3 = *(undefined4 *)(param_1 + 0x84);
      iVar5 = *(int *)(param_1 + 0x6c);
      uVar11 = FUN_0056d940(iVar5);
      iVar5 = FUN_0056c598(*(undefined4 *)(iVar5 + 0x44),*(undefined4 *)(iVar5 + 0x34),uVar11,uVar3)
      ;
      aiStack_cc[0] = aiStack_b8[3];
      aiStackY_18a8[(uint)bVar8 * -2 + 0x5f8] = *(int *)(local_98 + (uint)bVar8 * -8 + -0x10);
      aiStackY_18a8[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 0x5f9] =
           *(int *)(local_98 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + -0xc);
      (aiStackY_18a8 + (uint)bVar8 * -2 + (uint)bVar8 * -2 + 0x5f9)[(uint)bVar8 * -2 + 1] =
           *(int *)((int)(local_98 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + -0xc) +
                   ((uint)bVar8 * -2 + 1) * 4);
      if ((*(int *)(param_1 + 0x84) == 2) && (*(char *)(*(int *)(iVar4 + 0xbc) + 5) != '\0')) {
        FUN_00407c24(aiStack_cc,1,1);
      }
      if (iVar5 < 0) {
        uVar11 = 3;
        uVar3 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
        FUN_0050b554(uVar3,0,aiStack_cc,uVar11);
      }
      else {
        uVar9 = 3;
        iVar6 = FUN_0043da8c(0 < *(int *)(param_1 + 0x84),
                             *(int *)(*(int *)(iVar4 + 0x7894) + 8 + iVar5 * 300) + -1);
        uVar3 = *(undefined4 *)(*(int *)(iVar4 + 0x7894) + iVar5 * 300 + 0x10 + iVar6 * 0x38);
        uVar11 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
        FUN_0050b554(uVar11,uVar3,aiStack_cc,uVar9);
      }
    }
    else {
      iVar5 = FUN_0055aa54(aiStack_a8,0);
      iVar6 = FUN_004b5f40(*(int *)(iVar4 + 0x788c) + *(int *)(iVar4 + 0x7954) * 0x38);
      iStack_d0 = iVar5 - iVar6 >> 1;
      if (iStack_d0 < 0) {
        iStack_d0 = iStack_d0 + (uint)((iVar5 - iVar6 & 1U) != 0);
      }
      iStack_d0 = iStack_d0 + aiStack_a8[0];
      iVar5 = FUN_0055aa68(aiStack_a8,0);
      iVar6 = FUN_004b5f78(*(int *)(iVar4 + 0x788c) + *(int *)(iVar4 + 0x7954) * 0x38);
      aiStack_cc[0] = iVar5 - iVar6 >> 1;
      if (aiStack_cc[0] < 0) {
        aiStack_cc[0] = aiStack_cc[0] + (uint)((iVar5 - iVar6 & 1U) != 0);
      }
      aiStack_cc[0] = aiStack_cc[0] + aiStack_a8[1];
      uVar11 = 1;
      iVar4 = *(int *)(iVar4 + 0x788c) + *(int *)(iVar4 + 0x7954) * 0x38;
      uVar3 = *(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c);
      FUN_0055af0c(uVar3,0,0,auStack_34);
      FUN_00525ecc(uVar3,&iStack_d0,*(undefined4 *)(param_1 + 0x84),auStack_34,iVar4,uVar11);
    }
  }
  return;
}

