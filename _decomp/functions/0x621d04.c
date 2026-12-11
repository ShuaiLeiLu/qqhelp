// rea decompile_all
// name: FUN_00621d04
// address: 0x621d04
// body: available
// range: 0x621d04-0x621d70 inclusive
// range: 0x621d7e-0x621f6e inclusive
// range: 0x621f86-0x621fa3 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x621d1e (push 0x621fa4 followed by fs-segment stack chaining); handler 0x621fa4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x621d3c (push 0x621f6f followed by fs-segment stack chaining); handler 0x621f6f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x621d4a (push 0x621d71 followed by fs-segment stack chaining); handler 0x621d71 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00621d04(int *param_1)

{
  HGLOBAL hGlobal;
  undefined1 *puVar1;
  int iVar2;
  LPSTREAM *ppstm;
  undefined4 uVar3;
  undefined4 uVar4;
  int *piVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar6;
  undefined *puVar7;
  undefined4 *puVar8;
  undefined *puVar9;
  undefined1 auStack_3a [6];
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int local_10 [2];
  int *local_8;
  
  puStack_20 = (undefined1 *)(local_10 + 3);
  local_10[1] = 0;
  local_10[0] = 0;
  puStack_24 = &LAB_00621fa4;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  piVar5 = local_10 + 3;
  local_8 = param_1;
  if (param_1[0x88] == 0) {
    puStack_30 = &LAB_00621f6f;
    uStack_34 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_34;
    uVar3 = *in_FS_OFFSET;
    *in_FS_OFFSET = auStack_3a + -6;
    puStack_2c = (undefined1 *)(local_10 + 3);
    FUN_00407300(local_10);
    piVar5 = (int *)local_8[0x86];
    iVar2 = (**(code **)(*piVar5 + 0x10))();
    *in_FS_OFFSET = piVar5;
    if ((iVar2 != 0) || (local_10[0] == 0)) {
      iVar2 = *(int *)local_8[0x86];
      (**(code **)(iVar2 + 0xc))(iVar2,piVar5,uVar3,(int *)local_8[0x86]);
      FUN_004b3354();
    }
    hGlobal = (HGLOBAL)local_8[0x85];
    if (hGlobal == (HGLOBAL)0x0) {
      (**(code **)(*(int *)local_8[0x87] + 0x20))();
      FUN_004b3354();
    }
    else {
      ppstm = (LPSTREAM *)FUN_00407300(local_10 + 1);
      CreateStreamOnHGlobal(hGlobal,0,ppstm);
      FUN_004b3354();
      (**(code **)(*(int *)local_8[0x87] + 0x14))();
      FUN_004b3354();
      FUN_0062250c(local_8);
    }
    FUN_00407300(local_8 + 0x88);
    (*(code *)**(undefined4 **)local_8[0x86])();
    FUN_004b3354();
    uVar3 = FUN_00407300(local_8 + 0x89);
    puVar9 = &DAT_00621fc4;
    puVar8 = (undefined4 *)local_8[0x86];
    (**(code **)*puVar8)();
    FUN_004b3354();
    uVar4 = FUN_00407300(local_8 + 0x8a);
    puVar7 = &DAT_00621fd4;
    puVar6 = (undefined4 *)local_8[0x86];
    (**(code **)*puVar6)();
    piVar5 = local_8;
    if (local_8 != (int *)0x0) {
      piVar5 = local_8 + 0x93;
    }
    FUN_004b37ac(local_8[0x86],&DAT_00621fe4,piVar5,local_8 + 0x8d,puVar6,puVar7,uVar4,puVar8,puVar9
                 ,uVar3);
    iVar2 = local_8[0x84];
    if (iVar2 != 0) {
      iVar2 = iVar2 + 8;
    }
    FUN_004b37ac(local_8[0x86],local_8[0x82] + 0x10,iVar2,local_8 + 0x8e);
    if ((*(byte *)(local_8[0x82] + 0x2c) & 1) != 0) {
      (**(code **)(*local_8 + 0xdc))();
    }
    if ((*(byte *)(local_8[0x82] + 0x2c) & 8) != 0) {
      (**(code **)(*local_8 + 0xdc))();
    }
    if ((*(byte *)(local_8[0x82] + 0x2c) & 4) != 0) {
      (**(code **)(*local_8 + 0xdc))();
    }
    if ((*(byte *)(local_8[0x82] + 0x2c) & 2) != 0) {
      (**(code **)(*local_8 + 0xdc))();
    }
    (**(code **)(*(int *)local_8[0x88] + 0x14))();
    FUN_00623bf0();
    *in_FS_OFFSET = uStack_34;
    piVar5 = (int *)puStack_20;
  }
  puStack_20 = (undefined1 *)piVar5;
  puVar1 = puStack_20;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_00621fab;
  puStack_24 = (undefined1 *)0x621f9b;
  FUN_00407300(local_10,uStack_28,puVar1);
  puStack_24 = (undefined1 *)0x621fa3;
  FUN_00407300(local_10 + 1);
  return;
}

