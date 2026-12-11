// rea decompile_all
// name: FUN_004205a0
// address: 0x4205a0
// body: available
// range: 0x4205a0-0x4205e2 inclusive
// range: 0x42060f-0x420677 inclusive
// range: 0x4206a4-0x420794 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42061a (push 0x420678 followed by fs-segment stack chaining); handler 0x420678 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004205a0(ushort *param_1,undefined4 param_2,int param_3)

{
  bool bVar1;
  undefined1 *puVar2;
  uint extraout_EDX;
  uint extraout_EDX_00;
  uint extraout_EDX_01;
  uint extraout_EDX_02;
  uint extraout_EDX_03;
  uint extraout_EDX_04;
  uint extraout_EDX_05;
  undefined4 *in_FS_OFFSET;
  bool bVar3;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined1 *local_1c;
  uint local_18;
  undefined1 auStack_14 [16];
  
  bVar1 = false;
  puStack_34 = (undefined1 *)0x4205bc;
  local_1c = (undefined1 *)FUN_0041cc48(param_1);
  puStack_34 = (undefined1 *)0x4205ca;
  puVar2 = (undefined1 *)FUN_0041cc48(param_2);
  local_18 = extraout_EDX;
  switch(param_3) {
  case 0:
  case 1:
  case 2:
    puStack_38 = &LAB_00420678;
    uStack_3c = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_3c;
    if (param_3 == 0) {
      bVar3 = CARRY4((uint)local_1c,(uint)puVar2);
      local_1c = local_1c + (int)puVar2;
      local_18 = extraout_EDX + extraout_EDX_00 + (uint)bVar3;
    }
    else if (param_3 == 1) {
      bVar3 = local_1c < puVar2;
      local_1c = local_1c + -(int)puVar2;
      local_18 = (extraout_EDX - extraout_EDX_00) - (uint)bVar3;
    }
    else if (param_3 == 2) {
      puStack_34 = auStack_14 + 0x10;
      local_1c = (undefined1 *)FUN_004063fc(local_1c,extraout_EDX);
      local_18 = extraout_EDX_01;
    }
    *in_FS_OFFSET = uStack_3c;
    break;
  case 3:
    bVar1 = true;
    break;
  case 4:
    uStack_3c = 0x4206bc;
    puStack_38 = puVar2;
    local_1c = (undefined1 *)FUN_00406420(local_1c,extraout_EDX);
    local_18 = extraout_EDX_02;
    break;
  case 5:
    uStack_3c = 0x4206d8;
    puStack_38 = puVar2;
    local_1c = (undefined1 *)FUN_0040649c(local_1c,extraout_EDX);
    local_18 = extraout_EDX_03;
    break;
  case 6:
    puStack_34 = (undefined1 *)0x4206f0;
    local_1c = (undefined1 *)FUN_00406518(local_1c,extraout_EDX,puVar2);
    local_18 = extraout_EDX_04;
    break;
  case 7:
    puStack_34 = (undefined1 *)0x420708;
    local_1c = (undefined1 *)FUN_00406538(local_1c,extraout_EDX,puVar2);
    local_18 = extraout_EDX_05;
    break;
  case 8:
    local_1c = (undefined1 *)((uint)local_1c & (uint)puVar2);
    local_18 = extraout_EDX & extraout_EDX_00;
    break;
  case 9:
    local_1c = (undefined1 *)((uint)local_1c | (uint)puVar2);
    local_18 = extraout_EDX | extraout_EDX_00;
    break;
  case 10:
    local_1c = (undefined1 *)((uint)local_1c ^ (uint)puVar2);
    local_18 = extraout_EDX ^ extraout_EDX_00;
    break;
  default:
    puStack_34 = (undefined1 *)0x420751;
    FUN_0041ac98();
  }
  if (bVar1) {
    puStack_34 = (undefined1 *)0x420763;
    FUN_00420380(param_1,param_2,param_3);
  }
  else {
    if ((*param_1 & 0xbfe8) != 0) {
      puStack_34 = (undefined1 *)0x420777;
      FUN_0041b3b8(param_1);
    }
    *(undefined1 **)(param_1 + 4) = local_1c;
    *(uint *)(param_1 + 6) = local_18;
    *param_1 = 0x14;
  }
  return;
}

