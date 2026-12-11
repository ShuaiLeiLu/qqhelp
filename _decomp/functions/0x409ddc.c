// rea decompile_all
// name: FUN_00409ddc
// address: 0x409ddc
// body: available
// range: 0x4098b0-0x40996d inclusive
// range: 0x409ddc-0x409e12 inclusive
// range: 0x409e14-0x409e29 inclusive
// range: 0x409e2c-0x409e54 inclusive
// range: 0x409e58-0x409e89 inclusive
// range: 0x409e8c-0x409efe inclusive
// range: 0x409f00-0x409f4c inclusive
// range: 0x409f50-0x409f7d inclusive
// range: 0x409f80-0x409f8f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_00409ddc(undefined4 *param_1)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  int *piVar4;
  BOOL BVar5;
  uint uVar6;
  undefined4 *puVar7;
  uint uVar8;
  int iVar9;
  int *local_2c;
  undefined1 local_28 [12];
  uint local_1c;
  DWORD DStack_18;
  
  puVar7 = (undefined4 *)param_1[-1];
  if (((uint)puVar7 & 7) != 0) {
    if (((uint)puVar7 & 5) != 0) {
      if (((uint)puVar7 & 3) != 0) {
        return -1;
      }
      FUN_004097f0();
      local_2c = param_1 + -4;
      iVar3 = *local_2c;
      piVar4 = (int *)param_1[-3];
      if ((*(byte *)(param_1 + -1) & 8) == 0) {
        BVar5 = VirtualFree(local_2c,0,0x8000);
        if (BVar5 == 0) {
          iVar9 = -1;
        }
        else {
          iVar9 = 0;
        }
      }
      else {
        uVar8 = param_1[-1] & 0xfffffff0;
        iVar9 = 0;
        while( true ) {
          VirtualQuery(local_2c,(PMEMORY_BASIC_INFORMATION)local_28,0x1c);
          BVar5 = VirtualFree(local_2c,0,0x8000);
          if (BVar5 == 0) break;
          if (uVar8 <= local_1c) goto LAB_00409945;
          uVar8 = uVar8 - local_1c;
          local_2c = (int *)((int)local_2c + local_1c);
        }
        iVar9 = -1;
      }
LAB_00409945:
      if (iVar9 == 0) {
        *piVar4 = iVar3;
        *(int **)(iVar3 + 4) = piVar4;
      }
      DAT_0078a870 = 0;
      return iVar9;
    }
    goto LAB_00409e95;
  }
  pcVar2 = (char *)*puVar7;
  if (DAT_0078804d != '\0') {
    while( true ) {
      LOCK();
      cVar1 = *pcVar2;
      if (cVar1 == '\0') {
        *pcVar2 = '\x01';
      }
      UNLOCK();
      if (cVar1 == '\0') break;
      Sleep(0);
      LOCK();
      cVar1 = *pcVar2;
      if (cVar1 == '\0') {
        *pcVar2 = '\x01';
      }
      UNLOCK();
      if (cVar1 == '\0') break;
      Sleep(1);
    }
  }
  piVar4 = puVar7 + 5;
  *piVar4 = *piVar4 + -1;
  iVar3 = puVar7[4];
  if (*piVar4 != 0) {
    puVar7[4] = param_1;
    param_1[-1] = iVar3 + 1;
    if (iVar3 == 0) {
      iVar3 = *(int *)(pcVar2 + 8);
      puVar7[3] = pcVar2;
      puVar7[2] = iVar3;
      *(undefined4 **)(iVar3 + 0xc) = puVar7;
      *(undefined4 **)(pcVar2 + 8) = puVar7;
      *pcVar2 = '\0';
      return 0;
    }
    *pcVar2 = '\0';
    return 0;
  }
  if (iVar3 == 0) {
LAB_00409e43:
    pcVar2[0x14] = '\0';
    pcVar2[0x15] = '\0';
    pcVar2[0x16] = '\0';
    pcVar2[0x17] = '\0';
  }
  else {
    iVar3 = puVar7[3];
    iVar9 = puVar7[2];
    *(int *)(iVar3 + 8) = iVar9;
    *(int *)(iVar9 + 0xc) = iVar3;
    if (*(undefined4 **)(pcVar2 + 0x18) == puVar7) goto LAB_00409e43;
  }
  *pcVar2 = '\0';
  param_1 = puVar7;
  puVar7 = (undefined4 *)puVar7[-1];
LAB_00409e95:
  uVar8 = (uint)puVar7 & 0xfffffff0;
  if (DAT_0078804d != '\0') {
    FUN_00409600();
  }
  uVar6 = *(uint *)((uVar8 - 4) + (int)param_1);
  if ((*(uint *)((uVar8 - 4) + (int)param_1) & 1) == 0) {
    *(uint *)((uVar8 - 4) + (int)param_1) = uVar6 | 8;
  }
  else {
    iVar3 = uVar8 + (int)param_1;
    uVar6 = uVar6 & 0xfffffff0;
    uVar8 = uVar8 + uVar6;
    if (0xb2f < uVar6) {
      FUN_00409638(iVar3);
    }
  }
  if ((*(byte *)(param_1 + -1) & 8) != 0) {
    uVar6 = param_1[-2];
    param_1 = (undefined4 *)((int)param_1 - uVar6);
    uVar8 = uVar8 + uVar6;
    if (0xb2f < uVar6) {
      FUN_00409638(param_1);
    }
  }
  if (uVar8 != 0x13ffe0) {
    param_1[-1] = uVar8 + 3;
    *(uint *)((uVar8 - 8) + (int)param_1) = uVar8;
    FUN_00409678(param_1,uVar8);
    DAT_007887e0 = 0;
    return 0;
  }
  if (DAT_007887e8 == 0x13ffe0) {
    iVar3 = param_1[-4];
    piVar4 = (int *)param_1[-3];
    *(int **)(iVar3 + 4) = piVar4;
    *piVar4 = iVar3;
    DAT_007887e0 = 0;
    DStack_18 = 0x409f45;
    BVar5 = VirtualFree(param_1 + -4,0,0x8000);
    return -(uint)(BVar5 == 0);
  }
  FUN_004096d8();
  param_1[0x4fff7] = 2;
  DAT_007887e8 = 0x13ffe0;
  DAT_007887e4 = param_1 + 0x4fff8;
  DAT_007887e0 = 0;
  return 0;
}

