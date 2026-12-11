// rea decompile_all
// name: FUN_004cce64
// address: 0x4cce64
// body: available
// range: 0x4cce64-0x4cd281 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_004cce64(int *param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  HRGN pHVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined1 *puVar7;
  int iVar8;
  undefined4 uVar9;
  undefined1 auStack_84 [4];
  int iStack_80;
  int iStack_7c;
  undefined1 local_60 [48];
  char local_30;
  undefined1 auStack_28 [16];
  undefined1 auStack_18 [8];
  
  FUN_0050c97c(local_60,param_1[0xc],0);
  if (local_30 == '\x03') {
    *(undefined1 *)(param_1[0x86] + 0x28) = 1;
    return 0;
  }
  FUN_0050c930(local_60,auStack_84);
  FUN_0056cbe8(param_1[0x86]);
  iVar2 = FUN_0043b8dc(*(undefined4 *)(param_1[0x86] + 0x4c));
  (**(code **)(**(int **)(iVar2 + 0xc) + 8))(*(int **)(iVar2 + 0xc),param_1[0x1a]);
  iVar2 = FUN_0056d940(param_1[0x86]);
  iVar3 = FUN_004cbb90(param_1);
  if ((iVar3 == 3) &&
     (*(int *)(*(int *)(iVar2 + 0x7894) + 8 + *(int *)(param_1[0x86] + 0x34) * 300) < 4)) {
    iVar3 = 1;
  }
  else {
    uVar5 = FUN_004cbb90(param_1);
    iVar3 = FUN_0043da8c(uVar5,*(int *)(*(int *)(iVar2 + 0x7894) + 8 +
                                       *(int *)(param_1[0x86] + 0x34) * 300) + -1);
  }
  FUN_00407b64(0,0,param_1[0x12],auStack_28,param_1[0x13]);
  puVar7 = auStack_28;
  FUN_00407b80(param_1[0x10],param_1[0x11],auStack_18,puVar7);
  FUN_0050df8c(param_1[0x86],auStack_84,iVar3,0,0,*(undefined4 *)(param_1[0x86] + 0x4c),auStack_18,
               puVar7);
  cVar1 = FUN_005606c0(iVar2,*(undefined4 *)(param_1[0x86] + 0x30));
  if (cVar1 != '\0') {
    if ((((*(char *)((int)param_1 + 0x21e) == '\0') ||
         (*(int *)(*(int *)(iVar2 + 0x788c) + 0x34 + *(int *)(param_1[0x86] + 0x30) * 0x38) != 2))
        || (*PTR_PTR_007867a0 != '\0')) || (param_1[0x8e] != 0)) {
      if ((iVar3 != 0) ||
         ((*(ushort *)(*(int *)(iVar2 + 0x788c) + 0x22 + *(int *)(param_1[0x86] + 0x30) * 0x38) & 2)
          != 2)) {
        iStack_80 = iStack_80 + param_1[0x10];
        iStack_7c = iStack_7c + param_1[0x11];
        iVar2 = *(int *)(iVar2 + 0x788c) + *(int *)(param_1[0x86] + 0x30) * 0x38;
        uVar9 = 1;
        iVar8 = iVar3;
        uVar5 = (**(code **)(**(int **)(param_1[0x86] + 0x4c) + 0x20))();
        puVar7 = auStack_28;
        uVar6 = (**(code **)(**(int **)(param_1[0x86] + 0x4c) + 0x2c))();
        FUN_00407b64(0,0,uVar6,puVar7,uVar5);
        FUN_00523da0(*(undefined4 *)(param_1[0x86] + 0x4c),auStack_28,auStack_84,uVar9,iVar8,iVar2);
        iStack_80 = iStack_80 - param_1[0x10];
        iStack_7c = iStack_7c - param_1[0x11];
      }
    }
    else {
      if ((HGDIOBJ)0x1 < (HGDIOBJ)param_1[0xa1]) {
        DeleteObject((HGDIOBJ)param_1[0xa1]);
      }
      pHVar4 = CreateRectRgn(0,0,param_1[0x12],param_1[0x13]);
      param_1[0xa1] = (int)pHVar4;
      if ((iVar3 != 0) ||
         ((*(ushort *)(*(int *)(iVar2 + 0x788c) + 0x22 + *(int *)(param_1[0x86] + 0x30) * 0x38) & 2)
          != 2)) {
        FUN_004c302c(*(undefined4 *)(param_1[0x86] + 0x4c),param_1[0xa1],
                     CONCAT31((int3)((uint)*(int *)(iVar2 + 0x788c) >> 8),1),iVar3,
                     *(int *)(iVar2 + 0x788c) + *(int *)(param_1[0x86] + 0x30) * 0x38);
      }
    }
  }
  FUN_0056cb40(*(undefined4 *)(param_1[0x86] + 0x4c),param_1[0x86],1,iVar3);
  FUN_004cbfb0(param_1,0);
  FUN_004cbc90(param_1,0);
  if (*(char *)((int)param_1 + 0x24f) == '\x02') {
    iVar2 = FUN_0056d940(param_1[0x86]);
    uVar5 = FUN_004358a0(*(undefined4 *)
                          (*(int *)(iVar2 + 0x7894) + *(int *)(param_1[0x86] + 0x34) * 300 + 0x10 +
                          (uint)(iVar3 != 0) * 0x38));
    iVar2 = FUN_0043b8dc(*(undefined4 *)(param_1[0x86] + 0x4c));
    FUN_0043624c(*(undefined4 *)(iVar2 + 0x10),uVar5);
    iVar2 = FUN_0043b8dc(*(undefined4 *)(param_1[0x86] + 0x4c));
    FUN_00436358(*(undefined4 *)(iVar2 + 0x10),1);
    uVar5 = FUN_0043b8dc(*(undefined4 *)(param_1[0x86] + 0x4c));
    FUN_004369e4(uVar5,param_1[0x12] + -0xf,4);
    uVar5 = FUN_0043b8dc(*(undefined4 *)(param_1[0x86] + 0x4c));
    FUN_00436984(uVar5,param_1[0x12] + -0xf,param_1[0x13] + -4);
    uVar9 = 3;
    FUN_00407b64(param_1[0x12] + -0x10,0,param_1[0x12],auStack_28,param_1[0x13]);
    puVar7 = auStack_28;
    iVar2 = FUN_0043b8dc(*(undefined4 *)(param_1[0x86] + 0x4c));
    uVar5 = FUN_00436244(*(undefined4 *)(iVar2 + 0x10));
    uVar6 = FUN_0043b8dc(*(undefined4 *)(param_1[0x86] + 0x4c));
    FUN_0050b554(uVar6,uVar5,puVar7,uVar9);
  }
  cVar1 = (**(code **)(*param_1 + 0x50))();
  if ((cVar1 == '\0') ||
     ((iVar2 = (**(code **)(*param_1 + 0x3c))(), iVar2 != 0 &&
      (iVar2 = (**(code **)(*param_1 + 0x3c))(), *(char *)(iVar2 + 0x6a) == '\0')))) {
    puVar7 = auStack_84;
    FUN_00407b80(param_1[0x10],param_1[0x11],auStack_18,auStack_84);
    FUN_00523ca8(*(undefined4 *)(param_1[0x86] + 0x4c),(char)param_1[0x89],param_1[0xc],auStack_18,
                 puVar7);
  }
  *(undefined1 *)(param_1[0x86] + 0x80) = 0;
  return 1;
}

