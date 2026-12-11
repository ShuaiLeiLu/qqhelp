// rea decompile_all
// name: FUN_006e68c0
// address: 0x6e68c0
// body: available
// range: 0x6e68c0-0x6e6973 inclusive
// range: 0x6e69af-0x6e6a02 inclusive
// range: 0x6e6a0d-0x6e6a35 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e68e4 (push 0x6e6a36 followed by fs-segment stack chaining); handler 0x6e6a36 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e68f2 (push 0x6e6a03 followed by fs-segment stack chaining); handler 0x6e6a03 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006e68c0(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 local_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_24;
  int local_20;
  undefined4 local_1c;
  int *local_18;
  int local_14;
  int local_10;
  uint local_c;
  undefined4 local_8;
  
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
  local_24 = 0;
  local_18 = (int *)0x0;
  local_1c = 0;
  local_20 = 0;
  puStack_38 = &LAB_006e6a36;
  local_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_3c;
  puStack_44 = &LAB_006e6a03;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  FUN_00405374(&local_20,DAT_0078da88);
  local_c = 0x1505;
  local_8 = 0;
  local_14 = FUN_0040559c(local_20);
  local_10 = local_14 >> 0x1f;
  FUN_00406a34(&local_18,PTR_DAT_006e689c,1,local_14 + 1);
  *local_18 = local_c << 5;
  local_18[1] = local_8 << 5 | local_c >> 0x1b;
  if (0 < local_14) {
    iVar3 = 1;
    iVar4 = local_14;
    do {
      uVar2 = (uint)*(byte *)(local_20 + -1 + iVar3);
      local_18[iVar3 * 2] = local_c * 0x20 + uVar2;
      local_18[iVar3 * 2 + 1] =
           (local_8 << 5 | local_c >> 0x1b) + (uint)CARRY4(local_c * 0x20,uVar2);
      local_c = (uint)*(byte *)(local_20 + -1 + iVar3);
      local_8 = 0;
      iVar3 = iVar3 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  iVar4 = FUN_00406858(local_18);
  if (-1 < iVar4 + -1) {
    do {
      FUN_0040d194(&local_24);
      FUN_004055a4(&local_1c,local_24);
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  FUN_004055a4(&local_1c,s_tencentQQVIP123443safde_____1282_006e6a4c);
  FUN_005841d4(local_1c,param_2);
  puVar1 = puStack_34;
  *in_FS_OFFSET = uStack_48;
  *in_FS_OFFSET = local_3c;
  puStack_34 = &LAB_006e6a3d;
  puStack_38 = (undefined1 *)0x6e6a27;
  FUN_00405300(&local_24,3,puVar1);
  puStack_38 = (undefined1 *)0x6e6a35;
  FUN_00406b60(&local_18,PTR_DAT_006e689c);
  return;
}

