// rea decompile_all
// name: FUN_00618098
// address: 0x618098
// body: available
// range: 0x618098-0x6182ed inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00618098(int param_1)

{
  bool bVar1;
  char cVar2;
  char cVar3;
  uint uVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_18;
  int local_14;
  
  cVar2 = FUN_00615698(param_1);
  if ((cVar2 == '\0') && (*(char *)(param_1 + 0x34) != '\0')) {
    cVar2 = FUN_00618b34(*(undefined4 *)(param_1 + 0x38));
    local_30 = 0;
    uVar4 = FUN_006158e0(param_1,3);
    local_28 = (uVar4 & 0xffff) - 1;
    local_2c = 0;
    uVar4 = FUN_006158e0(param_1,4);
    uVar4 = uVar4 & 0xffff;
    local_24 = uVar4 - 1;
    bVar1 = true;
    while ((local_30 <= local_28 && (bVar1))) {
      if (-1 < local_24) {
        uVar8 = uVar4;
        iVar6 = local_2c;
        do {
          cVar3 = FUN_006166bc(param_1,local_30,iVar6);
          if (cVar3 != cVar2) {
            bVar1 = false;
            break;
          }
          iVar6 = iVar6 + 1;
          uVar8 = uVar8 - 1;
        } while (uVar8 != 0);
      }
      if (bVar1) {
        local_30 = local_30 + 1;
      }
    }
    bVar1 = true;
    while ((local_30 <= local_28 && (bVar1))) {
      if (-1 < local_24) {
        uVar8 = uVar4;
        iVar6 = local_2c;
        do {
          cVar3 = FUN_006166bc(param_1,local_28,iVar6);
          if (cVar3 != cVar2) {
            bVar1 = false;
            break;
          }
          iVar6 = iVar6 + 1;
          uVar8 = uVar8 - 1;
        } while (uVar8 != 0);
      }
      if (bVar1) {
        local_28 = local_28 + -1;
      }
    }
    if (local_30 <= local_28) {
      bVar1 = true;
      while ((local_2c <= local_24 && (bVar1))) {
        if (local_30 <= local_28) {
          iVar7 = (local_28 - local_30) + 1;
          iVar6 = local_30;
          do {
            cVar3 = FUN_006166bc(param_1,iVar6,local_2c);
            if (cVar3 != cVar2) {
              bVar1 = false;
              break;
            }
            iVar6 = iVar6 + 1;
            iVar7 = iVar7 + -1;
          } while (iVar7 != 0);
        }
        if (bVar1) {
          local_2c = local_2c + 1;
        }
      }
      bVar1 = true;
      while ((local_2c <= local_24 && (bVar1))) {
        if (local_30 <= local_28) {
          iVar7 = (local_28 - local_30) + 1;
          iVar6 = local_30;
          do {
            cVar3 = FUN_006166bc(param_1,iVar6,local_24);
            if (cVar3 != cVar2) {
              bVar1 = false;
              break;
            }
            iVar6 = iVar6 + 1;
            iVar7 = iVar7 + -1;
          } while (iVar7 != 0);
        }
        if (bVar1) {
          local_24 = local_24 + -1;
        }
      }
    }
    if ((local_28 < local_30) || (local_24 < local_2c)) {
      FUN_00615648(param_1);
    }
    else {
      iVar7 = (local_28 - local_30) + 1;
      iVar10 = (local_24 - local_2c) + 1;
      uVar5 = (undefined4)((longlong)iVar7 * (longlong)iVar10);
      iVar6 = FUN_00402ee0(uVar5,(int)((ulonglong)((longlong)iVar7 * (longlong)iVar10) >> 0x20));
      uVar4 = FUN_006158e0(param_1,3);
      local_18 = (uVar4 & 0xffff) * local_2c + *(int *)(param_1 + 0x18) + local_30;
      if (-1 < local_24 - local_2c) {
        iVar9 = iVar10;
        local_14 = iVar6;
        do {
          FUN_00403188(local_18,local_14,iVar7);
          uVar4 = FUN_006158e0(param_1,3);
          local_18 = local_18 + (uVar4 & 0xffff);
          local_14 = local_14 + iVar7;
          iVar9 = iVar9 + -1;
        } while (iVar9 != 0);
      }
      FUN_00615844(param_1);
      *(int *)(param_1 + 0x18) = iVar6;
      *(undefined4 *)(param_1 + 0x1c) = uVar5;
      *(short *)(param_1 + 0x25) = *(short *)(param_1 + 0x25) + (short)local_30;
      *(short *)(param_1 + 0x27) = *(short *)(param_1 + 0x27) + (short)local_2c;
      *(short *)(param_1 + 0x29) = (short)iVar7;
      *(short *)(param_1 + 0x2b) = (short)iVar10;
      FUN_00615884(param_1);
      FUN_0061589c(param_1);
    }
  }
  return;
}

