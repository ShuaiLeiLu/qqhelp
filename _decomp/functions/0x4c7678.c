// rea decompile_all
// name: FUN_004c7678
// address: 0x4c7678
// body: available
// range: 0x4c7678-0x4c79e3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int * FUN_004c7678(int *param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  undefined1 *puVar7;
  undefined4 uVar8;
  undefined1 *puVar9;
  undefined4 uVar10;
  undefined1 *puVar11;
  undefined1 *puVar12;
  undefined1 *puVar13;
  int iVar14;
  undefined1 auStack_9c [12];
  uint local_90;
  undefined1 local_7c;
  undefined1 local_78 [16];
  undefined1 auStack_68 [16];
  undefined1 auStack_58 [16];
  undefined1 auStack_48 [16];
  undefined1 auStack_38 [16];
  undefined1 auStack_28 [16];
  undefined1 auStack_18 [8];
  
  local_7c = 0;
  local_90 = *(uint *)PTR_DAT_00787244 & 0xffffff;
  piVar1 = (int *)FUN_00515c24(*(undefined4 *)(DAT_0078cb30 + 0xb8));
  if (*(int *)(DAT_0078cb30 + 0xc4) != 0) {
    param_1[0x8a] = (int)piVar1;
  }
  puVar13 = auStack_9c;
  (**(code **)(*param_1 + 0x44))(param_1,local_78);
  iVar5 = param_1[0x8e];
  if ((*(int *)(*(int *)(*(int *)PTR_DAT_00786e3c + 0x7894) + 0x40 + iVar5 * 300) == 100) &&
     (-1 < param_1[0x8f])) {
    iVar5 = *(int *)(*(int *)(*(int *)PTR_DAT_00786e3c + 0x788c) + param_1[0x8f] * 0x38);
    if (iVar5 == 0) {
      iVar5 = *(int *)(*(int *)PTR_DAT_00786e3c + 0x7a80);
    }
    piVar2 = (int *)FUN_00515c6c(iVar5,*(int *)(*(int *)PTR_DAT_00786e3c + 0x788c) + 0xc +
                                       param_1[0x8f] * 0x38);
    uVar3 = (**(code **)(*piVar2 + 0x20))();
    puVar13 = auStack_68;
    uVar4 = (**(code **)(*piVar2 + 0x2c))();
    FUN_00407b64(0,0,uVar4,puVar13,uVar3);
    puVar13 = auStack_68;
    iVar5 = param_1[0x8f];
    FUN_00407b64((int)*(short *)(*(int *)(*(int *)PTR_DAT_00786e3c + 0x788c) + 0x2c + iVar5 * 0x38),
                 (int)*(short *)(*(int *)(*(int *)PTR_DAT_00786e3c + 0x788c) + 0x2e + iVar5 * 0x38),
                 (int)*(short *)(*(int *)(*(int *)PTR_DAT_00786e3c + 0x788c) + 0x30 + iVar5 * 0x38),
                 auStack_58,
                 (int)*(short *)(*(int *)(*(int *)PTR_DAT_00786e3c + 0x788c) + 0x32 + iVar5 * 0x38))
    ;
    puVar9 = auStack_58;
    FUN_00407b64((int)*(short *)(*(int *)(*(int *)PTR_DAT_00786e3c + 0x788c) + 0x2c +
                                param_1[0x8f] * 0x38),
                 (int)*(short *)(*(int *)(*(int *)PTR_DAT_00786e3c + 0x788c) + 0x2e +
                                param_1[0x8f] * 0x38),
                 (int)*(short *)(*(int *)(*(int *)PTR_DAT_00786e3c + 0x788c) + 0x30 +
                                param_1[0x8f] * 0x38),auStack_48,
                 (int)*(short *)(*(int *)(*(int *)PTR_DAT_00786e3c + 0x788c) + 0x32 +
                                param_1[0x8f] * 0x38));
    puVar12 = auStack_48;
    FUN_00407b64(1,1,1,auStack_38,1);
    puVar11 = auStack_38;
    uVar10 = 1;
    uVar8 = 1;
    uVar3 = (**(code **)(*piVar1 + 0x20))();
    puVar7 = auStack_28;
    uVar4 = (**(code **)(*piVar1 + 0x2c))();
    FUN_00407b64(0,0,uVar4,puVar7,uVar3);
    FUN_0050f8dc(piVar1,piVar2,auStack_28,uVar8,uVar10,puVar11,puVar12,puVar9,puVar13);
    FUN_004043ac(piVar2);
    FUN_004c6ed0(param_1,piVar1);
    uVar3 = 0x1fffffff;
    iVar5 = (**(code **)(*piVar1 + 0x20))();
    iVar5 = (iVar5 - *(short *)(*(int *)(*(int *)PTR_DAT_00786e3c + 0x788c) + 0x32 +
                               param_1[0x8f] * 0x38)) + 1;
    puVar13 = auStack_68;
    iVar6 = (**(code **)(*piVar1 + 0x2c))();
    FUN_00407b64(*(short *)(*(int *)(*(int *)PTR_DAT_00786e3c + 0x788c) + 0x2c +
                           param_1[0x8f] * 0x38) + -1,
                 *(short *)(*(int *)(*(int *)PTR_DAT_00786e3c + 0x788c) + 0x2e +
                           param_1[0x8f] * 0x38) + -1,
                 (iVar6 - *(short *)(*(int *)(*(int *)PTR_DAT_00786e3c + 0x788c) + 0x30 +
                                    param_1[0x8f] * 0x38)) + 1,puVar13,iVar5);
    FUN_00523bc4(piVar1,auStack_68,0xff,uVar3);
  }
  else {
    iVar6 = param_1[0x90];
    uVar8 = 0;
    uVar4 = 1;
    uVar3 = 0;
    iVar14 = iVar6;
    FUN_00407b64(0,0,param_1[0x12],auStack_68,param_1[0x13]);
    puVar9 = auStack_68;
    FUN_00407b80(0,0,auStack_18,puVar9,uVar3,uVar4,puVar13,uVar8,iVar14);
    FUN_0050ed10(iVar5,param_1[0x8f],iVar6,*(undefined4 *)PTR_DAT_00786e3c,piVar1,auStack_18,puVar9,
                 uVar3,uVar4,puVar13,uVar8,iVar14);
    FUN_004c6ed0(param_1,piVar1);
  }
  return piVar1;
}

