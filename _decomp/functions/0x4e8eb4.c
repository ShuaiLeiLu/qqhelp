// rea decompile_all
// name: FUN_004e8eb4
// address: 0x4e8eb4
// body: available
// range: 0x4e8eb4-0x4e8feb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004e8eb4(int param_1)

{
  int *piVar1;
  short sVar2;
  uint uVar3;
  undefined4 uVar4;
  BOOL BVar5;
  undefined1 auStack_4c [16];
  undefined4 uStack_3c;
  int iStack_38;
  int iStack_34;
  undefined4 uStack_30;
  char cStack_1c;
  undefined1 auStack_18 [16];
  
  FUN_0056cbe8(*(undefined4 *)(param_1 + 0x6c));
  if (*(char *)(param_1 + 0x78) == '\0') {
    piVar1 = *(int **)(*(int *)(param_1 + 0x6c) + 0x4c);
    (**(code **)(*piVar1 + 0x40))(piVar1,*(undefined4 *)(param_1 + 0x1c));
    piVar1 = *(int **)(*(int *)(param_1 + 0x6c) + 0x4c);
    (**(code **)(*piVar1 + 0x34))(piVar1,*(undefined4 *)(param_1 + 0x20));
    FUN_0056cddc(*(undefined4 *)(param_1 + 0x54),&uStack_3c);
    uVar4 = *(undefined4 *)(param_1 + 0x6c);
    uVar3 = FUN_0056d5dc(uVar4);
    uVar3 = uVar3 & 0x7f;
    FUN_00407b64(0,0,*(undefined4 *)(param_1 + 0x1c),auStack_18,*(undefined4 *)(param_1 + 0x20));
    FUN_0050ef70(uVar4,&uStack_3c,1,0,0,0,*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c),
                 param_1 + 0x24,auStack_18,uVar3);
    FUN_004e8fec(param_1);
    uVar4 = FUN_004e9704(param_1);
    sVar2 = FUN_004e9364(param_1,uVar4);
    FUN_004e968c(param_1,(int)sVar2);
    BVar5 = IsWindowEnabled(*(HWND *)(param_1 + 0x54));
    if (BVar5 == 0) {
      if (cStack_1c == '\0') {
        FUN_00512b44(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c),uStack_30);
      }
      else {
        FUN_00407b64(0,0,*(undefined4 *)(param_1 + 0x1c),auStack_4c,*(undefined4 *)(param_1 + 0x20))
        ;
        FUN_00407c24(auStack_4c,iStack_38 + *(int *)(param_1 + 0x24),
                     iStack_34 + *(int *)(param_1 + 0x28));
        FUN_005128fc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c),0,0,0xff00ff,
                     *(undefined4 *)PTR_DAT_007874e8,*(undefined4 *)(PTR_DAT_007874e8 + 4),
                     auStack_4c,uStack_3c);
      }
    }
  }
  return;
}

