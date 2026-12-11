// rea decompile_all
// name: FUN_004db140
// address: 0x4db140
// body: available
// range: 0x4db140-0x4db4f5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_004db140(int param_1,HWND param_2,int param_3,DWORD param_4)

{
  char cVar1;
  short sVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  undefined4 uVar6;
  bool bVar7;
  byte local_244 [256];
  byte local_144 [256];
  tagRECT local_44;
  undefined1 local_34 [4];
  int local_30;
  uint local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  HDC local_10;
  undefined4 local_c;
  int local_8;
  
  local_c = 0;
  local_8 = param_3;
  if (DAT_0077adcc == -1) {
    local_c = FUN_004e5c34(param_1,param_2,0x202,&param_4,param_3);
  }
  else {
    if ((((*(int *)(*(int *)(param_1 + 0x6c) + 0x44) != 0) ||
         (cVar1 = FUN_00404544(param_1,PTR_PTR_004d5874), cVar1 == '\0')) ||
        (*(char *)(param_1 + 0xc9) != '\0')) || (*(int *)(param_1 + 0x74) == -1)) {
      ReleaseCapture();
    }
    uVar6 = *(undefined4 *)(param_1 + 0x7c);
    param_4 = GetMessagePos();
    GetWindowRect(param_2,&local_44);
    local_18 = (int)(short)param_4;
    sVar2 = FUN_00408b00(param_4);
    local_14 = (int)sVar2;
    if (DAT_0077adb8 == 0) {
      uVar6 = *(undefined4 *)(param_1 + 0x7c);
      FUN_004d7c10(param_1,param_2,local_34);
    }
    else if (DAT_0077adb8 == 1) {
      uVar6 = *(undefined4 *)(param_1 + 0x80);
      FUN_004d7cb0(param_1,param_2,local_34);
    }
    if (DAT_0077adcc + 1U < 5) {
      KillTimer(param_2,DAT_0077addc);
      if (*(char *)(param_1 + 0x84) != '\0') {
        *(undefined1 *)(param_1 + 0x5c) = 1;
        FUN_004dacd0(param_2,DAT_0077add4,4,DAT_0077adb0);
        *(undefined1 *)(param_1 + 0x84) = 0;
      }
      *(undefined1 *)(param_1 + 0x5c) = 1;
      FUN_004dacd0(param_2,DAT_0077add4,8,0);
      *(undefined1 *)(param_1 + 0x5c) = 0;
      FUN_004da884(uVar6,local_34);
      FUN_00407c24(local_34,-local_44.left,-local_44.top);
      local_10 = GetWindowDC(param_2);
      FUN_004d9a50(uVar6,param_2,local_10,0xffffffff,0xffffffff,local_34);
      ReleaseDC(param_2,local_10);
    }
    else if (DAT_0077adcc == 5) {
      cVar1 = FUN_00404544(param_1,PTR_PTR_004d5874);
      if ((cVar1 != '\0') && (*(char *)(param_1 + 0xca) != '\0')) {
        FUN_004d7ef8(uVar6,local_34,&local_24,&local_1c);
        local_1c = local_14 - local_30;
        local_20 = FUN_004d7ad8(uVar6,0,0);
        if (local_20 < local_1c) {
          iVar3 = FUN_0055aa68(local_34,0);
          if ((int)(local_1c + local_24) < iVar3 - local_20) {
            uVar4 = FUN_0055aa68(local_34,0);
            iVar3 = (int)uVar4 >> 1;
            if (iVar3 < 0) {
              iVar3 = iVar3 + (uint)((uVar4 & 1) != 0);
            }
            iVar5 = (int)local_24 >> 1;
            if (iVar5 < 0) {
              iVar5 = iVar5 + (uint)((local_24 & 1) != 0);
            }
            if (iVar5 + local_1c < iVar3) {
              DAT_0077adb0 = 1;
            }
            else {
              DAT_0077adb0 = 3;
            }
          }
          else {
            DAT_0077adb0 = 4;
          }
        }
        else {
          DAT_0077adb0 = 0;
        }
      }
      if (*(char *)(param_1 + 0x84) != '\0') {
        *(undefined1 *)(param_1 + 0x5c) = 1;
        FUN_004dacd0(param_2,DAT_0077add4,4,DAT_0077adb0);
        *(undefined1 *)(param_1 + 0x84) = 0;
      }
      *(undefined1 *)(param_1 + 0x5c) = 1;
      FUN_004dacd0(param_2,DAT_0077add4,8,DAT_0077adb0);
      *(undefined1 *)(param_1 + 0x5c) = 0;
      FUN_004da884(uVar6,local_34);
      FUN_00407c24(local_34,-local_44.left,-local_44.top);
      local_10 = GetWindowDC(param_2);
      FUN_004d9a50(uVar6,param_2,local_10,0xffffffff,0xffffffff,local_34);
      ReleaseDC(param_2,local_10);
    }
    DAT_0077adcc = -1;
    DAT_0077adc0 = 0xffffffff;
    DAT_0077addc = 0;
    DAT_0077add4 = 0;
    DAT_0077adb8 = -1;
    if (local_8 != -1) {
      if (*(int *)(*(int *)(param_1 + 0x6c) + 0x44) == 0) {
        cVar1 = FUN_00404544(param_1,PTR_PTR_004d5874);
        if ((cVar1 == '\0') || (*(char *)(param_1 + 0xc9) != '\0')) {
          local_c = FUN_004e5c34(param_1,param_2,0x202,&param_4,local_8);
        }
      }
      else {
        FUN_004042fc(**(undefined4 **)(*(int *)(param_1 + 0x6c) + 0x44),local_144);
        bVar7 = local_144[0] == 0xffffffff;
        FUN_00403a3c(local_144,&DAT_004db4f8);
        if (!bVar7) {
          FUN_004042fc(**(undefined4 **)(*(int *)(param_1 + 0x6c) + 0x44),local_244);
          bVar7 = local_244[0] == 0xffffffff;
          FUN_00403a3c(local_244,&DAT_004db508);
          if (!bVar7) {
            local_c = FUN_004e5c34(param_1,param_2,0x202,&param_4,local_8);
          }
        }
      }
    }
  }
  return local_c;
}

