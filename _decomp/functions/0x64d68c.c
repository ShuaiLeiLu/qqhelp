// rea decompile_all
// name: FUN_0064d68c
// address: 0x64d68c
// body: available
// range: 0x64d68c-0x64d79e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64d6a9 (push 0x64d79f followed by fs-segment stack chaining); handler 0x64d79f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0064d68c(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  bool bVar6;
  undefined4 *puVar7;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  int local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 uStack_8;
  
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  uStack_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  uStack_18 = 0;
  uStack_1c = 0;
  uStack_20 = 0;
  local_24 = 0;
  puStack_38 = &LAB_0064d79f;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  iVar5 = *(int *)(*(int *)(*(int *)(param_1 + 0x1d8) + 0x24) + 8);
  bVar6 = iVar5 == 1;
  if (-1 < iVar5 + -1) {
    iVar4 = 0;
    puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
    do {
      iVar2 = FUN_006525fc(param_1);
      if (iVar4 < iVar2) {
        local_c = FUN_006525e4(param_1,iVar4);
      }
      else {
        local_c = FUN_00428d5c(*(undefined4 *)(*(int *)(param_1 + 0x1d8) + 0x24),iVar4);
      }
      puVar7 = &local_10;
      piVar3 = (int *)FUN_00428d5c(*(undefined4 *)(*(int *)(param_1 + 0x1d8) + 0x24),iVar4);
      (**(code **)(*piVar3 + 100))(piVar3,&local_24,*piVar3,puVar7);
      FUN_006479d0(local_c,&local_24,0);
      if (local_14 == 0) {
        FUN_00405374(&local_14,local_10);
      }
      else {
        FUN_0040565c(&local_14,3);
      }
      iVar4 = iVar4 + 1;
      iVar5 = iVar5 + -1;
      bVar6 = iVar5 == 0;
    } while (!bVar6);
  }
  FUN_004056e8(*(undefined4 *)(param_1 + 0x1b0),local_14);
  uStack_8 = CONCAT13(!bVar6,(undefined3)uStack_8);
  if (!bVar6) {
    FUN_00405330(param_1 + 0x1b0,local_14);
    FUN_0064f894(param_1,local_14);
  }
  puVar1 = puStack_34;
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_0064d7a6;
  puStack_38 = (undefined1 *)0x64d791;
  FUN_0041b448(&local_24,uStack_3c,puVar1);
  puStack_38 = (undefined1 *)0x64d79e;
  FUN_00405300(&local_14,2);
  return;
}

