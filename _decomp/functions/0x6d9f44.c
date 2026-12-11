// rea decompile_all
// name: FUN_006d9f44
// address: 0x6d9f44
// body: available
// range: 0x6d9f44-0x6da033 inclusive
// range: 0x6da03e-0x6da065 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6d9f5d (push 0x6da066 followed by fs-segment stack chaining); handler 0x6da066 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6d9f6b (push 0x6da034 followed by fs-segment stack chaining); handler 0x6da034 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006d9f44(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  undefined4 uVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  puStack_28 = &LAB_006da066;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_34 = &LAB_006da034;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  puVar2 = (undefined1 *)((int)register0x00000010 + -4);
  if (DAT_0078dad8 == 0) {
    DAT_0078dad8 = FUN_0040437c(PTR_PTR_00426744,1);
    puVar1 = puStack_30;
    puVar2 = puStack_24;
  }
  puStack_24 = puVar2;
  puStack_30 = puVar1;
  uVar3 = FUN_0058f038(param_2);
  piVar4 = (int *)FUN_00589780(uVar3,s_dogsParames_006da07c);
  iVar5 = (**(code **)(*piVar4 + 0x34))();
  if (-1 < iVar5 + -1) {
    iVar6 = 0;
    do {
      uVar3 = FUN_0058f038(param_2);
      piVar4 = (int *)FUN_00589780(uVar3,s_dogsParames_006da07c);
      uVar3 = (**(code **)(*piVar4 + 0x38))(piVar4,iVar6);
      uVar3 = FUN_00589434(uVar3,&DAT_006da090);
      FUN_00589674(uVar3,&local_10);
      FUN_00405564(&local_c,local_10);
      uVar3 = FUN_0058f038(param_2);
      piVar4 = (int *)FUN_00589780(uVar3,s_dogsParames_006da07c);
      uVar3 = (**(code **)(*piVar4 + 0x38))(piVar4,iVar6);
      uVar3 = FUN_00589434(uVar3,&DAT_006da09c);
      FUN_00589674(uVar3,&local_14);
      FUN_00405564(&local_8,local_14);
      FUN_0042afa4(DAT_0078dad8,local_c,local_8);
      iVar6 = iVar6 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  puVar1 = puStack_24;
  *in_FS_OFFSET = uStack_38;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_006da06d;
  puStack_28 = (undefined1 *)0x6da058;
  FUN_00405a00(&local_14,2,puVar1);
  puStack_28 = (undefined1 *)0x6da065;
  FUN_00405300(&local_c,2);
  return;
}

