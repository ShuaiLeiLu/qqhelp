// rea decompile_all
// name: FUN_006eff24
// address: 0x6eff24
// body: available
// range: 0x6eff24-0x6f0197 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_006eff24(void)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int extraout_EDX;
  int *piVar4;
  int *piVar5;
  int iVar6;
  int in_stack_00000004;
  int local_20;
  int local_10;
  int local_c;
  int local_8;
  
  piVar4 = (int *)(in_stack_00000004 + -8);
  piVar5 = (int *)(in_stack_00000004 + -0xc);
  local_8 = 9;
  local_20 = FUN_00406858(*(undefined4 *)
                           (*(int *)(*(int *)(*piVar4 + 0xa0) + 0xc + *piVar5 * 0x68) + 0x78));
  if (-1 < local_20 + -1) {
    iVar6 = 0;
    do {
      if (((*(int *)(*(int *)(*piVar4 + 0xa0) + 0x14 + *piVar5 * 0x68) == 2) &&
          (*(int *)(*(int *)(*(int *)(*piVar4 + 0xa0) + 0xc + *piVar5 * 0x68) + 0x18) < 2)) ||
         ((*(int *)(*(int *)(*piVar4 + 0xa0) + 0x14 + *piVar5 * 0x68) == 4 &&
          (*(int *)(*(int *)(*(int *)(*piVar4 + 0xa0) + 0xc + *piVar5 * 0x68) + 0x18) < 4)))) {
        local_c = (*(int *)(*(int *)(*(int *)(*(int *)(*piVar4 + 0xa0) + 0xc + *piVar5 * 0x68) +
                                    0x78) + iVar6 * 4) << 2) / 5;
      }
      else {
        iVar2 = *piVar5;
        if ((*(int *)(*(int *)(*piVar4 + 0xa0) + 0x14 + iVar2 * 0x68) == 8) &&
           (*(int *)(*(int *)(*(int *)(*piVar4 + 0xa0) + 0xc + iVar2 * 0x68) + 0x18) < 8)) {
          local_c = *(int *)(*(int *)(*(int *)(*(int *)(*piVar4 + 0xa0) + 0xc + iVar2 * 0x68) + 0x78
                                     ) + iVar6 * 4) * 3;
          if (local_c < 0) {
            local_c = local_c + 3;
          }
          local_c = local_c >> 2;
        }
        else {
          iVar2 = *piVar5;
          if ((*(int *)(*(int *)(*piVar4 + 0xa0) + 0x14 + iVar2 * 0x68) == 0x10) &&
             (*(int *)(*(int *)(*(int *)(*piVar4 + 0xa0) + 0xc + iVar2 * 0x68) + 0x18) < 0x10)) {
            local_c = (*(int *)(*(int *)(*(int *)(*(int *)(*piVar4 + 0xa0) + 0xc + iVar2 * 0x68) +
                                        0x78) + iVar6 * 4) * 0x12) / 0x19;
          }
          else {
            iVar2 = *piVar5;
            if ((*(int *)(*(int *)(*piVar4 + 0xa0) + 0x14 + iVar2 * 0x68) == 0x20) &&
               (*(int *)(*(int *)(*(int *)(*piVar4 + 0xa0) + 0xc + iVar2 * 0x68) + 0x18) < 0x20)) {
              local_c = (*(int *)(*(int *)(*(int *)(*(int *)(*piVar4 + 0xa0) + 0xc + iVar2 * 0x68) +
                                          0x78) + iVar6 * 4) * 0x12) / 0x19;
            }
            else {
              local_c = *(int *)(*(int *)(*(int *)(*(int *)(*piVar4 + 0xa0) + 0xc + iVar2 * 0x68) +
                                         0x78) + iVar6 * 4);
            }
          }
        }
      }
      iVar2 = FUN_00406858(*(undefined4 *)
                            (*(int *)(*(int *)(*piVar4 + 0xa0) + 0xc + *piVar5 * 0x68) + 0x78));
      if (iVar6 < iVar2 + -2) {
        local_10 = local_c;
      }
      else {
        local_10 = local_c % 600;
        if (local_10 < local_c) {
          local_10 = local_c - local_10;
        }
      }
      FUN_006cee98(PTR_DAT_006cc754);
      uVar3 = FUN_006cc9f0(PTR_DAT_006cc700);
      uVar1 = *(uint *)(*(int *)(*piVar4 + 0xa0) + 0x58 + *piVar5 * 0x68);
      if ((double)CONCAT44(extraout_EDX - (uint)(uVar3 < uVar1),uVar3 - uVar1) <= (double)local_10)
      {
        local_8 = iVar6 + 1;
        break;
      }
      iVar6 = iVar6 + 1;
      local_20 = local_20 + -1;
    } while (local_20 != 0);
  }
  if ((1 < *(int *)(*(int *)(*piVar4 + 0xa0) + 0x10 + *piVar5 * 0x68)) && (local_8 < 3)) {
    local_8 = 3;
  }
  return local_8;
}

