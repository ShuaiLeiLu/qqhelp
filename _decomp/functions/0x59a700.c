// rea decompile_all
// name: FUN_0059a700
// address: 0x59a700
// body: available
// range: 0x59a700-0x59a8fe inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x59a736 (push 0x59a8ff followed by fs-segment stack chaining); handler 0x59a8ff lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0059a700(undefined4 *param_1,undefined4 *param_2,int param_3,undefined4 param_4,
                 undefined4 param_5)

{
  uint uVar1;
  undefined1 *puVar2;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  int extraout_EDX;
  int extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 *in_FS_OFFSET;
  bool bVar6;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 local_34;
  char local_2d;
  uint local_2c;
  int local_28;
  uint local_24;
  int local_20;
  undefined4 local_18;
  undefined4 local_14;
  uint local_10;
  undefined4 *local_c;
  undefined4 local_8;
  
  local_34 = 0;
  local_14 = 0;
  local_18 = 0;
  puStack_40 = (undefined1 *)0x59a723;
  local_c = param_2;
  local_8 = param_1;
  FUN_00407374(param_5);
  puStack_40 = (undefined1 *)0x59a72b;
  FUN_00407374(param_4);
  puStack_44 = &LAB_0059a8ff;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_004052dc(local_c);
  FUN_00406a34(&local_18,PTR_DAT_005952f4,1,0);
  if (param_3 < 0) {
    param_3 = 0x7fffffff;
  }
  local_24 = FUN_0042bac8(local_8);
  local_20 = extraout_EDX;
  local_2c = (**(code **)*local_8)();
  if (local_20 == extraout_EDX_00) {
    if (local_2c <= local_24) goto LAB_0059a8c3;
  }
  else if (extraout_EDX_00 <= local_20) goto LAB_0059a8c3;
  local_28 = extraout_EDX_00;
  FUN_00406a34(&local_14,PTR_DAT_005952f4,1,0x800);
  local_2d = '\0';
  do {
    uVar3 = FUN_0059862c();
    local_10 = FUN_00599d70(local_8,&local_14,0,uVar3,extraout_EDX_01);
    if ((int)local_10 < 1) break;
    uVar4 = FUN_0059a6ac(local_14,&local_10,&local_2d);
    bVar6 = CARRY4(local_24,local_10);
    local_24 = local_24 + local_10;
    local_20 = local_20 + ((int)local_10 >> 0x1f) + (uint)bVar6;
    iVar5 = FUN_0040559c(*local_c);
    if (param_3 < (int)(uVar4 + iVar5)) {
      uVar4 = param_3 - iVar5;
      local_2d = '\x01';
      bVar6 = local_24 < local_10;
      uVar1 = local_24 - local_10;
      local_24 = uVar1 + uVar4;
      local_20 = ((local_20 - ((int)local_10 >> 0x1f)) - (uint)bVar6) + ((int)uVar4 >> 0x1f) +
                 (uint)CARRY4(uVar1,uVar4);
    }
    if (0 < (int)uVar4) {
      local_10 = FUN_00406858(local_18);
      FUN_00406a34(&local_18,PTR_DAT_005952f4,1,local_10 + uVar4);
      FUN_00597850(local_14,0,&local_18,uVar4,local_10);
    }
    if (local_20 == local_28) {
      bVar6 = local_2c <= local_24;
    }
    else {
      bVar6 = local_28 <= local_20;
    }
  } while (!bVar6 && local_2d == '\0');
  FUN_0042bae8(local_8);
  FUN_00599b78(local_18,0,0xffffffff,&local_34,param_4,param_5);
  FUN_00405330(local_c,local_34);
LAB_0059a8c3:
  puVar2 = puStack_40;
  *in_FS_OFFSET = uStack_48;
  puStack_40 = &LAB_0059a906;
  puStack_44 = (undefined1 *)0x59a8d8;
  FUN_004052dc(&local_34,uStack_48,puVar2);
  puStack_44 = (undefined1 *)0x59a8eb;
  FUN_00405f54(&local_18,PTR_DAT_005952f4,2);
  puStack_44 = (undefined1 *)0x59a8fe;
  FUN_00405f54(&param_4,PTR_DAT_00595348,2);
  return;
}

