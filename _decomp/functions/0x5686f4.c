// rea decompile_all
// name: FUN_005686f4
// address: 0x5686f4
// body: available
// range: 0x5686f4-0x568a0e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_005686f4(int param_1)

{
  char cVar1;
  undefined4 uVar2;
  int cx;
  int cy;
  HDC pHVar3;
  HDC pHVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  byte bVar7;
  undefined4 auStackY_17f8 [1518];
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int x1;
  int y1;
  DWORD DVar12;
  undefined4 local_1c [4];
  
  bVar7 = 0;
  if ((*(char *)(param_1 + 0x3c) == '\0') || (cVar1 = FUN_00568d64(param_1), cVar1 == '\0')) {
    FUN_00407b64(0,0,0,local_1c,0);
    puVar5 = (undefined4 *)(param_1 + 0x7a94 + (uint)bVar7 * -8);
    *(undefined4 *)(param_1 + 0x7a90) = local_1c[0];
    puVar6 = puVar5 + (uint)bVar7 * -2 + 1;
    *puVar5 = auStackY_17f8[(uint)bVar7 * -2 + 0x5f8];
    *puVar6 = auStackY_17f8[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 0x5f9];
    puVar6[(uint)bVar7 * -2 + 1] =
         (auStackY_17f8 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + 0x5f9)[(uint)bVar7 * -2 + 1];
    return;
  }
  if (*(int *)(param_1 + 0x7a88) != 0) {
    FUN_00414340(param_1 + 0x7a88);
  }
  if (*(int *)(param_1 + 0x7a8c) != 0) {
    FUN_00414340(param_1 + 0x7a8c);
  }
  uVar2 = FUN_004ba078(PTR_PTR_004b84d4,1);
  *(undefined4 *)(param_1 + 0x7a88) = uVar2;
  uVar2 = FUN_004ba078(PTR_PTR_004b84d4,1);
  *(undefined4 *)(param_1 + 0x7a8c) = uVar2;
  if (*(int *)(param_1 + 0x78a0) < 0) {
    if ((DAT_0077afb4 != 0) && (DAT_0077afb8 != 0)) {
      (**(code **)(**(int **)(param_1 + 0x7a88) + 8))(*(int **)(param_1 + 0x7a88),DAT_0077afb4);
      (**(code **)(**(int **)(param_1 + 0x7a8c) + 8))(*(int **)(param_1 + 0x7a8c),DAT_0077afb8);
      FUN_00407b64(9,9,9,local_1c,9);
      puVar5 = (undefined4 *)(param_1 + 0x7a94 + (uint)bVar7 * -8);
      *(undefined4 *)(param_1 + 0x7a90) = local_1c[0];
      puVar6 = puVar5 + (uint)bVar7 * -2 + 1;
      *puVar5 = auStackY_17f8[(uint)bVar7 * -2 + 0x5f8];
      *puVar6 = auStackY_17f8[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 0x5f9];
      puVar6[(uint)bVar7 * -2 + 1] =
           (auStackY_17f8 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + 0x5f9)[(uint)bVar7 * -2 + 1];
    }
  }
  else {
    iVar11 = *(int *)(param_1 + 0x7888);
    if (*(int *)(iVar11 + 0x44) == 0) {
      *(int *)(param_1 + 0x7a94) =
           (int)*(short *)(*(int *)(param_1 + 0x788c) + 0x2e + *(int *)(param_1 + 0x78a0) * 0x38) -
           *(int *)(iVar11 + 0x3c);
      *(int *)(param_1 + 0x7a90) =
           (int)*(short *)(*(int *)(param_1 + 0x788c) + 0x2c + *(int *)(param_1 + 0x78a0) * 0x38) -
           *(int *)(iVar11 + 0x3c);
      *(int *)(param_1 + 0x7a98) =
           (int)*(short *)(*(int *)(param_1 + 0x788c) + 0x30 + *(int *)(param_1 + 0x78a0) * 0x38) -
           *(int *)(iVar11 + 0x3c);
      *(int *)(param_1 + 0x7a9c) =
           (int)*(short *)(*(int *)(param_1 + 0x788c) + 0x32 + *(int *)(param_1 + 0x78a0) * 0x38) -
           *(int *)(iVar11 + 0x3c);
    }
    else {
      uVar2 = *(undefined4 *)(iVar11 + 0x3c);
      FUN_00407b64(uVar2,uVar2,uVar2,local_1c,uVar2);
      puVar5 = (undefined4 *)(param_1 + 0x7a94 + (uint)bVar7 * -8);
      *(undefined4 *)(param_1 + 0x7a90) = local_1c[0];
      puVar6 = puVar5 + (uint)bVar7 * -2 + 1;
      *puVar5 = auStackY_17f8[(uint)bVar7 * -2 + 0x5f8];
      *puVar6 = auStackY_17f8[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 0x5f9];
      puVar6[(uint)bVar7 * -2 + 1] =
           (auStackY_17f8 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + 0x5f9)[(uint)bVar7 * -2 + 1];
    }
    cx = FUN_004b5f40(*(int *)(param_1 + 0x788c) + *(int *)(param_1 + 0x78a0) * 0x38);
    cy = FUN_004b5f78(*(int *)(param_1 + 0x788c) + *(int *)(param_1 + 0x78a0) * 0x38);
    FUN_0043c8ec(*(undefined4 *)(param_1 + 0x7a8c),7);
    (**(code **)(**(int **)(param_1 + 0x7a8c) + 0x40))(*(int **)(param_1 + 0x7a8c),cx);
    (**(code **)(**(int **)(param_1 + 0x7a8c) + 0x34))(*(int **)(param_1 + 0x7a8c),cy);
    DVar12 = 0xcc0020;
    y1 = 0;
    x1 = 0;
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x788c) + *(int *)(param_1 + 0x78a0) * 0x38));
    pHVar3 = (HDC)FUN_00436ed0();
    iVar10 = 0;
    iVar8 = 0;
    iVar11 = cx;
    iVar9 = cy;
    FUN_0043b8dc(*(undefined4 *)(param_1 + 0x7a8c));
    pHVar4 = (HDC)FUN_00436ed0();
    BitBlt(pHVar4,iVar8,iVar10,iVar11,iVar9,pHVar3,x1,y1,DVar12);
    if (*(short *)(*(int *)(param_1 + 0x788c) + 0x1c + *(int *)(param_1 + 0x78a0) * 0x38) == 1) {
      (**(code **)(**(int **)(param_1 + 0x7a88) + 8))
                (*(int **)(param_1 + 0x7a88),*(undefined4 *)(param_1 + 0x7a8c));
    }
    else {
      FUN_0043c8ec(*(undefined4 *)(param_1 + 0x7a88),
                   CONCAT31((int3)((uint)*(int *)(param_1 + 0x788c) >> 8),7));
      (**(code **)(**(int **)(param_1 + 0x7a88) + 0x40))(*(int **)(param_1 + 0x7a88),cx);
      (**(code **)(**(int **)(param_1 + 0x7a88) + 0x34))(*(int **)(param_1 + 0x7a88),cy);
      DVar12 = 0xcc0020;
      iVar10 = 0;
      iVar11 = cx;
      FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x788c) + *(int *)(param_1 + 0x78a0) * 0x38));
      pHVar3 = (HDC)FUN_00436ed0();
      iVar8 = 0;
      iVar9 = 0;
      FUN_0043b8dc(*(undefined4 *)(param_1 + 0x7a88));
      pHVar4 = (HDC)FUN_00436ed0();
      BitBlt(pHVar4,iVar9,iVar8,cx,cy,pHVar3,iVar11,iVar10,DVar12);
    }
  }
  if (_DAT_00568a10 <= (float10)*(double *)(*(int *)(param_1 + 0x7888) + 0x10)) {
    return;
  }
  FUN_004c17ac(*(undefined4 *)(param_1 + 0x7a88));
  FUN_004c17ac(*(undefined4 *)(param_1 + 0x7a8c));
  return;
}

