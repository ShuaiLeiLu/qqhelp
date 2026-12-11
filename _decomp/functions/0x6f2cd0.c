// rea decompile_all
// name: FUN_006f2cd0
// address: 0x6f2cd0
// body: available
// range: 0x6f2cd0-0x6f2e41 inclusive
// range: 0x6f2e4c-0x6f2e61 inclusive
// range: 0x6f2e6c-0x6f2e72 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f2ce7 (push 0x6f2e62 followed by fs-segment stack chaining); handler 0x6f2e62 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f2d17 (push 0x6f2e42 followed by fs-segment stack chaining); handler 0x6f2e42 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006f2cd0(int param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int local_10;
  int local_c;
  undefined1 local_8 [4];
  
  puStack_20 = local_8 + 4;
  puStack_24 = &LAB_006f2e62;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  puStack_2c = (undefined1 *)0x6f2cf8;
  local_10 = FUN_00406858(*(undefined4 *)(param_1 + 0xc0));
  if (-1 < local_10 + -1) {
    local_c = 0;
    do {
      puStack_30 = &LAB_006f2e42;
      uStack_34 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_34;
      puStack_2c = local_8 + 4;
      iVar3 = FUN_006cc9f0(PTR_DAT_006cc700);
      iVar1 = *(int *)(*(int *)(*(int *)(param_1 + 0xc0) + 0xc + local_c * 0x40) + 0x14);
      FUN_006cee98(PTR_DAT_006cc754);
      iVar4 = FUN_006cc9f0(PTR_DAT_006cc700);
      iVar5 = 0;
      do {
        uVar2 = *(uint *)(*(int *)(*(int *)(param_1 + 0xc0) + 0xc + local_c * 0x40) + 0xc +
                         iVar5 * 4);
        if ((int)uVar2 < 0) {
          if (0 < (int)uVar2 >> 0x1f) break;
        }
        else if ((uint)(iVar4 - (iVar3 - iVar1)) < uVar2) break;
        iVar5 = iVar5 + 1;
      } while (iVar5 < 3);
      *(int *)(*(int *)(param_1 + 0xc0) + 0x30 + local_c * 0x40) = iVar5;
      if (*(int *)(*(int *)(param_1 + 0xc0) + 8 + local_c * 0x40) - 1U < 3) {
        if (*(int *)(*(int *)(param_1 + 0xc0) + 0x30 + local_c * 0x40) == 3) {
          *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x34 + local_c * 0x40) = 0;
        }
        else {
          *(bool *)(*(int *)(param_1 + 0xc0) + 0x34 + local_c * 0x40) =
               *(int *)(*(int *)(param_1 + 0xc0) + 0x30 + local_c * 0x40) + 1 ==
               *(int *)(*(int *)(param_1 + 0xc0) + 8 + local_c * 0x40);
        }
      }
      else {
        *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x34 + local_c * 0x40) = 0;
      }
      *in_FS_OFFSET = uStack_34;
      local_c = local_c + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  *in_FS_OFFSET = local_28;
  return;
}

