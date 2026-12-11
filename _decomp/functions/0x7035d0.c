// rea decompile_all
// name: FUN_007035d0
// address: 0x7035d0
// body: available
// range: 0x7035d0-0x7037a3 inclusive
// range: 0x7037ae-0x7037b7 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7035e9 (push 0x7037a4 followed by fs-segment stack chaining); handler 0x7037a4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_007035d0(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  char cVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  undefined4 uStack_10;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_28 = &LAB_007037a4;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  local_14 = 0;
  uStack_10 = 0;
  iVar5 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00787630 + 8));
  if (-1 < iVar5 + -1) {
    iVar7 = 0;
    do {
      puVar1 = *(undefined4 **)(*(int *)(*(int *)PTR_DAT_00787630 + 8) + iVar7 * 4);
      if ((*(char *)((int)puVar1 + 0x45) != '\0') && (*(char *)(puVar1 + 0x19) != '\0')) {
        cVar4 = FUN_00719e84(*(undefined4 *)(in_stack_00000004 + -4),*puVar1);
        if (cVar4 == '\0') {
          iVar2 = *(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 8) + iVar7 * 4);
          if (((((*(char *)(iVar2 + 0x44) == '\0') &&
                (*(int *)(iVar2 + 8) <= *(int *)(*(int *)(in_stack_00000004 + -4) + 100))) &&
               (*(int *)(iVar2 + 0x3c) <= **(int **)(*(int *)(in_stack_00000004 + -4) + 0x118))) &&
              ((*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 8) + iVar7 * 4) + 0x46) ==
                '\0' || ((cVar4 = FUN_00724158(*(undefined4 *)(in_stack_00000004 + -4)),
                         cVar4 != '\0' && (1 < *(int *)(*(int *)(in_stack_00000004 + -4) + 0x158))))
               ))) && (iVar2 = *(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 8) + iVar7 * 4),
                      (double)CONCAT44(uStack_10,local_14) < *(double *)(iVar2 + 0x48))) {
            iVar3 = *(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 8) + iVar7 * 4);
            local_14 = *(undefined4 *)(iVar3 + 0x48);
            uStack_10 = *(undefined4 *)(iVar3 + 0x4c);
            local_8 = iVar2;
          }
        }
        else {
          puVar1 = *(undefined4 **)(*(int *)(*(int *)PTR_DAT_00787630 + 8) + iVar7 * 4);
          if (((double)CONCAT44(uStack_10,local_14) < *(double *)(puVar1 + 0x14)) &&
             (cVar4 = FUN_00703368(*puVar1), cVar4 == '\0')) {
            local_8 = *(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 8) + iVar7 * 4);
            local_14 = *(undefined4 *)(local_8 + 0x50);
            uStack_10 = *(undefined4 *)(local_8 + 0x54);
          }
        }
      }
      iVar7 = iVar7 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  uVar6 = (*(int *)(in_stack_00000004 + -8) / *(int *)(local_8 + 0x38)) * *(int *)(local_8 + 0x24);
  iVar7 = (int)uVar6 >> 0x1f;
  iVar5 = *(int *)(*(int *)(in_stack_00000004 + -4) + 0x44);
  if (iVar7 == iVar5) {
    if (uVar6 <= *(uint *)(*(int *)(in_stack_00000004 + -4) + 0x40)) goto LAB_0070379a;
  }
  else if (iVar7 <= iVar5) goto LAB_0070379a;
  local_8 = FUN_00703458();
LAB_0070379a:
  *in_FS_OFFSET = uStack_2c;
  return local_8;
}

