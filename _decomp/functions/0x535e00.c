// rea decompile_all
// name: FUN_00535e00
// address: 0x535e00
// body: available
// range: 0x535e00-0x5361cb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00535e00(int param_1,HDC param_2,char param_3)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  HDC pHVar7;
  int iVar8;
  undefined4 uVar9;
  undefined2 extraout_var;
  int x;
  undefined1 *puVar10;
  undefined4 uVar11;
  undefined1 *puVar12;
  undefined4 uVar13;
  undefined4 uVar14;
  undefined4 uVar15;
  DWORD DVar16;
  int local_4b;
  int iStack_47;
  int iStack_43;
  int iStack_3f;
  undefined1 auStack_38 [12];
  undefined1 auStack_2c [4];
  undefined1 auStack_28 [24];
  
  (**(code **)(**(int **)(param_1 + 0x264) + 0x44))(*(int **)(param_1 + 0x264),&local_4b);
  iVar2 = *(int *)(param_1 + 0xc0);
  if ((*(ushort *)(iVar2 + 0x56) & 1) == 1) {
    if (*(char *)(*(int *)(param_1 + 0x264) + 0x22f) != '\x02') {
      if (*(char *)(*(int *)(param_1 + 0x264) + 0x229) == '\x01') {
        if (*(int *)(iVar2 + 0x30) < 0) {
          iVar2 = 0;
        }
        else {
          iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
          iVar3 = (int)*(short *)(*(int *)(iVar2 + 0x788c) + 0x2c +
                                 *(int *)(*(int *)(param_1 + 0xc0) + 0x30) * 0x38);
          iVar2 = GetSystemMetrics(7);
          iVar2 = iVar2 - iVar3;
        }
      }
      else {
        iVar2 = 0;
      }
      uVar4 = FUN_0053c738(param_1);
      FUN_00510860(param_2,&local_4b,uVar4);
      if (((*(char *)(param_1 + 0x68) != '\0') && (*(int *)(*(int *)(param_1 + 0xc0) + 0x4c) != 0))
         && (0 < iVar2)) {
        DVar16 = 0xcc0020;
        iVar5 = FUN_00539e28(param_1);
        iVar6 = FUN_00539d90(param_1);
        iVar3 = *(int *)(param_1 + 0xc0);
        FUN_0043b8dc(*(undefined4 *)(iVar3 + 0x4c));
        pHVar7 = (HDC)FUN_00436ed0();
        iVar8 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
        iVar3 = *(short *)(*(int *)(iVar8 + 0x788c) + 0x2e + *(int *)(iVar3 + 0x30) * 0x38) - iVar2;
        iVar8 = FUN_0055aa54(&local_4b,0);
        BitBlt(param_2,local_4b,iStack_47,iVar8,iVar3,pHVar7,iVar6,iVar5,DVar16);
        DVar16 = 0xcc0020;
        iVar3 = FUN_00539e28(param_1);
        iVar5 = FUN_00539d90(param_1);
        FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c));
        pHVar7 = (HDC)FUN_00436ed0();
        iVar6 = FUN_0055aa68(&local_4b,0);
        iVar8 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
        BitBlt(param_2,local_4b,iStack_47,
               *(short *)(*(int *)(iVar8 + 0x788c) + 0x2c +
                         *(int *)(*(int *)(param_1 + 0xc0) + 0x30) * 0x38) - iVar2,iVar6,pHVar7,
               iVar5,iVar3,DVar16);
        iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
        x = iStack_43 -
            (*(short *)(*(int *)(iVar3 + 0x788c) + 0x30 +
                       *(int *)(*(int *)(param_1 + 0xc0) + 0x30) * 0x38) - iVar2);
        DVar16 = 0xcc0020;
        iVar3 = FUN_00539e28(param_1);
        iVar5 = FUN_00539d90(param_1);
        iVar5 = iVar5 + x;
        FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c));
        pHVar7 = (HDC)FUN_00436ed0();
        iVar6 = FUN_0055aa68(&local_4b,0);
        iVar8 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
        BitBlt(param_2,x,iStack_47,
               *(short *)(*(int *)(iVar8 + 0x788c) + 0x2c +
                         *(int *)(*(int *)(param_1 + 0xc0) + 0x30) * 0x38) - iVar2,iVar6,pHVar7,
               iVar5,iVar3,DVar16);
        iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
        iVar8 = iStack_3f -
                (*(short *)(*(int *)(iVar3 + 0x788c) + 0x32 +
                           *(int *)(*(int *)(param_1 + 0xc0) + 0x30) * 0x38) - iVar2);
        DVar16 = 0xcc0020;
        iVar3 = FUN_00539e28(param_1);
        iVar3 = iVar3 + iVar8;
        iVar5 = FUN_00539d90(param_1);
        FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c));
        pHVar7 = (HDC)FUN_00436ed0();
        iVar6 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
        BitBlt(param_2,local_4b,iVar8,iStack_43,
               *(short *)(*(int *)(iVar6 + 0x788c) + 0x32 +
                         *(int *)(*(int *)(param_1 + 0xc0) + 0x30) * 0x38) - iVar2,pHVar7,iVar5,
               iVar3,DVar16);
      }
    }
  }
  else {
    bVar1 = *(byte *)(iVar2 + 0x80);
    FUN_00537b50(param_1);
    iVar2 = *(int *)(param_1 + 0x264);
    if (*(char *)(iVar2 + 0x22f) != '\x02') {
      uVar4 = FUN_00459bf8(*(undefined4 *)(param_1 + 0x264));
      puVar12 = auStack_38;
      uVar9 = FUN_00459bb4(*(undefined4 *)(param_1 + 0x264));
      FUN_00407b64(0,0,uVar9,puVar12,uVar4);
      puVar12 = auStack_38;
      uVar15 = 0;
      uVar14 = 0;
      uVar13 = 0;
      uVar11 = 0;
      puVar10 = auStack_28;
      pHVar7 = param_2;
      uVar4 = FUN_00539e28(param_1);
      uVar9 = FUN_00539d90(param_1);
      FUN_00407b64(uVar9,uVar4,0,puVar10,uVar11);
      FUN_0056fc60(iVar2,*(undefined4 *)(param_1 + 0xc0),auStack_28,uVar13,uVar14,uVar15,pHVar7,
                   puVar12);
      FUN_00407b80(0,0,auStack_2c);
      puVar12 = auStack_2c;
      uVar4 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      FUN_0051c1a0(param_2,*(undefined4 *)(param_1 + 0x264),*(byte *)(param_1 + 0x3e) | bVar1,0,
                   uVar4,puVar12);
    }
    if (param_3 != '\0') {
      FUN_0051bf58(*(undefined4 *)(param_1 + 0x264));
      uVar9 = 0;
      puVar12 = auStack_38;
      uVar4 = FUN_00408bc8(0,CONCAT22(extraout_var,6));
      FUN_0055a8c8(0xa100,uVar4,0,puVar12,uVar9);
      FUN_0053b9ec(param_1,auStack_38);
    }
  }
  *(undefined1 *)(param_1 + 0x3e) = 0;
  return;
}

