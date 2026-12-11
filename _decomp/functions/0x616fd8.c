// rea decompile_all
// name: FUN_00616fd8
// address: 0x616fd8
// body: available
// range: 0x616fd8-0x6170cc inclusive
// range: 0x617124-0x617129 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x617043 (push 0x6170cd followed by fs-segment stack chaining); handler 0x6170cd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00616fd8(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  undefined1 *puVar2;
  undefined1 uVar3;
  undefined4 *puVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  char *local_14;
  undefined1 *local_10;
  undefined1 local_c [8];
  
  puStack_24 = (undefined1 *)0x616ff0;
  (**(code **)(**(int **)(*(int *)(param_4 + -4) + 0x20) + 0x18))();
  iVar7 = *(int *)(*(int *)(param_4 + -4) + 0x20);
  iVar1 = *(int *)(iVar7 + 8);
  if ((iVar1 == 0) || (iVar1 == 0x100)) {
    return;
  }
  puStack_24 = (undefined1 *)0x61701e;
  uVar3 = FUN_006128b0(iVar7,0,param_4);
  puStack_24 = (undefined1 *)0x3;
  puStack_28 = (undefined1 *)0x617035;
  puVar4 = (undefined4 *)FUN_0060f1f0(PTR_PTR_0060f0f0,1,param_1);
  puStack_28 = &LAB_006170cd;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_24 = local_c + 8;
  uVar5 = FUN_006158e0(*(undefined4 *)(param_4 + -4),4);
  uVar5 = uVar5 & 0xffff;
  if (-1 < (int)(uVar5 - 1)) {
    iVar7 = 0;
    do {
      local_14 = (char *)(**(code **)*puVar4)(puVar4,iVar7);
      local_10 = (undefined1 *)FUN_00616738(*(undefined4 *)(param_4 + -4),iVar7);
      uVar6 = FUN_006158e0(*(undefined4 *)(param_4 + -4),3);
      uVar6 = uVar6 & 0xffff;
      if (-1 < (int)(uVar6 - 1)) {
        do {
          if (*local_14 != '\0') {
            *local_10 = uVar3;
          }
          local_14 = local_14 + 1;
          local_10 = local_10 + 1;
          uVar6 = uVar6 - 1;
        } while (uVar6 != 0);
      }
      iVar7 = iVar7 + 1;
      uVar5 = uVar5 - 1;
    } while (uVar5 != 0);
  }
  puVar2 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &DAT_006170d4;
  puStack_28 = (undefined1 *)0x6170cc;
  FUN_004043ac(puVar4,uStack_2c,puVar2);
  return;
}

