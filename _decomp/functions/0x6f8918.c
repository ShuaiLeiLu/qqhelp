// rea decompile_all
// name: FUN_006f8918
// address: 0x6f8918
// body: available
// range: 0x6f8918-0x6f8aff inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_006f8918(void)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int extraout_EDX;
  int iVar5;
  int in_stack_00000004;
  int local_18;
  int local_8;
  
  local_8 = 9;
  local_18 = FUN_00406858(*(undefined4 *)
                           (*(int *)(*(int *)(*(int *)(in_stack_00000004 + -8) + 0xa4) + 0xc +
                                    *(int *)(in_stack_00000004 + -0xc) * 0x68) + 0x78));
  if (-1 < local_18 + -1) {
    iVar5 = 0;
    do {
      iVar2 = *(int *)(in_stack_00000004 + -0xc);
      if ((*(int *)(*(int *)(*(int *)(in_stack_00000004 + -8) + 0xa4) + 0x14 + iVar2 * 0x68) == 2)
         && (*(char *)(*(int *)(*(int *)(*(int *)(in_stack_00000004 + -8) + 0xa4) + 0xc +
                               iVar2 * 0x68) + 0x25) == '\0')) {
        iVar2 = (*(int *)(*(int *)(*(int *)(*(int *)(*(int *)(in_stack_00000004 + -8) + 0xa4) + 0xc
                                           + iVar2 * 0x68) + 0x78) + iVar5 * 4) * 9) / 10;
      }
      else {
        iVar2 = *(int *)(in_stack_00000004 + -0xc);
        if ((*(int *)(*(int *)(*(int *)(in_stack_00000004 + -8) + 0xa4) + 0x14 + iVar2 * 0x68) == 4)
           && (*(char *)(*(int *)(*(int *)(*(int *)(in_stack_00000004 + -8) + 0xa4) + 0xc +
                                 iVar2 * 0x68) + 0x25) == '\0')) {
          iVar2 = (*(int *)(*(int *)(*(int *)(*(int *)(*(int *)(in_stack_00000004 + -8) + 0xa4) +
                                              0xc + iVar2 * 0x68) + 0x78) + iVar5 * 4) << 3) / 10;
        }
        else {
          iVar2 = *(int *)(*(int *)(*(int *)(*(int *)(*(int *)(in_stack_00000004 + -8) + 0xa4) + 0xc
                                            + iVar2 * 0x68) + 0x78) + iVar5 * 4);
        }
      }
      iVar3 = FUN_00406858(*(undefined4 *)
                            (*(int *)(*(int *)(*(int *)(in_stack_00000004 + -8) + 0xa4) + 0xc +
                                     *(int *)(in_stack_00000004 + -0xc) * 0x68) + 0x78));
      if (iVar5 < iVar3 + -2) {
        iVar3 = iVar2;
      }
      else {
        iVar3 = iVar2 % 600;
        if (iVar3 < iVar2) {
          iVar3 = iVar2 - iVar3;
        }
      }
      FUN_006cee98(PTR_DAT_006cc754);
      uVar4 = FUN_006cc9f0(PTR_DAT_006cc700);
      uVar1 = *(uint *)(*(int *)(*(int *)(in_stack_00000004 + -8) + 0xa4) + 0x58 +
                       *(int *)(in_stack_00000004 + -0xc) * 0x68);
      if ((double)CONCAT44(extraout_EDX - (uint)(uVar4 < uVar1),uVar4 - uVar1) <= (double)iVar3) {
        local_8 = iVar5 + 1;
        break;
      }
      iVar5 = iVar5 + 1;
      local_18 = local_18 + -1;
    } while (local_18 != 0);
  }
  if ((1 < *(int *)(*(int *)(*(int *)(in_stack_00000004 + -8) + 0xa4) + 0x10 +
                   *(int *)(in_stack_00000004 + -0xc) * 0x68)) && (local_8 < 3)) {
    local_8 = 3;
  }
  return local_8;
}

