// rea decompile_all
// name: FUN_005633c4
// address: 0x5633c4
// body: available
// range: 0x5633c4-0x563991 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5633ef (push 0x563992 followed by fs-segment stack chaining); handler 0x563992 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005633c4(undefined4 *param_1,undefined1 *param_2,undefined4 param_3,int param_4)

{
  undefined1 *puVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int *piVar5;
  uint y;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  HDC hdcSrc;
  HDC hdc;
  int iVar9;
  int unaff_ESI;
  undefined4 *puVar10;
  undefined4 *puVar11;
  undefined4 *in_FS_OFFSET;
  byte bVar12;
  undefined1 *apuStackY_181c [1524];
  undefined4 in_stack_ffffffb4;
  undefined4 in_stack_ffffffb8;
  undefined4 in_stack_ffffffbc;
  undefined4 in_stack_ffffffc0;
  undefined4 uVar13;
  uint cx;
  uint cy;
  int y1;
  undefined1 **ppuVar14;
  DWORD rop;
  undefined1 *local_28;
  undefined1 *local_24 [2];
  undefined2 local_10;
  undefined1 *local_8;
  
  bVar12 = 0;
  iVar9 = 0xe;
  do {
    iVar9 = iVar9 + -1;
  } while (iVar9 != 0);
  local_24[1] = (undefined1 *)0x5633e4;
  local_8 = param_2;
  FUN_0040578c(param_2);
  local_24[0] = &LAB_00563992;
  local_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  if (param_1[0xd] == 0) {
    param_1[0xe] = 0xffffffff;
    local_24[1] = (undefined1 *)(local_24 + 8);
  }
  else if (param_1[0xd] == 1) {
    local_24[1] = (undefined1 *)(local_24 + 8);
    (**(code **)**(undefined4 **)(param_4 + -4))
              (*(undefined4 **)(param_4 + -4),s_GLOBALINFO_005639a8,local_8);
    if (unaff_ESI == 0) {
      param_1[0xe] = 0xffffffff;
    }
    else {
      iVar6 = FUN_00406858(*(undefined4 *)(*(int *)(param_4 + -0x14) + 0x788c));
      FUN_00406a34(*(int *)(param_4 + -0x14) + 0x788c,PTR_DAT_004b5eb0,1);
      iVar9 = *(int *)(*(int *)(param_4 + -0x14) + 0x788c) + iVar6 * 0x38;
      FUN_00405330(iVar9 + 8,local_8);
      FUN_00405330(iVar9 + 4,s_GLOBALINFO_005639a8);
      *(undefined4 *)(iVar9 + 0x28) = *(undefined4 *)(param_4 + -0x14);
      *(undefined1 *)(iVar9 + 0x24) = 0;
      FUN_004057fc(unaff_ESI,0x11,4);
      FUN_0040d214(in_stack_ffffffbc);
      FUN_004057fc(unaff_ESI,0xc,4);
      uVar7 = FUN_0040d214(in_stack_ffffffb8);
      FUN_004057fc(unaff_ESI,7,4);
      uVar3 = FUN_0040d214(in_stack_ffffffb4);
      uVar13 = 0x563516;
      FUN_004057fc(unaff_ESI,2,4);
      uVar4 = FUN_0040d214(apuStackY_181c[0x5f3]);
      FUN_00407b64(uVar4,uVar3,uVar7);
      puVar10 = (undefined4 *)(iVar9 + 0x10 + (uint)bVar12 * -8);
      *(undefined4 *)(iVar9 + 0xc) = uVar13;
      puVar11 = puVar10 + (uint)bVar12 * -2 + 1;
      *puVar10 = apuStackY_181c[(uint)bVar12 * -2 + 0x5f8];
      *puVar11 = local_24[(uint)bVar12 * -2 + (uint)bVar12 * -2 + -5];
      puVar11[(uint)bVar12 * -2 + 1] =
           (local_24 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + -5)[(uint)bVar12 * -2 + 1];
      FUN_004057fc(unaff_ESI,0x16,4);
      uVar2 = FUN_0040d214(apuStackY_181c[0x5f2]);
      *(undefined2 *)(iVar9 + 0x2c) = uVar2;
      FUN_004057fc(unaff_ESI,0x1b,4);
      uVar2 = FUN_0040d214(apuStackY_181c[0x5f1]);
      *(undefined2 *)(iVar9 + 0x2e) = uVar2;
      FUN_004057fc(unaff_ESI,0x20,4);
      uVar2 = FUN_0040d214(apuStackY_181c[0x5f0]);
      *(undefined2 *)(iVar9 + 0x30) = uVar2;
      FUN_004057fc(unaff_ESI,0x25,4);
      uVar2 = FUN_0040d214(apuStackY_181c[0x5ef]);
      *(undefined2 *)(iVar9 + 0x32) = uVar2;
      FUN_004057fc(unaff_ESI,0x2a,1);
      uVar2 = FUN_0040d214(apuStackY_181c[0x5ee]);
      *(undefined2 *)(iVar9 + 0x1c) = uVar2;
      FUN_004057fc(unaff_ESI,0x2c,1);
      uVar2 = FUN_0040d214(apuStackY_181c[0x5ed]);
      *(undefined2 *)(iVar9 + 0x1e) = uVar2;
      FUN_004057fc(unaff_ESI,0x2e,1);
      uVar2 = FUN_0040d214(apuStackY_181c[0x5ec]);
      *(undefined2 *)(iVar9 + 0x22) = uVar2;
      FUN_004057fc(unaff_ESI,0x30,1);
      uVar2 = FUN_0040d214(apuStackY_181c[0x5eb]);
      *(undefined2 *)(iVar9 + 0x20) = uVar2;
      *(undefined4 *)(iVar9 + 0x34) = 0;
      param_1[0xe] = iVar6;
    }
  }
  else {
    local_24[1] = (undefined1 *)(local_24 + 8);
    piVar5 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
    FUN_0043bde8(piVar5,DAT_00788668,s_BLUR5_005639bc);
    y = (**(code **)(*piVar5 + 0x2c))();
    iVar9 = (int)y >> 1;
    if (iVar9 < 0) {
      iVar9 = iVar9 + (uint)((y & 1) != 0);
    }
    if (param_1[8] == -1) {
      param_1[8] = iVar9;
    }
    if (param_1[9] == -1) {
      param_1[9] = iVar9;
    }
    if (param_1[10] == -1) {
      param_1[10] = iVar9;
    }
    if (param_1[0xb] == -1) {
      param_1[0xb] = iVar9;
    }
    iVar6 = FUN_00406858(*(undefined4 *)(*(int *)(param_4 + -0x14) + 0x788c));
    FUN_00406a34(*(int *)(param_4 + -0x14) + 0x788c,PTR_DAT_004b5eb0,1);
    puVar10 = (undefined4 *)(*(int *)(*(int *)(param_4 + -0x14) + 0x788c) + iVar6 * 0x38);
    uVar7 = FUN_00515d88(y,y * 2);
    *puVar10 = uVar7;
    FUN_00405330(puVar10 + 1,s_GLOBALINFO_005639a8);
    FUN_00405330(puVar10 + 2,local_8);
    (**(code **)(*(int *)*puVar10 + 0x20))();
    FUN_00407b64(0,0,y);
    puVar11 = puVar10 + (uint)bVar12 * -2 + 4;
    puVar10[3] = in_stack_ffffffc0;
    *puVar11 = apuStackY_181c[(uint)bVar12 * -2 + 0x5f8];
    puVar11[(uint)bVar12 * -2 + 1] = local_24[(uint)bVar12 * -2 + (uint)bVar12 * -2 + -5];
    (puVar11 + (uint)bVar12 * -2 + 1)[(uint)bVar12 * -2 + 1] =
         (local_24 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + -5)[(uint)bVar12 * -2 + 1];
    *(undefined2 *)(puVar10 + 7) = 1;
    *(undefined2 *)((int)puVar10 + 0x1e) = 1;
    local_10 = (undefined2)iVar9;
    *(undefined2 *)(puVar10 + 8) = local_10;
    puVar10[10] = *(undefined4 *)(param_4 + -0x14);
    *(undefined2 *)(puVar10 + 0xb) = *(undefined2 *)(puVar10 + 8);
    *(undefined2 *)((int)puVar10 + 0x2e) = *(undefined2 *)(puVar10 + 8);
    *(undefined2 *)(puVar10 + 0xc) = *(undefined2 *)(puVar10 + 8);
    *(undefined2 *)((int)puVar10 + 0x32) = *(undefined2 *)(puVar10 + 8);
    *(undefined2 *)((int)puVar10 + 0x22) = 1;
    FUN_00407b64(0,0,y);
    ppuVar14 = apuStackY_181c + 0x5f7;
    FUN_0043b8dc(*puVar10);
    uVar7 = FUN_00436ed0();
    FUN_00510860(uVar7,ppuVar14,param_1[1]);
    FUN_00407b64(0,iVar9,y);
    ppuVar14 = apuStackY_181c + 0x5f7;
    FUN_0043b8dc(*puVar10);
    uVar7 = FUN_00436ed0();
    FUN_00510860(uVar7,ppuVar14,param_1[3]);
    iVar8 = FUN_0043b8dc(*puVar10);
    FUN_00436648(*(undefined4 *)(iVar8 + 0x14),0);
    iVar8 = FUN_0043b8dc(*puVar10);
    FUN_00436328(*(undefined4 *)(iVar8 + 0x10),0);
    iVar8 = FUN_0043b8dc(*puVar10);
    FUN_0043652c(*(undefined4 *)(iVar8 + 0x14),*param_1);
    iVar8 = FUN_0043b8dc(*puVar10);
    FUN_0043624c(*(undefined4 *)(iVar8 + 0x10),*param_1);
    FUN_00407b80(0,1,apuStackY_181c + 0x5e9);
    FUN_00407b80(iVar9 + -1,iVar9,apuStackY_181c + 0x5e9);
    local_28 = apuStackY_181c[0x5e9];
    local_24[0] = apuStackY_181c[0x5ea];
    FUN_00407b80(0,y - 2,apuStackY_181c + 0x5e9);
    local_24[1] = apuStackY_181c[0x5e9];
    uVar7 = FUN_0043b8dc(*puVar10);
    FUN_00436a10(uVar7,local_24 + -3,2);
    iVar8 = FUN_0043b8dc(*puVar10);
    FUN_0043652c(*(undefined4 *)(iVar8 + 0x14),param_1[2]);
    iVar8 = FUN_0043b8dc(*puVar10);
    FUN_0043624c(*(undefined4 *)(iVar8 + 0x10),param_1[2]);
    FUN_00407b80(y - 1,1,apuStackY_181c + 0x5e9);
    FUN_00407b80(iVar9 + 1,iVar9,apuStackY_181c + 0x5e9);
    local_28 = apuStackY_181c[0x5e9];
    local_24[0] = apuStackY_181c[0x5ea];
    FUN_00407b80(y - 1,y - 2,apuStackY_181c + 0x5e9);
    local_24[1] = apuStackY_181c[0x5e9];
    uVar7 = FUN_0043b8dc(*puVar10);
    FUN_00436a10(uVar7,local_24 + -3,2);
    rop = 0xcc0020;
    y1 = 0;
    iVar8 = 0;
    FUN_0043b8dc(piVar5);
    hdcSrc = (HDC)FUN_00436ed0();
    iVar9 = 0;
    cx = y;
    cy = y;
    FUN_0043b8dc(*puVar10);
    hdc = (HDC)FUN_00436ed0();
    apuStackY_181c[0x5f3] = (undefined1 *)0x563959;
    BitBlt(hdc,iVar9,y,cx,cy,hdcSrc,iVar8,y1,rop);
    param_1[0xe] = iVar6;
    FUN_004043ac(piVar5);
  }
  puVar1 = local_24[1];
  *in_FS_OFFSET = local_28;
  local_24[1] = &LAB_00563999;
  local_24[0] = (undefined1 *)0x563981;
  FUN_00405300(apuStackY_181c + 0x5eb,0xc,puVar1);
  local_24[0] = (undefined1 *)0x563989;
  FUN_004052dc(local_24 + 3);
  local_24[0] = (undefined1 *)0x563991;
  FUN_004052dc(&local_8);
  return;
}

