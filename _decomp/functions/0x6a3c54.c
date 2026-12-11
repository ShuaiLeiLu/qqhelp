// rea decompile_all
// name: FUN_006a3c54
// address: 0x6a3c54
// body: available
// range: 0x6a3c54-0x6a3d17 inclusive
// range: 0x6a3d22-0x6a3d28 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a3c6e (push 0x6a3d18 followed by fs-segment stack chaining); handler 0x6a3d18 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006a3c54(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int *piVar10;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined1 auStack_24 [12];
  int local_c;
  
  piVar10 = (int *)(in_stack_00000004 + -8);
  uVar1 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStack_24;
  if (-1 < *(int *)(in_stack_00000004 + -4) + -2) {
    local_c = *(int *)(in_stack_00000004 + -4) + -1;
    iVar7 = 0;
    do {
      iVar8 = *(int *)(in_stack_00000004 + -4) + -1;
      if (iVar7 <= iVar8) {
        iVar9 = (iVar8 - iVar7) + 1;
        iVar8 = iVar7;
        do {
          iVar2 = *(int *)(*(int *)(*piVar10 + 0xf4) + iVar7 * 4);
          iVar3 = *(int *)(iVar2 + 0x5c);
          iVar4 = *(int *)(*(int *)(*piVar10 + 0xf4) + iVar8 * 4);
          iVar5 = *(int *)(iVar4 + 0x5c);
          if (iVar5 == iVar3) {
            if (*(uint *)(iVar2 + 0x58) < *(uint *)(iVar4 + 0x58)) {
LAB_006a3ccd:
              uVar6 = *(undefined4 *)(*(int *)(*piVar10 + 0xf4) + iVar7 * 4);
              *(undefined4 *)(*(int *)(*piVar10 + 0xf4) + iVar7 * 4) =
                   *(undefined4 *)(*(int *)(*piVar10 + 0xf4) + iVar8 * 4);
              *(undefined4 *)(*(int *)(*piVar10 + 0xf4) + iVar8 * 4) = uVar6;
            }
          }
          else if (iVar3 < iVar5) goto LAB_006a3ccd;
          iVar8 = iVar8 + 1;
          iVar9 = iVar9 + -1;
        } while (iVar9 != 0);
      }
      iVar7 = iVar7 + 1;
      local_c = local_c + -1;
    } while (local_c != 0);
  }
  *in_FS_OFFSET = uVar1;
  return;
}

