// rea decompile_all
// name: FUN_004fd6d0
// address: 0x4fd6d0
// body: available
// range: 0x4fd6d0-0x4fda58 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_004fd6d0(int param_1,int param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  BOOL BVar6;
  uint uVar7;
  undefined4 local_10;
  undefined4 local_c;
  int local_8;
  
  local_8 = param_1;
  FUN_004fdb24(param_1,(int)*(short *)(param_2 + 8),(int)*(short *)(param_2 + 10),&local_10);
  iVar2 = FUN_004fadf0(local_8,1);
  iVar3 = FUN_004fd524(local_8,*(undefined4 *)(local_8 + 0x114));
  iVar4 = FUN_00530854(*(undefined4 *)(local_8 + 0x54),*(undefined4 *)(local_8 + 0xbc),1);
  uVar7 = (iVar2 - iVar3) + iVar4;
  iVar2 = (int)uVar7 >> 1;
  if (iVar2 < 0) {
    iVar2 = iVar2 + (uint)((uVar7 & 1) != 0);
  }
  iVar3 = FUN_004fd524(local_8,*(undefined4 *)(local_8 + 0x114));
  cVar1 = FUN_0055a91c(local_c,iVar2,iVar3 + iVar2);
  if (cVar1 != '\0') {
    iVar2 = FUN_00530800(*(undefined4 *)(local_8 + 0x54),*(undefined4 *)(local_8 + 0xbc),1);
    iVar3 = GetSystemMetrics(0x31);
    iVar2 = iVar2 + iVar3;
    uVar5 = FUN_00530800(*(undefined4 *)(local_8 + 0x54),*(undefined4 *)(local_8 + 0xbc),1);
    cVar1 = FUN_0055a91c(local_10,uVar5,iVar2);
    if (cVar1 != '\0') {
      FUN_004fda5c(local_8,3,1);
      return 3;
    }
    cVar1 = FUN_004fcddc(local_8);
    uVar7 = (uint)(cVar1 != '\0');
    cVar1 = FUN_004fce04(local_8);
    if (cVar1 != '\0') {
      uVar7 = uVar7 + 1;
    }
    cVar1 = FUN_004fce18(local_8);
    if ((cVar1 != '\0') || (BVar6 = IsIconic(*(HWND *)(local_8 + 0x54)), BVar6 != 0)) {
      uVar7 = uVar7 + 1;
    }
    cVar1 = FUN_004fcdf0(local_8);
    if (cVar1 != '\0') {
      uVar7 = uVar7 + 1;
    }
    iVar2 = FUN_004fd5dc(local_10);
    if ((iVar2 < 1) || ((int)uVar7 < iVar2)) {
      return 2;
    }
    if (iVar2 == 1) {
      cVar1 = FUN_004fcddc(local_8);
      if (cVar1 != '\0') {
        cVar1 = FUN_004fafcc(local_8);
        if (cVar1 == '\0') {
          return 0;
        }
        FUN_004fda5c(local_8,0x14,1);
        return 0x14;
      }
    }
    else if (iVar2 == 2) {
      cVar1 = FUN_004fce04(local_8);
      if (cVar1 != '\0') {
        cVar1 = FUN_004faffc(local_8);
        if ((cVar1 == '\0') && (cVar1 = FUN_004fb058(local_8), cVar1 == '\0')) {
          FUN_004fda5c(local_8,2,1);
          return 2;
        }
        FUN_004fda5c(local_8,9,1);
        return 9;
      }
      cVar1 = FUN_004fce18(local_8);
      if ((cVar1 != '\0') || (BVar6 = IsIconic(*(HWND *)(local_8 + 0x54)), BVar6 != 0)) {
        cVar1 = FUN_004fb034(local_8);
        if (cVar1 == '\0') {
          FUN_004fda5c(local_8,2,1);
          return 2;
        }
        FUN_004fda5c(local_8,8,1);
        return 8;
      }
      cVar1 = FUN_004fcdf0(local_8);
      if (cVar1 != '\0') {
        FUN_004fda5c(local_8,0x15,1);
        return 0x15;
      }
    }
    else if (iVar2 == 3) {
      cVar1 = FUN_004fce18(local_8);
      if ((cVar1 != '\0') || (BVar6 = IsIconic(*(HWND *)(local_8 + 0x54)), BVar6 != 0)) {
        BVar6 = IsIconic(*(HWND *)(local_8 + 0x54));
        if (BVar6 != 0) {
          FUN_004fda5c(local_8,8,1);
          return 8;
        }
        cVar1 = FUN_004fb034(local_8);
        if (cVar1 == '\0') {
          FUN_004fda5c(local_8,2,1);
          return 2;
        }
        FUN_004fda5c(local_8,8,1);
        return 8;
      }
      cVar1 = FUN_004fcdf0(local_8);
      if (cVar1 != '\0') {
        FUN_004fda5c(local_8,0x15,1);
        return 0x15;
      }
    }
    else if (((iVar2 == 4) && (cVar1 = FUN_004fcdf0(local_8), cVar1 != '\0')) &&
            (cVar1 = FUN_004fce04(local_8), cVar1 != '\0')) {
      FUN_004fda5c(local_8,0x15,1);
      return 0x15;
    }
  }
  BVar6 = IsZoomed(*(HWND *)(local_8 + 0x54));
  if ((BVar6 == 0) || (cVar1 = FUN_004fdb6c(local_8,param_2), cVar1 == '\0')) {
    uVar5 = *(undefined4 *)(param_2 + 0xc);
  }
  else {
    uVar5 = 0xffffffff;
  }
  return uVar5;
}

