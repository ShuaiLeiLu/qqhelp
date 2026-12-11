// rea decompile_all
// name: FUN_00419628
// address: 0x419628
// body: available
// range: 0x419628-0x419671 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00419628(longlong *param_1,longlong *param_2,int param_3)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  longlong lVar3;
  longlong lVar4;
  bool bVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  undefined4 uVar14;
  undefined4 uVar15;
  undefined4 uVar16;
  longlong *plVar17;
  int iVar18;
  int iVar19;
  uint uVar20;
  
  if (param_3 < 0x41) {
    lVar3 = *(longlong *)(param_3 + -8 + (int)param_1);
    lVar4 = *param_1;
    plVar17 = (longlong *)(param_3 + -8 + (int)param_2);
    iVar18 = ((uint)plVar17 & 0xfffffff8) - (int)param_2;
    do {
      *(longlong *)(iVar18 + (int)param_2) =
           (longlong)ROUND((float10)*(longlong *)(iVar18 + (int)param_1));
      iVar19 = iVar18 + -8;
      bVar5 = 7 < iVar18;
      iVar18 = iVar19;
    } while (iVar19 != 0 && bVar5);
    *param_2 = (longlong)ROUND((float10)lVar4);
    *plVar17 = (longlong)ROUND((float10)lVar3);
    return;
  }
  puVar1 = (undefined4 *)(param_3 + -0x10 + (int)param_1);
  uVar6 = *puVar1;
  uVar7 = puVar1[1];
  uVar8 = puVar1[2];
  uVar9 = puVar1[3];
  uVar20 = param_3 + (int)param_2 & 0xf;
  param_3 = param_3 - uVar20;
  iVar18 = param_3;
  do {
    iVar19 = iVar18 + -0x20;
    puVar1 = (undefined4 *)(iVar19 + (int)param_1);
    uVar10 = puVar1[1];
    uVar11 = puVar1[2];
    uVar12 = puVar1[3];
    puVar2 = (undefined4 *)(iVar18 + -0x10 + (int)param_1);
    uVar13 = *puVar2;
    uVar14 = puVar2[1];
    uVar15 = puVar2[2];
    uVar16 = puVar2[3];
    puVar2 = (undefined4 *)(iVar19 + (int)param_2);
    *puVar2 = *puVar1;
    puVar2[1] = uVar10;
    puVar2[2] = uVar11;
    puVar2[3] = uVar12;
    puVar1 = (undefined4 *)(iVar18 + -0x10 + (int)param_2);
    *puVar1 = uVar13;
    puVar1[1] = uVar14;
    puVar1[2] = uVar15;
    puVar1[3] = uVar16;
    iVar18 = iVar19;
  } while (0x1f < iVar19);
  puVar1 = (undefined4 *)(uVar20 + param_3 + -0x10 + (int)param_2);
  *puVar1 = uVar6;
  puVar1[1] = uVar7;
  puVar1[2] = uVar8;
  puVar1[3] = uVar9;
  switch(iVar19) {
  case 0:
    return;
  case 3:
    *(undefined2 *)((int)param_2 + 1) = *(undefined2 *)((int)param_1 + 1);
    *(char *)param_2 = (char)*param_1;
    return;
  case 0x1c:
    *(int *)(param_2 + 3) = (int)param_1[3];
  case 0x18:
    *(undefined4 *)((int)param_2 + 0x14) = *(undefined4 *)((int)param_1 + 0x14);
  case 0x14:
    *(int *)(param_2 + 2) = (int)param_1[2];
  case 0x10:
    *(undefined4 *)((int)param_2 + 0xc) = *(undefined4 *)((int)param_1 + 0xc);
  case 0xc:
    *(int *)(param_2 + 1) = (int)param_1[1];
  case 8:
    *(undefined4 *)((int)param_2 + 4) = *(undefined4 *)((int)param_1 + 4);
  case 4:
    *(int *)param_2 = (int)*param_1;
    return;
  case 0x1d:
    *(undefined4 *)((int)param_2 + 0x19) = *(undefined4 *)((int)param_1 + 0x19);
  case 0x19:
    *(undefined4 *)((int)param_2 + 0x15) = *(undefined4 *)((int)param_1 + 0x15);
  case 0x15:
    *(undefined4 *)((int)param_2 + 0x11) = *(undefined4 *)((int)param_1 + 0x11);
  case 0x11:
    *(undefined4 *)((int)param_2 + 0xd) = *(undefined4 *)((int)param_1 + 0xd);
  case 0xd:
    *(undefined4 *)((int)param_2 + 9) = *(undefined4 *)((int)param_1 + 9);
  case 9:
    *(undefined4 *)((int)param_2 + 5) = *(undefined4 *)((int)param_1 + 5);
  case 5:
    *(undefined4 *)((int)param_2 + 1) = *(undefined4 *)((int)param_1 + 1);
  case 1:
    *(char *)param_2 = (char)*param_1;
    return;
  case 0x1e:
    *(undefined4 *)((int)param_2 + 0x1a) = *(undefined4 *)((int)param_1 + 0x1a);
  case 0x1a:
    *(undefined4 *)((int)param_2 + 0x16) = *(undefined4 *)((int)param_1 + 0x16);
  case 0x16:
    *(undefined4 *)((int)param_2 + 0x12) = *(undefined4 *)((int)param_1 + 0x12);
  case 0x12:
    *(undefined4 *)((int)param_2 + 0xe) = *(undefined4 *)((int)param_1 + 0xe);
  case 0xe:
    *(undefined4 *)((int)param_2 + 10) = *(undefined4 *)((int)param_1 + 10);
  case 10:
    *(undefined4 *)((int)param_2 + 6) = *(undefined4 *)((int)param_1 + 6);
  case 6:
    *(undefined4 *)((int)param_2 + 2) = *(undefined4 *)((int)param_1 + 2);
  case 2:
    *(short *)param_2 = (short)*param_1;
    return;
  case 0x1f:
    *(undefined4 *)((int)param_2 + 0x1b) = *(undefined4 *)((int)param_1 + 0x1b);
  case 0x1b:
    *(undefined4 *)((int)param_2 + 0x17) = *(undefined4 *)((int)param_1 + 0x17);
  case 0x17:
    *(undefined4 *)((int)param_2 + 0x13) = *(undefined4 *)((int)param_1 + 0x13);
  case 0x13:
    *(undefined4 *)((int)param_2 + 0xf) = *(undefined4 *)((int)param_1 + 0xf);
  case 0xf:
    *(undefined4 *)((int)param_2 + 0xb) = *(undefined4 *)((int)param_1 + 0xb);
  case 0xb:
    *(undefined4 *)((int)param_2 + 7) = *(undefined4 *)((int)param_1 + 7);
  case 7:
    *(undefined4 *)((int)param_2 + 3) = *(undefined4 *)((int)param_1 + 3);
    *(int *)param_2 = (int)*param_1;
    return;
  }
}

