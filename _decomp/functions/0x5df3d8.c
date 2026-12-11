// rea decompile_all
// name: FUN_005df3d8
// address: 0x5df3d8
// body: available
// range: 0x5df3d8-0x5df528 inclusive
// range: 0x5df5bd-0x5df5f2 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5df40f (push 0x5df5f3 followed by fs-segment stack chaining); handler 0x5df5f3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5df4fd (push 0x5df529 followed by fs-segment stack chaining); handler 0x5df529 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005df3d8(int *param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_80;
  undefined4 *puStack_7c;
  undefined1 *puStack_78;
  undefined4 uStack_74;
  undefined1 *puStack_70;
  undefined1 *puStack_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48 [13];
  undefined4 *local_14;
  undefined4 local_10;
  undefined4 local_c;
  int *local_8;
  
  puStack_6c = (undefined1 *)(local_48 + 0x11);
  local_58 = 0;
  local_5c = 0;
  local_60 = 0;
  local_64 = 0;
  local_68 = 0;
  local_54 = 0;
  local_50 = 0;
  local_4c = 0;
  local_48[0] = 0;
  local_10 = 0;
  puStack_70 = &LAB_005df5f3;
  uStack_74 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_74;
  puStack_78 = (undefined1 *)0x5df41a;
  local_c = param_2;
  local_8 = param_1;
  FUN_004052dc(param_2);
  puStack_78 = (undefined1 *)0x0;
  puStack_7c = (undefined4 *)0x5df42f;
  FUN_00406a34(&local_10,PTR_DAT_005952f4,1);
  if (local_8[1] == 1) {
    puStack_78 = (undefined1 *)0x5df44b;
    FUN_005bec8c(local_48);
    puStack_78 = (undefined1 *)0x5df459;
    FUN_00405330(local_8 + 6,local_48[0]);
    puStack_78 = (undefined1 *)0x5df46d;
    FUN_005d9f4c(local_8[7],local_8[6],&local_4c);
    puStack_78 = (undefined1 *)0x5df47d;
    FUN_004055e8(local_c,s_NTLM_005df608,local_4c);
  }
  else if (local_8[1] == 2) {
    puStack_78 = (undefined1 *)0x5df48d;
    iVar2 = FUN_0040559c(local_8[5]);
    if (iVar2 == 0) {
      puStack_78 = (undefined1 *)0x5df4a1;
      FUN_005c51f4(local_8,&DAT_005df618,&local_50);
      puStack_78 = (undefined1 *)0x5df4af;
      FUN_00405330(local_8 + 5,local_50);
      puStack_78 = (undefined1 *)0x1;
      puStack_7c = &local_54;
      uStack_80 = 0x5df4c7;
      FUN_00597884(local_8 + 5,&LAB_005df628,1);
    }
    puStack_78 = (undefined1 *)0x5df4d2;
    iVar2 = FUN_0040559c(local_8[5]);
    if (iVar2 == 0) {
      puStack_78 = (undefined1 *)0x5df4de;
      (**(code **)(*local_8 + 0x20))();
      puStack_78 = (undefined1 *)0x5df4e3;
      FUN_004124b4();
    }
    puStack_78 = (undefined1 *)0x5df4ef;
    local_14 = (undefined4 *)FUN_005a3e60(PTR_PTR_005c1920,1);
    puStack_7c = (undefined4 *)&LAB_005df529;
    uStack_80 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_80;
    puStack_78 = (undefined1 *)(local_48 + 0x11);
    FUN_005c0c58(*local_14,local_8[5],&local_10);
    puVar1 = puStack_78;
    *in_FS_OFFSET = uStack_80;
    puStack_78 = &DAT_005df530;
    puStack_7c = (undefined4 *)0x5df528;
    FUN_004043ac(local_14,uStack_80,puVar1);
    return;
  }
  puVar1 = puStack_6c;
  *in_FS_OFFSET = uStack_74;
  puStack_6c = &LAB_005df5fa;
  puStack_70 = (undefined1 *)0x5df5d7;
  FUN_00405a00(&local_68,3,puVar1);
  puStack_70 = (undefined1 *)0x5df5e4;
  FUN_00405300(&local_5c,6);
  puStack_70 = (undefined1 *)0x5df5f2;
  FUN_00406b60(&local_10,PTR_DAT_005952f4);
  return;
}

