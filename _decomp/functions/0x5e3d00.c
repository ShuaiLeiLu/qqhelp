// rea decompile_all
// name: FUN_005e3d00
// address: 0x5e3d00
// body: available
// range: 0x5e3d00-0x5e3eb7 inclusive
// range: 0x5e3ee1-0x5e3efb inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e3d1d (push 0x5e3efc followed by fs-segment stack chaining); handler 0x5e3efc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e3dc2 (push 0x5e3eb8 followed by fs-segment stack chaining); handler 0x5e3eb8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005e3d00(int param_1,int param_2)

{
  int *piVar1;
  undefined1 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined *puVar6;
  char *pcVar7;
  undefined4 uVar8;
  undefined *puVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 uStack_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  uStack_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  puStack_2c = &LAB_005e3efc;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_34 = (undefined1 *)0x5e3d2b;
  local_8 = param_1;
  (**(code **)(**(int **)(param_1 + 0xc) + 0x14))();
  iVar3 = *(int *)(local_8 + 8);
  piVar1 = *(int **)(iVar3 + 0xc0);
  if (piVar1 != (int *)0x0) {
    puStack_34 = (undefined1 *)0x5e3d4e;
    (**(code **)(*piVar1 + 0x24))
              (piVar1,*(undefined4 *)(iVar3 + 0xd0),*(undefined4 *)(iVar3 + 0xcc));
  }
  puStack_34 = (undefined1 *)0x5e3d59;
  (**(code **)(**(int **)(local_8 + 8) + 0x10))();
  puStack_34 = (undefined1 *)0x5e3d73;
  FUN_005caba0(*(undefined4 *)(*(int *)(local_8 + 4) + 0x144),
               *(undefined4 *)(*(int *)(local_8 + 8) + 0xc));
  if (param_2 != 0) {
    puStack_34 = (undefined1 *)0x5e3d8a;
    FUN_005e0e28(*(undefined4 *)(local_8 + 4),param_2,*(undefined4 *)(local_8 + 8));
  }
  puStack_34 = (undefined1 *)0x5e3d9b;
  uVar2 = FUN_005aa0a8(*(undefined4 *)(*(int *)(local_8 + 4) + 0x90));
  uStack_c = CONCAT13(uVar2,(undefined3)uStack_c) ^ 0x1000000;
  if (uStack_c._3_1_ != '\0') {
    puStack_34 = (undefined1 *)0x5e3db7;
    FUN_005aa194(*(undefined4 *)(*(int *)(local_8 + 4) + 0x90));
  }
  puStack_38 = &LAB_005e3eb8;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  uVar11 = 0;
  uVar10 = *(undefined4 *)(*(int *)(local_8 + 8) + 0xd0);
  puVar9 = &DAT_005e3f14;
  uVar8 = *(undefined4 *)(*(int *)(local_8 + 8) + 0xcc);
  pcVar7 = s_HTTP__005e3f20;
  iVar3 = *(int *)(local_8 + 4);
  puVar6 = (&PTR_DAT_007826f0)[*(byte *)(iVar3 + 300)];
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0040565c(&local_10,5);
  piVar1 = *(int **)(iVar3 + 0x90);
  (**(code **)(*piVar1 + 0x94))(piVar1,local_10,0,puVar6,pcVar7,uVar8,puVar9,uVar10);
  iVar3 = (**(code **)(**(int **)(*(int *)(local_8 + 8) + 0xc) + 0x14))();
  if (-1 < iVar3 + -1) {
    iVar5 = 0;
    do {
      piVar1 = *(int **)(*(int *)(local_8 + 8) + 0xc);
      (**(code **)(*piVar1 + 0xc))(piVar1,iVar5,&local_14);
      iVar4 = FUN_0040559c(local_14);
      if (0 < iVar4) {
        piVar1 = *(int **)(*(int *)(local_8 + 8) + 0xc);
        (**(code **)(*piVar1 + 0xc))(piVar1,iVar5,&local_18,0);
        piVar1 = *(int **)(*(int *)(local_8 + 4) + 0x90);
        (**(code **)(*piVar1 + 0x94))(piVar1,local_18,0);
      }
      iVar5 = iVar5 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  FUN_005a9068(*(undefined4 *)(*(int *)(local_8 + 4) + 0x90),0);
  if (uStack_c._3_1_ != '\0') {
    (**(code **)(**(int **)(*(int *)(local_8 + 4) + 0x90) + 200))();
  }
  *in_FS_OFFSET = puVar6;
  *in_FS_OFFSET = puVar9;
  FUN_00405300(&local_18,3,uVar11,&LAB_005e3f03);
  return;
}

