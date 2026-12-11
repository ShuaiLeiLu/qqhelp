// rea decompile_all
// name: FUN_0075ef60
// address: 0x75ef60
// body: available
// range: 0x75ef60-0x75f13a inclusive
// range: 0x75f145-0x75f15a inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x75ef80 (push 0x75f15b followed by fs-segment stack chaining); handler 0x75f15b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x75ef8e (push 0x75f13b followed by fs-segment stack chaining); handler 0x75f13b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0075ef60(int param_1,int param_2,int param_3)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined3 uVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  int local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  puStack_20 = &LAB_0075f15b;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_2c = &LAB_0075f13b;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  local_8 = param_1;
  iVar2 = FUN_00408b74(0xff,0xff,0xff);
  iVar3 = *(int *)(*(int *)(*(int *)(param_2 + 0x210) + 0xc) + 0x18);
  if (-1 < iVar3 && iVar3 == iVar2) {
    FUN_00435d60(*(undefined4 *)(*(int *)(param_2 + 0x210) + 0xc),*(undefined4 *)(local_8 + 0x800));
  }
  if (((*(int *)(param_3 + 0xc) != 0) &&
      (iVar3 = (**(code **)(**(int **)(param_3 + 8) + 0x14))(), 0 < iVar3)) &&
     ((**(code **)(**(int **)(param_3 + 8) + 0xc))(*(int **)(param_3 + 8),0,&local_c), local_c != 0)
     ) {
    iVar3 = *(int *)(param_3 + 0xc);
    iVar2 = *(int *)(iVar3 + 0x14);
    uVar5 = (undefined3)((uint)iVar3 >> 8);
    if (iVar2 == 1) {
      uVar4 = FUN_00408b74(0xff,CONCAT31(uVar5,0xc3),0xc3);
      FUN_0043652c(*(undefined4 *)(*(int *)(param_2 + 0x210) + 0x14),uVar4);
    }
    else if (iVar2 == 2) {
      uVar4 = FUN_00408b74(0xc3,CONCAT31(uVar5,0xc3),0xc3);
      FUN_0043652c(*(undefined4 *)(*(int *)(param_2 + 0x210) + 0x14),uVar4);
    }
    else if (iVar2 == 4) {
      uVar4 = FUN_00408b74(0xf4,CONCAT31(uVar5,0xf4),0x7b);
      FUN_0043652c(*(undefined4 *)(*(int *)(param_2 + 0x210) + 0x14),uVar4);
    }
    else if (iVar2 == 8) {
      uVar4 = FUN_00408b74(0xde,CONCAT31(uVar5,0xa6),0xff);
      FUN_0043652c(*(undefined4 *)(*(int *)(param_2 + 0x210) + 0x14),uVar4);
    }
    else if (iVar2 == 0x10) {
      uVar4 = FUN_00408b74(0x72,CONCAT31(uVar5,0xdb),0xfe);
      FUN_0043652c(*(undefined4 *)(*(int *)(param_2 + 0x210) + 0x14),uVar4);
    }
    else if (iVar2 == 0x20) {
      uVar4 = *(undefined4 *)(*(int *)(*(int *)(param_2 + 0x210) + 0xc) + 0x18);
      *(undefined4 *)(local_8 + 0x800) = uVar4;
      uVar4 = FUN_00408b74(CONCAT31((int3)((uint)uVar4 >> 8),0x69),0x69,0x69);
      FUN_0043652c(*(undefined4 *)(*(int *)(param_2 + 0x210) + 0x14),uVar4);
      uVar4 = FUN_00408b74(0xff,0xff,0xff);
      FUN_00435d60(*(undefined4 *)(*(int *)(param_2 + 0x210) + 0xc),uVar4);
    }
    else if (*(char *)(iVar3 + 0x18) != '\0') {
      uVar4 = FUN_00408b74(CONCAT31((int3)((uint)iVar2 >> 8),0xbb),CONCAT31(uVar5,0xda),0xfb);
      FUN_0043652c(*(undefined4 *)(*(int *)(param_2 + 0x210) + 0x14),uVar4);
    }
  }
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_30;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0075f162;
  puStack_20 = (undefined1 *)0x75f15a;
  FUN_004052dc(&local_c,uStack_24,puVar1);
  return;
}

