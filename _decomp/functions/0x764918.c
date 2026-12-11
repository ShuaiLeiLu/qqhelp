// rea decompile_all
// name: FUN_00764918
// address: 0x764918
// body: available
// range: 0x764918-0x764b8a inclusive
// range: 0x764bba-0x764bc0 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x76492f (push 0x764b9f followed by fs-segment stack chaining); handler 0x764b9f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x76496d (push 0x764b8b followed by fs-segment stack chaining); handler 0x764b8b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00764918(int param_1)

{
  int iVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  int extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  code *pcStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_20 = &LAB_00764b9f;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  iVar1 = *(int *)(*(int *)PTR_DAT_00786c48 + 0x5c);
  if (iVar1 == 0) {
    if (*(uint *)(*(int *)PTR_DAT_00786c48 + 0x58) < 3) {
LAB_00764949:
      *in_FS_OFFSET = uStack_24;
      return;
    }
  }
  else if (iVar1 < 0) goto LAB_00764949;
  iVar1 = *(int *)(param_1 + 0x830);
  puStack_2c = &LAB_00764b8b;
  pcStack_30 = (code *)*in_FS_OFFSET;
  *in_FS_OFFSET = &pcStack_30;
  if (*(char *)(*(int *)PTR_DAT_00786c48 + 0x108) != '\0') {
    *(undefined1 *)(param_1 + 0x826) = 0;
    puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_00404cfc();
    *in_FS_OFFSET = uStack_24;
    return;
  }
  uVar5 = iVar1 == 0;
  if (iVar1 < 1) {
    *(undefined4 *)(param_1 + 0x830) = 1;
    puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  }
  else {
    FUN_006aa548(*(undefined4 *)PTR_DAT_00786c48,iVar1);
  }
  FUN_004056e8(*(undefined4 *)(param_1 + 0x834),&DAT_00764bcc);
  if ((bool)uVar5) {
    cVar2 = FUN_006a6394(*(undefined4 *)PTR_DAT_00786c48,0x410,0x410);
    if (cVar2 == '\0') {
      FUN_006a0e04(*(undefined4 *)PTR_DAT_00786c48,0x410,0x1e);
      FUN_006a3384(*(undefined4 *)PTR_DAT_00786c48);
    }
    else {
      uVar3 = FUN_006a6d04(*(undefined4 *)PTR_DAT_00786c48,0x410,1);
      *(undefined4 *)(param_1 + 0x830) = uVar3;
      iVar4 = FUN_006a5da8(*(undefined4 *)PTR_DAT_00786c48,0x410);
      *(int *)(iVar4 + 4) = *(int *)(iVar4 + 4) + -1;
    }
  }
  else {
    cVar2 = FUN_006a6394(*(undefined4 *)PTR_DAT_00786c48,0x5dd,0x5dd);
    if (cVar2 == '\0') {
      FUN_006a0e04(*(undefined4 *)PTR_DAT_00786c48,0x5dd,0x1e);
      FUN_006a3384(*(undefined4 *)PTR_DAT_00786c48);
    }
    else {
      uVar3 = FUN_006a6d04(*(undefined4 *)PTR_DAT_00786c48,0x5dd,1);
      *(undefined4 *)(param_1 + 0x830) = uVar3;
      iVar4 = FUN_006a5da8(*(undefined4 *)PTR_DAT_00786c48,0x5dd);
      *(int *)(iVar4 + 4) = *(int *)(iVar4 + 4) + -1;
    }
  }
  *in_FS_OFFSET = pcStack_30;
  puStack_28 = &DAT_00764b95;
  puStack_2c = (undefined1 *)0x764add;
  cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_MCToday_FreshExp_00764bd4);
  puStack_2c = (undefined1 *)param_1;
  if (cVar2 == '\0') {
    pcStack_30 = FUN_00764918;
    FUN_00582888(0,0,1,0,0);
    return;
  }
  pcStack_30 = FUN_00764918;
  FUN_005828e4();
  puStack_2c = (undefined1 *)0x764b1e;
  FUN_00760760(param_1,&LAB_00764c00,0xff);
  puStack_2c = (undefined1 *)0x764b32;
  cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoMCFreshExpOnly_00764c18);
  if (cVar2 != '\0') {
    puStack_2c = (undefined1 *)0x764b4a;
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_WoBag_00764c44);
    if (cVar2 != '\0') {
      puStack_2c = (undefined1 *)0x764b62;
      iVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_WoAnimalID_00764c54);
      if (extraout_EDX == 0 && iVar4 == 0x410) goto LAB_00764b7d;
    }
    puStack_2c = (undefined1 *)0x764b7d;
    FUN_006aa548(*(undefined4 *)PTR_DAT_00786c48,iVar1);
  }
LAB_00764b7d:
  puStack_2c = (undefined1 *)0x764b8a;
  (**(code **)**(undefined4 **)PTR_DAT_00786c48)(*(undefined4 **)PTR_DAT_00786c48,0);
  return;
}

