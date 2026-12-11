// rea decompile_all
// name: FUN_0047fc28
// address: 0x47fc28
// body: available
// range: 0x47fc28-0x47fdae inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x47fc4f (push 0x47fdaf followed by fs-segment stack chaining); handler 0x47fdaf lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047fc28(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4,
                 undefined4 param_5,undefined4 param_6,undefined4 param_7,undefined4 param_8)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_60;
  undefined1 *puStack_5c;
  undefined1 *puStack_58;
  undefined1 local_48 [4];
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_38;
  undefined4 local_34;
  undefined2 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_58 = (undefined1 *)0x47fc41;
  local_c = param_3;
  local_8 = param_1;
  FUN_0040578c(param_1);
  puStack_5c = &LAB_0047fdaf;
  uStack_60 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_60;
  puStack_58 = local_48 + 0x44;
  iVar2 = FUN_004058e0(&DAT_0047fdcc,local_8);
  if (iVar2 == 0) {
    FUN_004055e8(&local_8,s_http____0047fdd8,local_8);
  }
  FUN_00480b78(local_48,0x3c);
  local_40 = 0x21;
  local_34 = 0x101;
  local_28 = 0x81;
  local_20 = 0x81;
  local_18 = 0x801;
  local_10 = 0x801;
  local_44 = FUN_00402ee0(0x21);
  local_38 = FUN_00402ee0(0x101);
  local_2c = FUN_00402ee0(0x81);
  local_24 = FUN_00402ee0(0x81);
  local_1c = FUN_00402ee0(0x801);
  local_14 = FUN_00402ee0(0x801);
  FUN_0040559c(local_8);
  FUN_0040579c(local_8);
  iVar2 = InternetCrackUrlA();
  if (iVar2 != 0) {
    FUN_004054d4(param_2,local_44);
    FUN_004054d4(local_c,local_38);
    FUN_004054d4(param_8,local_1c);
    FUN_004054d4(param_7,local_2c);
    FUN_004054d4(param_6,local_24);
    FUN_004054d4(param_5,local_14);
    *param_4 = local_30;
  }
  FUN_00402f10(local_44);
  FUN_00402f10(local_38);
  FUN_00402f10(local_2c);
  FUN_00402f10(local_24);
  FUN_00402f10(local_1c);
  FUN_00402f10(local_14);
  puVar1 = puStack_58;
  *in_FS_OFFSET = uStack_60;
  puStack_58 = &LAB_0047fdb6;
  puStack_5c = (undefined1 *)0x47fdae;
  FUN_004052dc(&local_8,uStack_60,puVar1);
  return;
}

