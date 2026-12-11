// rea decompile_all
// name: FUN_00530bb0
// address: 0x530bb0
// body: available
// range: 0x530bb0-0x530f7a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00530bb0(HDC param_1,int param_2)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  HDC pHVar11;
  int cy;
  int iVar12;
  HDC pHVar13;
  int iVar14;
  byte bVar15;
  int aiStackY_1860 [1506];
  int y;
  undefined1 *puVar16;
  undefined4 *puVar17;
  DWORD DVar18;
  int *local_a0;
  int local_9c;
  int iStack_98;
  undefined1 auStack_94 [4];
  undefined4 uStack_90;
  undefined4 uStack_84;
  int aiStack_80 [7];
  char cStack_64;
  undefined1 uStack_63;
  undefined4 uStack_5c;
  int aiStack_58 [3];
  undefined1 auStack_4c [8];
  int iStack_44;
  undefined1 auStack_3c [36];
  undefined1 auStack_18 [8];
  
  bVar15 = 0;
  iVar2 = FUN_0056d940(*(undefined4 *)(param_2 + 0xc0));
  iVar2 = *(int *)(iVar2 + 0x7a5c);
  uVar3 = FUN_0056d940(*(undefined4 *)(param_2 + 0xc0));
  cVar1 = FUN_005606c0(uVar3,iVar2);
  if (cVar1 != '\0') {
    iVar4 = FUN_0056d940(*(undefined4 *)(param_2 + 0xc0));
    uVar3 = FUN_004b5f78(*(int *)(iVar4 + 0x788c) + iVar2 * 0x38);
    iVar4 = FUN_0056d940(*(undefined4 *)(param_2 + 0xc0));
    uVar5 = FUN_004b5f40(*(int *)(iVar4 + 0x788c) + iVar2 * 0x38);
    local_a0 = (int *)FUN_00515d88(uVar5,uVar3);
    FUN_0053a7b4(param_2,iVar2,&local_9c);
    uVar3 = (**(code **)(*local_a0 + 0x20))();
    puVar17 = &uStack_5c;
    uVar5 = (**(code **)(*local_a0 + 0x2c))();
    FUN_00407b64(0,0,uVar5,puVar17,uVar3);
    uStack_84 = uStack_5c;
    aiStack_80[(uint)bVar15 * -2] = aiStack_58[(uint)bVar15 * -2];
    aiStack_80[(uint)bVar15 * -2 + (uint)bVar15 * -2 + 1] =
         aiStack_58[(uint)bVar15 * -2 + (uint)bVar15 * -2 + 1];
    (aiStack_80 + (uint)bVar15 * -2 + (uint)bVar15 * -2 + 1)[(uint)bVar15 * -2 + 1] =
         (aiStack_58 + (uint)bVar15 * -2 + (uint)bVar15 * -2 + 1)[(uint)bVar15 * -2 + 1];
    uStack_63 = 0;
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_2 + 0xc0) + 0x4c));
    FUN_004369bc();
    FUN_0050c97c(auStack_94,*(undefined4 *)(param_2 + 0x264),0);
    if (cStack_64 == '\x02') {
      DVar18 = 0xcc0020;
      iVar4 = local_9c;
      iVar6 = iStack_98;
      FUN_0043b8dc(*(undefined4 *)(*(int *)(param_2 + 0xc0) + 0x4c));
      pHVar11 = (HDC)FUN_00436ed0();
      iVar8 = 0;
      iVar7 = 0;
      FUN_0043b8dc(local_a0);
      pHVar13 = (HDC)FUN_00436ed0();
      BitBlt(pHVar13,iVar7,iVar8,aiStack_80[1],aiStack_80[2],pHVar11,iVar4,iVar6,DVar18);
    }
    else {
      FUN_0043b8dc(local_a0);
      uVar3 = FUN_00436ed0();
      FUN_00510860(uVar3,&uStack_84,uStack_90);
      uVar3 = FUN_0056d940(*(undefined4 *)(param_2 + 0xc0));
      iVar4 = FUN_00568140(uVar3,*(undefined4 *)(*(int *)(param_2 + 0xc0) + 0x30));
      uVar3 = FUN_0056d940(*(undefined4 *)(param_2 + 0xc0));
      iVar6 = FUN_00568084(uVar3,*(undefined4 *)(*(int *)(param_2 + 0xc0) + 0x30));
      uVar3 = FUN_00460b1c(*(undefined4 *)(param_2 + 0x264));
      iVar7 = FUN_00530800(uVar3,*(undefined4 *)(param_2 + 0x280),1);
      iVar14 = iVar4 - iVar7;
      iVar8 = iVar6 - iVar7;
      if ((0 < iVar14) && (0 < iVar8)) {
        DVar18 = 0xcc0020;
        iVar9 = (**(code **)(**(int **)(*(int *)(param_2 + 0xc0) + 0x4c) + 0x20))();
        iVar9 = iVar9 - iVar7;
        iVar10 = (**(code **)(*local_a0 + 0x20))();
        iVar9 = iVar9 - iVar10;
        FUN_0053d1fc(param_2,&uStack_5c);
        iVar9 = iVar9 - aiStack_58[2];
        iVar10 = (**(code **)(**(int **)(*(int *)(param_2 + 0xc0) + 0x4c) + 0x2c))();
        iVar10 = iVar10 - iVar4;
        FUN_0053d1fc(param_2,auStack_4c);
        iVar10 = iVar10 - iStack_44;
        FUN_0043b8dc(*(undefined4 *)(*(int *)(param_2 + 0xc0) + 0x4c));
        pHVar11 = (HDC)FUN_00436ed0();
        cy = (**(code **)(*local_a0 + 0x20))();
        y = 0;
        iVar4 = iVar14;
        iVar12 = (**(code **)(*local_a0 + 0x2c))();
        iVar12 = iVar12 - iVar14;
        FUN_0043b8dc(local_a0);
        pHVar13 = (HDC)FUN_00436ed0();
        BitBlt(pHVar13,iVar12,y,iVar4,cy,pHVar11,iVar10,iVar9,DVar18);
        DVar18 = 0xcc0020;
        iVar4 = (**(code **)(**(int **)(*(int *)(param_2 + 0xc0) + 0x4c) + 0x20))();
        FUN_0053d1fc(param_2,&uStack_5c);
        iVar14 = (iVar4 - iVar6) - aiStack_58[2];
        iVar4 = (**(code **)(**(int **)(*(int *)(param_2 + 0xc0) + 0x4c) + 0x2c))();
        iVar6 = (**(code **)(*local_a0 + 0x2c))();
        FUN_0053d1fc(param_2,auStack_4c);
        iVar10 = ((iVar4 - iVar7) - iVar6) - iStack_44;
        FUN_0043b8dc(*(undefined4 *)(*(int *)(param_2 + 0xc0) + 0x4c));
        pHVar11 = (HDC)FUN_00436ed0();
        iVar4 = iVar8;
        iVar6 = (**(code **)(*local_a0 + 0x2c))();
        iVar7 = (**(code **)(*local_a0 + 0x20))();
        iVar7 = iVar7 - iVar8;
        iVar8 = 0;
        FUN_0043b8dc(local_a0);
        pHVar13 = (HDC)FUN_00436ed0();
        BitBlt(pHVar13,iVar8,iVar7,iVar6,iVar4,pHVar11,iVar10,iVar14,DVar18);
      }
    }
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_2 + 0xc0) + 0x4c));
    FUN_00436da4();
    uVar3 = 1;
    iVar4 = FUN_0056d940(*(undefined4 *)(param_2 + 0xc0));
    iVar2 = *(int *)(iVar4 + 0x788c) + iVar2 * 0x38;
    FUN_0055af0c(local_a0,0,0,auStack_3c);
    puVar16 = auStack_3c;
    FUN_00407b80(0,0,auStack_18,puVar16,iVar2,uVar3);
    FUN_00525ecc(local_a0,auStack_18,0,puVar16,iVar2,uVar3);
    DVar18 = 0xcc0020;
    iVar7 = 0;
    iVar6 = 0;
    FUN_0043b8dc(local_a0);
    pHVar11 = (HDC)FUN_00436ed0();
    iVar2 = (**(code **)(*local_a0 + 0x20))();
    iVar4 = (**(code **)(*local_a0 + 0x2c))();
    BitBlt(param_1,local_9c,iStack_98,iVar4,iVar2,pHVar11,iVar6,iVar7,DVar18);
    FUN_00414340(&local_a0);
  }
  return;
}

