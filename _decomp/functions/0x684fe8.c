// rea decompile_all
// name: FUN_00684fe8
// address: 0x684fe8
// body: available
// range: 0x684fe8-0x685273 inclusive
// range: 0x68527e-0x68529f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x685009 (push 0x6852c2 followed by fs-segment stack chaining); handler 0x6852c2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x68502b (push 0x6852a0 followed by fs-segment stack chaining); handler 0x6852a0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x685039 (push 0x685274 followed by fs-segment stack chaining); handler 0x685274 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00684fe8(int param_1)

{
  int *piVar1;
  undefined1 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  iVar5 = 4;
  do {
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_24 = &LAB_006852c2;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  puStack_2c = (undefined1 *)0x685020;
  FUN_00496674(*(undefined4 *)(*(int *)(param_1 + 0x368) + 0x22c));
  puStack_30 = &LAB_006852a0;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_3c = &LAB_00685274;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(**(int **)(param_1 + 0x368) + 0xd8))();
  (**(code **)(**(int **)(param_1 + 0x36c) + 0xd8))();
  iVar5 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00787630 + 4));
  if (-1 < iVar5 + -1) {
    iVar6 = 0;
    do {
      if (0 < *(int *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 100)) {
        FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0);
        iVar3 = *(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4);
        if (*(int *)(iVar3 + 0x14) <= *(int *)(*(int *)PTR_DAT_0078692c + 100)) {
          piVar1 = *(int **)(*(int *)(param_1 + 0x36c) + 0x23c);
          (**(code **)(*piVar1 + 0x3c))
                    (piVar1,*(undefined4 *)(iVar3 + 0x10),
                     *(undefined4 *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4));
          iVar3 = FUN_004964f8(*(undefined4 *)(*(int *)(param_1 + 0x368) + 0x22c));
          FUN_00495f98(iVar3,*(undefined4 *)
                              (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x10))
          ;
          FUN_00496048(iVar3,*(undefined4 *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4));
          iVar4 = FUN_007003e0(*(undefined4 *)PTR_DAT_0078692c,
                               **(undefined4 **)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4)
                              );
          FUN_0040d0a8(*(undefined4 *)
                        (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x14),
                       (int)register0x00000010 + -0x18);
          (**(code **)(**(int **)(iVar3 + 8) + 0x38))(*(int **)(iVar3 + 8),unaff_ESI);
          if (iVar4 == 0) {
            (**(code **)(**(int **)(iVar3 + 8) + 0x38))(*(int **)(iVar3 + 8),&DAT_006852d8);
          }
          else {
            FUN_0040d0a8(*(undefined4 *)(iVar4 + 4),(int)register0x00000010 + -0x1c);
            (**(code **)(**(int **)(iVar3 + 8) + 0x38))(*(int **)(iVar3 + 8),unaff_EDI);
          }
          iVar4 = *(int *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x134);
          if (iVar4 < 1) {
            FUN_004055e8(&local_28,&DAT_006852e4,
                         *(undefined4 *)
                          (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x148));
            (**(code **)(**(int **)(iVar3 + 8) + 0x38))(*(int **)(iVar3 + 8),local_28);
          }
          else {
            iVar4 = FUN_00708768(*(undefined4 *)PTR_DAT_0078692c,iVar4);
            if (iVar4 == 0) {
              FUN_004055e8(&local_24,&DAT_006852e4,
                           *(undefined4 *)
                            (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x148));
              (**(code **)(**(int **)(iVar3 + 8) + 0x38))(*(int **)(iVar3 + 8),local_24);
            }
            else {
              FUN_004055e8(&local_20,*(undefined4 *)(iVar4 + 4),
                           *(undefined4 *)
                            (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x148));
              (**(code **)(**(int **)(iVar3 + 8) + 0x38))(*(int **)(iVar3 + 8),local_20);
            }
          }
        }
      }
      iVar6 = iVar6 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  FUN_00582a1c(*(undefined4 *)(param_1 + 0x368));
  puVar2 = puStack_2c;
  *in_FS_OFFSET = uStack_40;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_006852a7;
  puStack_30 = (undefined1 *)0x68529f;
  FUN_00496850(*(undefined4 *)(*(int *)(param_1 + 0x368) + 0x22c),uStack_34,puVar2);
  return;
}

