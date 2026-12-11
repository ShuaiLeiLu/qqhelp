// rea decompile_all
// name: FUN_0061991c
// address: 0x61991c
// body: available
// range: 0x61991c-0x619c09 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_0061991c(int param_1,char param_2,undefined4 param_3,undefined2 param_4,undefined4 *param_5,
                undefined4 param_6)

{
  byte *pbVar1;
  int iVar2;
  HANDLE pvVar3;
  int iVar4;
  uint uVar5;
  int *piVar6;
  undefined4 uVar7;
  undefined4 extraout_ECX;
  char extraout_DL;
  int iVar8;
  undefined4 *puVar9;
  undefined4 *puVar10;
  undefined4 *in_FS_OFFSET;
  byte bVar11;
  undefined4 auStackY_1800 [1512];
  undefined1 *puVar12;
  undefined4 uStack_50;
  undefined1 local_34 [16];
  undefined4 local_24;
  undefined4 auStack_20 [4];
  byte local_d;
  undefined4 local_c;
  char local_5;
  
  bVar11 = 0;
  local_5 = '\0';
  if (param_2 != '\0') {
    param_1 = FUN_00404724();
    param_3 = extraout_ECX;
    local_5 = extraout_DL;
  }
  puVar9 = param_5 + (uint)bVar11 * -2 + 1;
  local_24 = *param_5;
  auStack_20[(uint)bVar11 * -2] = *puVar9;
  auStack_20[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] = puVar9[(uint)bVar11 * -2 + 1];
  (auStack_20 + (uint)bVar11 * -2 + (uint)bVar11 * -2 + 1)[(uint)bVar11 * -2 + 1] =
       (puVar9 + (uint)bVar11 * -2 + 1)[(uint)bVar11 * -2 + 1];
  FUN_00431df4(param_1,0,1);
  *(undefined1 *)(param_1 + 0xf) = 1;
  *(int *)(param_1 + 0x1c) = param_1;
  *(code **)(param_1 + 0x18) = FUN_00619c8c;
  *(undefined4 *)(param_1 + 0x40) = param_3;
  *(undefined4 *)(param_1 + 0x44) = param_6;
  puVar9 = (undefined4 *)(param_1 + 0x4c + (uint)bVar11 * -8);
  *(undefined4 *)(param_1 + 0x48) = local_24;
  puVar10 = puVar9 + (uint)bVar11 * -2 + 1;
  *puVar9 = auStack_20[(uint)bVar11 * -2];
  *puVar10 = auStack_20[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1];
  puVar10[(uint)bVar11 * -2 + 1] =
       (auStack_20 + (uint)bVar11 * -2 + (uint)bVar11 * -2 + 1)[(uint)bVar11 * -2 + 1];
  *(undefined4 *)(param_1 + 0x60) = 0xffffffff;
  *(undefined2 *)(param_1 + 0x58) = param_4;
  *(undefined1 *)(param_1 + 0x79) = 0;
  *(undefined4 *)(param_1 + 0x68) = 0;
  *(undefined4 *)(param_1 + 0x6c) = 0;
  *(undefined4 *)(param_1 + 0x70) = 0;
  *(undefined4 *)(param_1 + 0x80) = 0;
  *(undefined4 *)(param_1 + 0x5c) = *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x5c);
  if ((~*(ushort *)(param_1 + 0x58) & _DAT_00619c0c) == 0) {
    iVar2 = FUN_00612f1c(*(undefined4 *)(*(int *)(param_1 + 0x40) + 0x2c));
    if ((1 < iVar2) && (-1 < *(int *)(param_1 + 0x5c))) {
      pvVar3 = CreateEventA((LPSECURITY_ATTRIBUTES)0x0,0,0,(LPCSTR)0x0);
      *(HANDLE *)(param_1 + 0x80) = pvVar3;
    }
  }
  local_d = DAT_00619c10;
  if (*(int *)(*(int *)(param_1 + 0x40) + 0x60) == 0x1fffffff) {
    iVar2 = FUN_0061c578(*(int *)(param_1 + 0x40));
    if (*(int *)(iVar2 + 8) < 1) {
      local_c = FUN_004358a0(0xff000005);
    }
    else {
      local_c = FUN_0061acb8(*(undefined4 *)(param_1 + 0x40));
    }
  }
  else {
    local_c = FUN_004358a0();
  }
  if ((*(byte *)(param_1 + 0x58) & 0x80) != 0) {
    local_d = local_d | 4;
  }
  iVar2 = FUN_00612f1c(*(undefined4 *)(*(int *)(param_1 + 0x40) + 0x2c));
  if (-1 < iVar2 + -1) {
    iVar8 = 0;
    do {
      iVar4 = FUN_0061964c(*(undefined4 *)(*(int *)(param_1 + 0x40) + 0x2c),iVar8);
      if (*(int *)(iVar4 + 0x38) != 0) {
        iVar4 = FUN_0061964c(*(undefined4 *)(*(int *)(param_1 + 0x40) + 0x2c),iVar8);
        auStack_20[3] = *(undefined4 *)(iVar4 + 0x38);
        uVar5 = FUN_00618bcc(auStack_20[3]);
        if ((byte)uVar5 < 8) {
          pbVar1 = (byte *)((int)auStack_20 + ((int)(uVar5 & 0x7f) >> 3) + 0x13);
          *pbVar1 = *pbVar1 | '\x01' << (uVar5 & 7);
        }
      }
      iVar8 = iVar8 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  if (((local_d & 4) != 0) && ((*(byte *)(param_1 + 0x58) & 2) != 0)) {
    piVar6 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
    *(int **)(param_1 + 0x70) = piVar6;
    (**(code **)(*piVar6 + 0x34))(piVar6,*(int *)(param_1 + 0x54) - *(int *)(param_1 + 0x4c));
    (**(code **)(**(int **)(param_1 + 0x70) + 0x40))
              (*(int **)(param_1 + 0x70),*(int *)(param_1 + 0x50) - *(int *)(param_1 + 0x48));
    iVar2 = FUN_0043b8dc(*(undefined4 *)(param_1 + 0x70));
    *(undefined4 *)(iVar2 + 0x20) = 0xcc0020;
    iVar2 = param_1 + 0x48;
    uVar7 = FUN_0043b8dc(*(undefined4 *)(param_1 + 0x70));
    FUN_00436eac(uVar7,local_34);
    puVar12 = local_34;
    uVar7 = FUN_0043b8dc(*(undefined4 *)(param_1 + 0x70));
    FUN_0043679c(uVar7,puVar12,*(undefined4 *)(param_1 + 0x44),iVar2);
  }
  if (DAT_00619c10 != (DAT_00619c14 & local_d)) {
    piVar6 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
    *(int **)(param_1 + 0x68) = piVar6;
    (**(code **)(*piVar6 + 0x34))(piVar6,*(int *)(param_1 + 0x54) - *(int *)(param_1 + 0x4c));
    (**(code **)(**(int **)(param_1 + 0x68) + 0x40))
              (*(int **)(param_1 + 0x68),*(int *)(param_1 + 0x50) - *(int *)(param_1 + 0x48));
    iVar2 = FUN_0043b8dc(*(undefined4 *)(param_1 + 0x68));
    *(undefined4 *)(iVar2 + 0x20) = 0xcc0020;
    iVar2 = FUN_0043b8dc(*(undefined4 *)(param_1 + 0x68));
    FUN_0043652c(*(undefined4 *)(iVar2 + 0x14),local_c);
    iVar2 = FUN_0043b8dc(*(undefined4 *)(param_1 + 0x68));
    FUN_00436648(*(undefined4 *)(iVar2 + 0x14),0);
    iVar2 = param_1 + 0x48;
    uVar7 = FUN_0043b8dc(*(undefined4 *)(param_1 + 0x68));
    FUN_00436eac(uVar7,local_34);
    puVar12 = local_34;
    uVar7 = FUN_0043b8dc(*(undefined4 *)(param_1 + 0x68));
    FUN_0043679c(uVar7,puVar12,*(undefined4 *)(param_1 + 0x44),iVar2);
    piVar6 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
    *(int **)(param_1 + 0x6c) = piVar6;
    (**(code **)(*piVar6 + 0x34))(piVar6,*(int *)(param_1 + 0x54) - *(int *)(param_1 + 0x4c));
    (**(code **)(**(int **)(param_1 + 0x6c) + 0x40))
              (*(int **)(param_1 + 0x6c),*(int *)(param_1 + 0x50) - *(int *)(param_1 + 0x48));
    iVar2 = FUN_0043b8dc(*(undefined4 *)(param_1 + 0x6c));
    *(undefined4 *)(iVar2 + 0x20) = 0xcc0020;
    iVar2 = FUN_0043b8dc(*(undefined4 *)(param_1 + 0x6c));
    FUN_0043652c(*(undefined4 *)(iVar2 + 0x14),local_c);
    iVar2 = FUN_0043b8dc(*(undefined4 *)(param_1 + 0x6c));
    FUN_00436648(*(undefined4 *)(iVar2 + 0x14),0);
  }
  if (local_5 != '\0') {
    FUN_0040477c(param_1);
    *in_FS_OFFSET = uStack_50;
  }
  return param_1;
}

