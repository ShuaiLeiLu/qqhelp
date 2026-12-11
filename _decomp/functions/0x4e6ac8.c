// rea decompile_all
// name: FUN_004e6ac8
// address: 0x4e6ac8
// body: available
// range: 0x4e6ac8-0x4e6c6e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004e6ac8(int *param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  BOOL BVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  int *piVar8;
  undefined1 *puVar9;
  undefined4 local_4c;
  int iStack_48;
  int iStack_44;
  undefined4 uStack_40;
  char cStack_2c;
  undefined1 auStack_28 [16];
  undefined1 auStack_18 [16];
  
  FUN_004d615c(param_1[0x15],param_1 + 0xf,param_1 + 3,param_1 + 9,param_1 + 7,param_1 + 0xb);
  FUN_0056cddc(param_1[0x15],&local_4c);
  FUN_0056cbe8(param_1[0x1b]);
  (**(code **)(**(int **)(param_1[0x1b] + 0x4c) + 0x40))(*(int **)(param_1[0x1b] + 0x4c),param_1[7])
  ;
  (**(code **)(**(int **)(param_1[0x1b] + 0x4c) + 0x34))(*(int **)(param_1[0x1b] + 0x4c),param_1[8])
  ;
  iVar1 = (**(code **)(*param_1 + 0x1c))();
  if (iVar1 == 3) {
    iVar1 = FUN_0056d940(param_1[0x1b]);
    if (*(int *)(*(int *)(iVar1 + 0x7894) + 8 + *(int *)(param_1[0x1b] + 0x34) * 300) < 4) {
      uVar5 = 1;
      goto LAB_004e6b72;
    }
  }
  iVar1 = FUN_0056d940(param_1[0x1b]);
  iVar1 = *(int *)(*(int *)(iVar1 + 0x7894) + 8 + *(int *)(param_1[0x1b] + 0x34) * 300) + -1;
  uVar5 = (**(code **)(*param_1 + 0x1c))();
  uVar5 = FUN_0043da8c(uVar5,iVar1);
LAB_004e6b72:
  FUN_00407b64(0,0,param_1[7],auStack_18,param_1[8]);
  puVar9 = auStack_18;
  piVar8 = param_1 + 9;
  uVar7 = *(undefined4 *)(param_1[0x1b] + 0x4c);
  uVar6 = 1;
  uVar2 = FUN_004e6d18(param_1);
  uVar2 = uVar2 & 0x7f;
  uVar3 = FUN_004e6d18(param_1);
  FUN_0050ef70(param_1[0x1b],&local_4c,1,uVar3 & 0x7f,uVar2,uVar6,uVar7,piVar8,puVar9,uVar5);
  FUN_004e6d38(param_1);
  (**(code **)(*param_1 + 0x20))();
  BVar4 = IsWindowEnabled((HWND)param_1[0x15]);
  if (BVar4 == 0) {
    if (cStack_2c == '\0') {
      FUN_00512b44(*(undefined4 *)(param_1[0x1b] + 0x4c),uStack_40);
    }
    else {
      FUN_00407b64(0,0,param_1[7],auStack_28,param_1[8]);
      FUN_00407c24(auStack_28,param_1[9] + iStack_48,param_1[10] + iStack_44);
      FUN_005128fc(*(undefined4 *)(param_1[0x1b] + 0x4c),0,0,0xff00ff,
                   *(undefined4 *)PTR_DAT_007874e8,*(undefined4 *)(PTR_DAT_007874e8 + 4),auStack_28,
                   local_4c);
    }
  }
  *(undefined1 *)(param_1[0x1b] + 0x80) = 0;
  return;
}

