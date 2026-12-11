// rea decompile_all
// name: FUN_004e1830
// address: 0x4e1830
// body: available
// range: 0x4e1830-0x4e199e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004e1830(int param_1)

{
  int *piVar1;
  LRESULT LVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined1 *puVar10;
  undefined1 *puVar11;
  undefined1 auStack_44 [16];
  undefined1 auStack_34 [8];
  undefined1 auStack_2c [36];
  
  piVar1 = *(int **)(*(int *)(param_1 + 0x6c) + 0x4c);
  (**(code **)(*piVar1 + 0x40))(piVar1,*(undefined4 *)(param_1 + 0x1c));
  LVar2 = SendMessageA(*(HWND *)(param_1 + 0x54),0x154,0,0);
  piVar1 = *(int **)(*(int *)(param_1 + 0x6c) + 0x4c);
  (**(code **)(*piVar1 + 0x34))(piVar1,LVar2 + 8);
  if ((*(char *)(param_1 + 4) == '\0') || (*(int *)(*(int *)PTR_DAT_00786e3c + 0x7b20) == 0xff00ff))
  {
    uVar6 = FUN_0056d5dc(*(undefined4 *)(param_1 + 0x6c));
    uVar6 = uVar6 & 0x7f;
    uVar3 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x20))();
    puVar10 = auStack_44;
    uVar4 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x2c))();
    FUN_00407b64(0,0,uVar4,puVar10,uVar3);
    puVar10 = auStack_44;
    FUN_00407b80(0,0,auStack_34,puVar10,uVar6);
    puVar11 = auStack_34;
    uVar3 = *(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c);
    uVar9 = 1;
    uVar8 = 0;
    uVar7 = 0;
    uVar4 = *(undefined4 *)(param_1 + 0x6c);
    FUN_0056cd04(uVar4,auStack_2c);
    FUN_0050ef70(uVar4,auStack_2c,1,uVar7,uVar8,uVar9,uVar3,puVar11,puVar10,uVar6);
  }
  else {
    puVar10 = auStack_44;
    uVar3 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x20))();
    uVar4 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x2c))();
    FUN_00407b64(0,0,uVar4,puVar10,uVar3);
    puVar10 = auStack_44;
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
    uVar3 = FUN_00436ed0();
    FUN_00510860(uVar3,puVar10,0xff000005);
    iVar5 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
    FUN_0043652c(*(undefined4 *)(iVar5 + 0x14),*(undefined4 *)(*(int *)PTR_DAT_00786e3c + 0x7b20));
    puVar10 = auStack_44;
    uVar3 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x20))();
    uVar4 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x2c))();
    FUN_00407b64(0,0,uVar4,puVar10,uVar3);
    puVar10 = auStack_44;
    uVar3 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
    FUN_00436940(uVar3,puVar10);
  }
  return;
}

