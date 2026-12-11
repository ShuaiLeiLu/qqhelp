// rea decompile_all
// name: FUN_00693a7c
// address: 0x693a7c
// body: available
// range: 0x693a7c-0x693c0f inclusive
// range: 0x693c3e-0x693d00 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x693a9e (push 0x693d23 followed by fs-segment stack chaining); handler 0x693d23 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x693ac0 (push 0x693d01 followed by fs-segment stack chaining); handler 0x693d01 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x693bc6 (push 0x693c10 followed by fs-segment stack chaining); handler 0x693c10 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00693a7c(int param_1)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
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
  local_1c = 0;
  local_18 = 0;
  local_14 = 0;
  puStack_30 = &LAB_00693d23;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_38 = (undefined1 *)0x693ab5;
  local_8 = param_1;
  FUN_00496674(*(undefined4 *)(*(int *)(param_1 + 0x2f8) + 0x22c));
  puStack_3c = &LAB_00693d01;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  puStack_44 = (undefined1 *)0x693ad4;
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(**(int **)(local_8 + 0x2f8) + 0xd8))();
  puStack_44 = (undefined1 *)0x693ae6;
  iVar3 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00786c48 + 0x100));
  if (-1 < iVar3 + -1) {
    local_c = 0;
    local_10 = iVar3;
    do {
      puStack_44 = (undefined1 *)0x693b06;
      FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0);
      iVar3 = local_c;
      puStack_44 = (undefined1 *)0x693b2f;
      (**(code **)(**(int **)(local_8 + 0x2f8) + 0xd4))
                (*(int **)(local_8 + 0x2f8),0,
                 *(int *)(*(int *)PTR_DAT_00786c48 + 0x100) + local_c * 0x18);
      puStack_44 = (undefined1 *)0x693b46;
      iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x2f8) + 0x22c),local_c);
      puStack_44 = (undefined1 *)0x693b60;
      (**(code **)(**(int **)(iVar4 + 8) + 0x38))
                (*(int **)(iVar4 + 8),
                 *(undefined4 *)(*(int *)(*(int *)PTR_DAT_00786c48 + 0x100) + 4 + iVar3 * 0x18));
      if (*(char *)(*(int *)(*(int *)PTR_DAT_00786c48 + 0x100) + 0x10 + iVar3 * 0x18) == '\0') {
        puStack_44 = (undefined1 *)0x693bb1;
        iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x2f8) + 0x22c),local_c);
        puStack_44 = (undefined1 *)0x693bbb;
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),0);
      }
      else {
        puStack_44 = (undefined1 *)0x693b8b;
        iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x2f8) + 0x22c),local_c);
        puStack_44 = (undefined1 *)0x693b98;
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),&DAT_00693d3c);
      }
      puStack_48 = &LAB_00693c10;
      uStack_4c = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_4c;
      puStack_44 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_00786c48 + 0x100) + 0xc + iVar3 * 0x18),
                   &local_14);
      uVar2 = local_14;
      iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x2f8) + 0x22c),local_c);
      (**(code **)(**(int **)(iVar3 + 8) + 0x38))(*(int **)(iVar3 + 8),uVar2);
      iVar3 = local_c;
      puVar1 = puStack_44;
      *in_FS_OFFSET = uStack_4c;
      puStack_44 = (undefined1 *)0x693c5d;
      FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_00786c48 + 0x100) + 8 + local_c * 0x18),
                   &local_18,puVar1);
      puStack_44 = (undefined1 *)local_18;
      puStack_48 = (undefined1 *)0x693c78;
      iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x2f8) + 0x22c),local_c);
      puVar1 = puStack_44;
      puStack_44 = (undefined1 *)0x693c81;
      (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),puVar1);
      puStack_44 = (undefined1 *)0x693c9a;
      FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_00786c48 + 0x100) + 0x14 + iVar3 * 0x18)
                   ,&local_1c);
      puStack_44 = (undefined1 *)local_1c;
      puStack_48 = (undefined1 *)0x693cb5;
      iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x2f8) + 0x22c),local_c);
      puVar1 = puStack_44;
      puStack_44 = (undefined1 *)0x693cbe;
      (**(code **)(**(int **)(iVar3 + 8) + 0x38))(*(int **)(iVar3 + 8),puVar1);
      local_c = local_c + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  puStack_44 = (undefined1 *)0x693cdf;
  FUN_006e60a0(PTR_DAT_006cc700,*(undefined4 *)(local_8 + 0x2f8),0);
  puVar1 = puStack_38;
  *in_FS_OFFSET = uStack_40;
  puStack_38 = &LAB_00693d08;
  puStack_3c = (undefined1 *)0x693d00;
  FUN_00496850(*(undefined4 *)(*(int *)(local_8 + 0x2f8) + 0x22c),uStack_40,puVar1);
  return;
}

