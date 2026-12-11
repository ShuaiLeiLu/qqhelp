// rea decompile_all
// name: FUN_006926fc
// address: 0x6926fc
// body: available
// range: 0x6926fc-0x692a7b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69271e (push 0x692ac3 followed by fs-segment stack chaining); handler 0x692ac3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69272c (push 0x692a8d followed by fs-segment stack chaining); handler 0x692a8d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69274e (push 0x692a7c followed by fs-segment stack chaining); handler 0x692a7c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006926fc(int param_1)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar6;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  local_1c = 0;
  local_18 = 0;
  local_14 = 0;
  puStack_30 = &LAB_00692ac3;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_3c = &LAB_00692a8d;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  puStack_44 = (undefined1 *)0x692743;
  local_8 = param_1;
  FUN_00496674(*(undefined4 *)(*(int *)(param_1 + 0x304) + 0x22c));
  puStack_48 = &LAB_00692a7c;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  puStack_44 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(**(int **)(local_8 + 0x304) + 0xd8))();
  iVar4 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00786c48 + 0xfc));
  if (-1 < iVar4 + -1) {
    iVar5 = 0;
    local_10 = iVar4;
    do {
      FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0);
      (**(code **)(**(int **)(local_8 + 0x304) + 0xd4))
                (*(int **)(local_8 + 0x304),0,
                 *(int *)(*(int *)PTR_DAT_00786c48 + 0xfc) + iVar5 * 0x18);
      local_c = FUN_00698d4c(*(undefined4 *)PTR_DAT_007871f4,
                             *(undefined4 *)
                              (*(int *)(*(int *)PTR_DAT_00786c48 + 0xfc) + iVar5 * 0x18));
      iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x304) + 0x22c),iVar5);
      (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),*(undefined4 *)(local_c + 8))
      ;
      iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x304) + 0x22c),iVar5);
      (**(code **)(**(int **)(iVar4 + 8) + 0x38))
                (*(int **)(iVar4 + 8),*(undefined4 *)(local_c + 0x2c));
      cVar3 = FUN_00698f2c(*(undefined4 *)PTR_DAT_007871f4,
                           *(undefined4 *)(*(int *)(*(int *)PTR_DAT_00786c48 + 0xfc) + iVar5 * 0x18)
                          );
      if ((cVar3 == '\0') &&
         (*(char *)(*(int *)(*(int *)PTR_DAT_00786c48 + 0xfc) + 0x10 + iVar5 * 0x18) == '\0')) {
        iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x304) + 0x22c),iVar5);
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),0);
      }
      else {
        iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x304) + 0x22c),iVar5);
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),&DAT_00692adc);
      }
      cVar3 = FUN_00698dc0(*(undefined4 *)PTR_DAT_007871f4,
                           *(undefined4 *)(*(int *)(*(int *)PTR_DAT_00786c48 + 0xfc) + iVar5 * 0x18)
                          );
      uVar6 = cVar3 == '\0';
      if ((bool)uVar6) {
        iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x304) + 0x22c),iVar5);
        uVar6 = 1;
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))();
      }
      else {
        iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x304) + 0x22c),iVar5);
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),&DAT_00692adc);
      }
      FUN_004056e8(*(undefined4 *)(local_c + 0x80),&DAT_00692ae8);
      if ((bool)uVar6) {
        iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x304) + 0x22c),iVar5);
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),0);
      }
      else {
        iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x304) + 0x22c),iVar5);
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),&DAT_00692adc);
      }
      FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_00786c48 + 0xfc) + 8 + iVar5 * 0x18),
                   &local_14);
      uVar2 = local_14;
      iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x304) + 0x22c),iVar5);
      (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),uVar2);
      FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_00786c48 + 0xfc) + 4 + iVar5 * 0x18),
                   &local_18);
      uVar2 = local_18;
      iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x304) + 0x22c),iVar5);
      (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),uVar2);
      FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_00786c48 + 0xfc) + 0x14 + iVar5 * 0x18),
                   &local_1c);
      uVar2 = local_1c;
      iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x304) + 0x22c),iVar5);
      (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),uVar2);
      iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x304) + 0x22c),iVar5);
      (**(code **)(**(int **)(iVar4 + 8) + 0x38))
                (*(int **)(iVar4 + 8),
                 *(undefined4 *)(*(int *)(*(int *)PTR_DAT_00786c48 + 0xfc) + 0xc + iVar5 * 0x18));
      iVar5 = iVar5 + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  FUN_006e60a0(PTR_DAT_006cc700,*(undefined4 *)(local_8 + 0x304),0);
  puVar1 = puStack_44;
  *in_FS_OFFSET = uStack_4c;
  puStack_44 = &LAB_00692a83;
  puStack_48 = (undefined1 *)0x692a7b;
  FUN_00496850(*(undefined4 *)(*(int *)(local_8 + 0x304) + 0x22c),uStack_4c,puVar1);
  return;
}

