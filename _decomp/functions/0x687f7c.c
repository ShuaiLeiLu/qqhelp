// rea decompile_all
// name: FUN_00687f7c
// address: 0x687f7c
// body: available
// range: 0x687f7c-0x688139 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x687f97 (push 0x688170 followed by fs-segment stack chaining); handler 0x688170 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x687fa5 (push 0x68814b followed by fs-segment stack chaining); handler 0x68814b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x687fc7 (push 0x68813a followed by fs-segment stack chaining); handler 0x68813a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00687f7c(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  puStack_2c = &LAB_00688170;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_38 = &LAB_0068814b;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  puStack_40 = (undefined1 *)0x687fbc;
  local_8 = param_1;
  FUN_00496674(*(undefined4 *)(*(int *)(param_1 + 800) + 0x22c));
  puStack_44 = &LAB_0068813a;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(**(int **)(local_8 + 800) + 0xd8))();
  iVar2 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x644));
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    local_c = iVar2;
    do {
      FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0);
      iVar2 = FUN_004964f8(*(undefined4 *)(*(int *)(local_8 + 800) + 0x22c));
      FUN_00496048(iVar2,*(int *)(*(int *)PTR_DAT_0078692c + 0x644) + iVar3 * 0xc);
      FUN_00495f98(iVar2,0);
      (**(code **)(**(int **)(iVar2 + 8) + 0x38))
                (*(int **)(iVar2 + 8),
                 *(undefined4 *)
                  (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x644) + iVar3 * 0xc) + 4));
      FUN_0040d0a8(*(undefined4 *)
                    (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x644) + iVar3 * 0xc) + 8),
                   &local_10);
      (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),local_10);
      if (*(char *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x644) + 4 + iVar3 * 0xc) == '\0') {
        (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),0);
      }
      else {
        (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),&DAT_00688188);
      }
      FUN_0040d0a8(*(undefined4 *)
                    (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x644) + iVar3 * 0xc) + 0x20),
                   &local_14);
      (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),local_14);
      FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x644) + 8 + iVar3 * 0xc),
                   &local_18);
      (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),local_18);
      iVar3 = iVar3 + 1;
      local_c = local_c + -1;
    } while (local_c != 0);
  }
  FUN_006e60a0(PTR_DAT_006cc700,*(undefined4 *)(local_8 + 800),0);
  puVar1 = puStack_40;
  *in_FS_OFFSET = uStack_48;
  puStack_40 = &LAB_00688141;
  puStack_44 = (undefined1 *)0x688139;
  FUN_00496850(*(undefined4 *)(*(int *)(local_8 + 800) + 0x22c),uStack_48,puVar1);
  return;
}

