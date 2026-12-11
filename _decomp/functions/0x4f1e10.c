// rea decompile_all
// name: FUN_004f1e10
// address: 0x4f1e10
// body: available
// range: 0x4f1e10-0x4f1f6e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_004f1e10(int param_1)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined1 *puVar7;
  undefined1 *puVar8;
  int **ppiVar9;
  int *apiStack_84 [8];
  char cStack_64;
  undefined1 auStack_60 [48];
  undefined1 uStack_30;
  undefined1 uStack_2f;
  undefined4 uStack_2c;
  undefined1 auStack_28 [16];
  undefined1 auStack_18 [8];
  
  FUN_0056cbe8(*(undefined4 *)(param_1 + 0x1c));
  iVar2 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x1c) + 0x4c));
  (**(code **)(**(int **)(iVar2 + 0xc) + 8))
            (*(int **)(iVar2 + 0xc),*(undefined4 *)(*(int *)(param_1 + 4) + 0x68));
  uStack_30 = 0;
  uStack_2c = 0;
  uStack_2f = 0;
  FUN_0050c97c(auStack_60,*(undefined4 *)(*(int *)(param_1 + 4) + 0x30),0);
  FUN_0050c930(auStack_60,apiStack_84);
  if ((cStack_64 != '\0') && (iVar2 = (**(code **)(*apiStack_84[0] + 0x2c))(), iVar2 == 0)) {
    return 1;
  }
  uVar3 = FUN_004f1848(param_1);
  FUN_00407b64(0,0,*(undefined4 *)(*(int *)(param_1 + 4) + 0x48),auStack_28,
               *(undefined4 *)(*(int *)(param_1 + 4) + 0x4c));
  puVar8 = auStack_28;
  FUN_00407b80(*(undefined4 *)(*(int *)(param_1 + 4) + 0x40),
               *(undefined4 *)(*(int *)(param_1 + 4) + 0x44),auStack_18,puVar8,uVar3);
  puVar7 = auStack_18;
  uVar5 = *(undefined4 *)(*(int *)(param_1 + 0x1c) + 0x4c);
  uVar6 = 1;
  iVar2 = FUN_004f1848(param_1);
  uVar4 = (uint)(iVar2 == 2);
  iVar2 = FUN_004f1848(param_1);
  FUN_0050ef70(*(undefined4 *)(param_1 + 0x1c),apiStack_84,1,iVar2 == 2,uVar4,uVar6,uVar5,puVar7,
               puVar8,uVar3);
  uVar5 = FUN_004f1848(param_1);
  FUN_00527f4c(*(undefined4 *)(param_1 + 0x1c),uVar5,DAT_004f1f70);
  FUN_004f19b8(param_1);
  FUN_004f1a50(param_1);
  ppiVar9 = apiStack_84;
  cVar1 = (**(code **)(**(int **)(param_1 + 4) + 0x50))();
  if (cVar1 == '\0') {
    FUN_0056cd04(*(undefined4 *)(param_1 + 0x1c),apiStack_84);
    iVar2 = *(int *)(param_1 + 4);
    FUN_00407b80(*(undefined4 *)(iVar2 + 0x40),*(undefined4 *)(iVar2 + 0x44),auStack_18,apiStack_84)
    ;
    FUN_00523ca8(*(undefined4 *)(*(int *)(param_1 + 0x1c) + 0x4c),DAT_004f1f74,
                 *(undefined4 *)(iVar2 + 0x30),auStack_18,ppiVar9);
  }
  *(undefined1 *)(*(int *)(param_1 + 0x1c) + 0x80) = 0;
  return 1;
}

