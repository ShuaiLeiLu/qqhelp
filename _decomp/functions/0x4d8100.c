// rea decompile_all
// name: FUN_004d8100
// address: 0x4d8100
// body: available
// range: 0x4d8100-0x4d830a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004d8100(int *param_1,int param_2,undefined4 param_3,byte param_4,undefined4 param_5)

{
  int *piVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  HDC hdcSrc;
  int iVar7;
  HDC hdc;
  int *piVar8;
  undefined1 *puVar9;
  int *piVar10;
  undefined4 uVar11;
  undefined1 *puVar12;
  int iVar13;
  int y1;
  DWORD rop;
  undefined1 local_70 [16];
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  undefined1 local_40 [36];
  int local_1c;
  int local_18;
  int iStack_14;
  int iStack_10;
  int *local_c;
  undefined4 local_8;
  
  local_1c = *param_1;
  local_18 = param_1[1];
  iStack_14 = param_1[2];
  iStack_10 = param_1[3];
  local_8 = param_3;
  cVar2 = FUN_00407c0c(&local_1c);
  if (cVar2 == '\0') {
    FUN_004f3c18(&local_1c,param_5,param_4,&local_50);
    uVar3 = FUN_0055aa68(&local_50,1);
    uVar4 = FUN_0055aa54(&local_50,1);
    local_c = (int *)FUN_00515d88(uVar4,uVar3);
    iVar5 = FUN_0056d940(param_5);
    piVar1 = (int *)(iVar5 + 0x7904 + (uint)param_4 * 0x18);
    FUN_0055af0c(local_8,0,0,local_40);
    iVar5 = piVar1[4];
    iVar7 = piVar1[5];
    puVar12 = local_40;
    uVar11 = 1;
    iVar13 = param_2;
    uVar3 = (**(code **)(*local_c + 0x20))();
    puVar9 = local_70;
    uVar4 = (**(code **)(*local_c + 0x2c))();
    FUN_00407b64(0,0,uVar4,puVar9,uVar3);
    puVar9 = local_70;
    piVar10 = &local_50;
    piVar8 = local_c;
    uVar3 = FUN_0056d940(param_5);
    FUN_0050ed10(*piVar1,piVar1[1],piVar1[3],uVar3,piVar8,piVar10,puVar9,iVar13,uVar11,puVar12,iVar7
                 ,iVar5);
    if (local_4c == local_18) {
      local_5c = 0;
    }
    else {
      local_5c = local_18 - local_4c;
    }
    if (local_50 == local_1c) {
      local_60 = 0;
    }
    else {
      local_60 = local_1c - local_50;
    }
    local_54 = FUN_0055aa68(&local_1c,0);
    local_54 = local_54 + local_5c;
    local_58 = FUN_0055aa54(&local_1c,0);
    local_58 = local_58 + local_60;
    if (piVar1[2] < 0) {
      iVar5 = FUN_0056d940(param_5);
      iVar5 = FUN_0043da8c(param_2,*(int *)(*(int *)(iVar5 + 0x7894) + 8 + *piVar1 * 300) + -1);
      iVar5 = iVar5 * 7;
      iVar7 = FUN_0056d940(param_5);
      uVar3 = *(undefined4 *)(*(int *)(iVar7 + 0x7894) + *piVar1 * 300 + 0x10 + iVar5 * 8);
      if (1 < param_2) {
        iVar5 = FUN_0056d940(param_5);
        if (*(char *)(*(int *)(iVar5 + 0xbc) + 5) != '\0') {
          FUN_00407c24(&local_60,1,1);
        }
      }
      uVar6 = (uint)param_4;
      uVar4 = FUN_0043b8dc(local_c);
      FUN_0050b554(uVar4,uVar3,&local_60,uVar6);
    }
    else {
      uVar3 = FUN_0056d940(param_5);
      FUN_004d8014(local_c,piVar1[2],param_2,&local_60,uVar3);
    }
    rop = 0xcc0020;
    y1 = 0;
    iVar13 = 0;
    FUN_0043b8dc(local_c);
    hdcSrc = (HDC)FUN_00436ed0();
    iVar5 = (**(code **)(*local_c + 0x20))();
    iVar7 = (**(code **)(*local_c + 0x2c))();
    FUN_0043b8dc(local_8);
    hdc = (HDC)FUN_00436ed0();
    BitBlt(hdc,local_50,local_4c,iVar7,iVar5,hdcSrc,iVar13,y1,rop);
    FUN_00414340(&local_c);
  }
  return;
}

