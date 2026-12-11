// rea decompile_all
// name: FUN_006e7960
// address: 0x6e7960
// body: available
// range: 0x6e7960-0x6e7acd inclusive
// range: 0x6e7b16-0x6e7b3d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e7998 (push 0x6e7b3e followed by fs-segment stack chaining); handler 0x6e7b3e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e79aa (push 0x6e7b0c followed by fs-segment stack chaining); handler 0x6e7b0c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e79e4 (push 0x6e7afb followed by fs-segment stack chaining); handler 0x6e7afb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e7a7b (push 0x6e7ace followed by fs-segment stack chaining); handler 0x6e7ace lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006e7960(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int extraout_EDX;
  undefined4 *in_FS_OFFSET;
  unkbyte10 in_ST0;
  undefined2 uStack_64;
  undefined2 uStack_62;
  undefined *puStack_60;
  undefined1 *puStack_5c;
  undefined4 uStack_58;
  undefined1 *puStack_54;
  undefined1 *puStack_50;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 local_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  int local_18;
  undefined1 local_11;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_28 = 0;
  local_20 = 0;
  local_24 = 0;
  puStack_38 = (undefined1 *)0x6e7985;
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  FUN_0040578c(param_2);
  puStack_38 = (undefined1 *)0x6e798d;
  FUN_0040578c(local_10);
  puStack_3c = &LAB_006e7b3e;
  local_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_40;
  local_11 = 0;
  puStack_48 = &LAB_006e7b0c;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  puStack_50 = (undefined1 *)0x6e79b8;
  puStack_44 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  cVar2 = FUN_006e72b4(local_8,local_10);
  if (cVar2 == '\0') {
    local_11 = 1;
    *in_FS_OFFSET = uStack_4c;
  }
  else {
    local_11 = 0;
    puStack_50 = (undefined1 *)0x6e79d6;
    local_18 = FUN_0061d548();
    puStack_54 = &LAB_006e7afb;
    uStack_58 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_58;
    puStack_5c = (undefined1 *)local_c;
    puStack_60 = &DAT_006e7b58;
    uStack_64 = 0x79f4;
    uStack_62 = 0x6e;
    puStack_50 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_00403ae8();
    uStack_64 = (undefined2)((unkuint10)in_ST0 >> 0x40);
    FUN_0040f778(&local_28);
    uStack_64 = (undefined2)local_28;
    uStack_62 = (undefined2)((uint)local_28 >> 0x10);
    FUN_0040565c(local_18 + 0x38,3);
    FUN_00405330(local_18 + 0x4c,DAT_0078dab8);
    *(undefined4 *)(local_18 + 0x50) = DAT_0078dabc;
    FUN_0061e394(local_18);
    iVar3 = (**(code **)**(undefined4 **)(local_18 + 0x1c))();
    if ((extraout_EDX != 0) || (iVar3 != 0)) {
      puStack_5c = (undefined1 *)0x6e7a6d;
      local_1c = FUN_0040437c(PTR_PTR_00426a34,1);
      puStack_60 = &LAB_006e7ace;
      uStack_64 = (undefined2)*in_FS_OFFSET;
      uStack_62 = (undefined2)((uint)*in_FS_OFFSET >> 0x10);
      *in_FS_OFFSET = &uStack_64;
      puStack_5c = (undefined1 *)((int)register0x00000010 + -4);
      FUN_0042c2c4(local_1c,*(undefined4 *)(local_18 + 0x1c));
      FUN_004055e8(&local_20,DAT_0078db9c,&DAT_006e7b64);
      FUN_004055e8(&local_24,local_20,local_10);
      FUN_0042c228(local_1c,local_24);
      puVar1 = puStack_5c;
      *in_FS_OFFSET = CONCAT22(uStack_62,uStack_64);
      puStack_5c = &LAB_006e7ad5;
      puStack_60 = (undefined *)0x6e7acd;
      FUN_00414340(&local_1c,CONCAT22(uStack_62,uStack_64),puVar1);
      return;
    }
    puStack_5c = (undefined1 *)0x6e7a54;
    FUN_00404cfc();
    *in_FS_OFFSET = uStack_4c;
  }
  puVar1 = puStack_38;
  *in_FS_OFFSET = local_40;
  puStack_38 = &LAB_006e7b45;
  puStack_3c = (undefined1 *)0x6e7b30;
  FUN_00405300(&local_28,3,puVar1);
  puStack_3c = (undefined1 *)0x6e7b3d;
  FUN_00405300(&local_10,2);
  return;
}

