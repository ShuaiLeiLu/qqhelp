// rea decompile_all
// name: FUN_005c13f0
// address: 0x5c13f0
// body: available
// range: 0x5c13f0-0x5c15b6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c1410 (push 0x5c15b7 followed by fs-segment stack chaining); handler 0x5c15b7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005c13f0(int param_1,int param_2,char param_3,int *param_4)

{
  int iVar1;
  undefined1 *puVar2;
  uint uVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  uint local_18;
  int local_10;
  byte *local_c;
  char local_5;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = (byte *)0x0;
  puStack_2c = &LAB_005c15b7;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  local_5 = param_3;
  FUN_00406a34(&local_c,PTR_DAT_005952f4,1,4);
  iVar4 = 0;
  local_18 = FUN_00406858(param_2);
  uVar3 = local_18 & 0x80000003;
  if ((int)uVar3 < 0) {
    uVar3 = (uVar3 - 1 | 0xfffffffc) + 1;
  }
  if (uVar3 != 0) {
    if ((int)local_18 < 0) {
      local_18 = local_18 + 3;
    }
    local_18 = ((int)local_18 >> 2) << 2;
  }
  local_10 = 0;
  uVar3 = local_18;
  if ((int)local_18 < 0) {
    uVar3 = local_18 + 3;
  }
  iVar1 = ((int)uVar3 >> 2) * 3;
  FUN_00406a34(param_4,PTR_DAT_005952f4,1,iVar1);
  if (0 < (int)local_18) {
    do {
      *local_c = *(byte *)(param_2 + iVar4);
      local_c[1] = *(byte *)(param_2 + 1 + iVar4);
      local_c[2] = *(byte *)(param_2 + 2 + iVar4);
      local_c[3] = *(byte *)(param_2 + 3 + iVar4);
      iVar4 = iVar4 + 4;
      *(byte *)(*param_4 + local_10) =
           *(char *)(param_1 + 0x37 + (uint)*local_c) << 2 |
           *(byte *)(param_1 + 0x37 + (uint)local_c[1]) >> 4 & 3;
      *(byte *)(*param_4 + 1 + local_10) =
           *(char *)(param_1 + 0x37 + (uint)local_c[1]) << 4 |
           *(byte *)(param_1 + 0x37 + (uint)local_c[2]) >> 2 & 0xf;
      *(byte *)(*param_4 + 2 + local_10) =
           *(char *)(param_1 + 0x37 + (uint)local_c[2]) << 6 |
           *(byte *)(param_1 + 0x37 + (uint)local_c[3]) & 0x3f;
      local_10 = local_10 + 3;
    } while (iVar4 < (int)local_18);
  }
  if (((local_5 == '\0') && (0 < iVar4)) &&
     (*(char *)(param_1 + 0xb7) == *(char *)(param_2 + -1 + iVar4))) {
    if (*(char *)(param_1 + 0xb7) == *(char *)(param_2 + -2 + iVar4)) {
      iVar4 = 2;
    }
    else {
      iVar4 = 1;
    }
    FUN_00406a34(param_4,PTR_DAT_005952f4,1,iVar1 - iVar4);
  }
  puVar2 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_005c15be;
  puStack_2c = (undefined1 *)0x5c15b6;
  FUN_00406b60(&local_c,PTR_DAT_005952f4,puVar2);
  return;
}

