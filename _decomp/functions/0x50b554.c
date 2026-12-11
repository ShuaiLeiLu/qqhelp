// rea decompile_all
// name: FUN_0050b554
// address: 0x50b554
// body: available
// range: 0x50b554-0x50b7c2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0050b554(undefined4 param_1,undefined4 param_2,int *param_3,char param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int local_1c;
  int local_18;
  int local_14;
  
  local_14 = 0;
  if (param_4 == '\0') {
    iVar1 = FUN_0055aa54(param_3,0);
    iVar2 = (int)(iVar1 - 3U) >> 1;
    if (iVar2 < 0) {
      iVar2 = iVar2 + (uint)((iVar1 - 3U & 1) != 0);
    }
    iVar2 = iVar2 + *param_3;
    iVar1 = FUN_0055aa68(param_3,0);
    iVar3 = (int)(iVar1 - 6U) >> 1;
    if (iVar3 < 0) {
      iVar3 = iVar3 + (uint)((iVar1 - 6U & 1) != 0);
    }
    iVar1 = param_3[1];
    iVar4 = iVar2 + 3;
    if (iVar2 - iVar4 == 0 || iVar2 < iVar4) {
      local_18 = (iVar2 - iVar4) + -1;
      do {
        iVar5 = iVar3 + iVar1 + local_14;
        iVar2 = iVar3 + iVar1 + 3;
        if (iVar5 <= iVar2) {
          local_1c = (iVar2 - iVar5) + 1;
          do {
            FUN_00436e64(param_1,iVar4,iVar5,param_2);
            FUN_00436e64(param_1,iVar4,(iVar5 + 3) - local_14,param_2);
            iVar5 = iVar5 + 1;
            local_1c = local_1c + -1;
          } while (local_1c != 0);
        }
        local_14 = local_14 + 1;
        iVar4 = iVar4 + -1;
        local_18 = local_18 + 1;
      } while (local_18 != 0);
    }
  }
  else if (param_4 == '\x01') {
    iVar1 = FUN_0055aa54(param_3,0);
    iVar2 = (int)(iVar1 - 6U) >> 1;
    if (iVar2 < 0) {
      iVar2 = iVar2 + (uint)((iVar1 - 6U & 1) != 0);
    }
    iVar1 = iVar2 + *param_3 + -1;
    iVar2 = FUN_0055aa68(param_3,0);
    iVar3 = (int)(iVar2 - 3U) >> 1;
    if (iVar3 < 0) {
      iVar3 = iVar3 + (uint)((iVar2 - 3U & 1) != 0);
    }
    iVar2 = iVar3 + param_3[1] + -1;
    iVar3 = iVar3 + param_3[1] + 2;
    local_18 = iVar2 - iVar3;
    if (local_18 == 0 || iVar2 < iVar3) {
      local_18 = local_18 + -1;
      do {
        iVar2 = local_14;
        if (local_14 < 4) {
          do {
            FUN_00436e64(param_1,iVar1 + iVar2,iVar3,param_2);
            FUN_00436e64(param_1,(iVar1 - iVar2) + 7,iVar3,param_2);
            iVar2 = iVar2 + 1;
          } while (iVar2 != 4);
        }
        local_14 = local_14 + 1;
        iVar3 = iVar3 + -1;
        local_18 = local_18 + 1;
      } while (local_18 != 0);
    }
  }
  else if (param_4 == '\x02') {
    iVar1 = FUN_0055aa54(param_3,0);
    iVar2 = (int)(iVar1 - 3U) >> 1;
    if (iVar2 < 0) {
      iVar2 = iVar2 + (uint)((iVar1 - 3U & 1) != 0);
    }
    iVar2 = iVar2 + *param_3;
    iVar1 = FUN_0055aa68(param_3,0);
    iVar3 = (int)(iVar1 - 6U) >> 1;
    if (iVar3 < 0) {
      iVar3 = iVar3 + (uint)((iVar1 - 6U & 1) != 0);
    }
    iVar1 = param_3[1];
    if (iVar2 <= iVar2 + 3) {
      local_18 = ((iVar2 + 3) - iVar2) + 1;
      do {
        iVar5 = iVar3 + iVar1 + local_14;
        iVar4 = iVar3 + iVar1 + 3;
        if (iVar5 <= iVar4) {
          local_1c = (iVar4 - iVar5) + 1;
          do {
            FUN_00436e64(param_1,iVar2,iVar5,param_2);
            FUN_00436e64(param_1,iVar2,(iVar5 + 3) - local_14,param_2);
            iVar5 = iVar5 + 1;
            local_1c = local_1c + -1;
          } while (local_1c != 0);
        }
        local_14 = local_14 + 1;
        iVar2 = iVar2 + 1;
        local_18 = local_18 + -1;
      } while (local_18 != 0);
    }
  }
  else if (param_4 == '\x03') {
    iVar1 = FUN_0055aa54(param_3,0);
    iVar2 = (int)(iVar1 - 6U) >> 1;
    if (iVar2 < 0) {
      iVar2 = iVar2 + (uint)((iVar1 - 6U & 1) != 0);
    }
    iVar1 = iVar2 + *param_3 + -1;
    iVar2 = FUN_0055aa68(param_3,0);
    iVar3 = (int)(iVar2 - 3U) >> 1;
    if (iVar3 < 0) {
      iVar3 = iVar3 + (uint)((iVar2 - 3U & 1) != 0);
    }
    iVar2 = iVar3 + param_3[1] + -1;
    iVar3 = iVar3 + param_3[1] + 2;
    if (iVar2 <= iVar3) {
      local_18 = (iVar3 - iVar2) + 1;
      do {
        iVar3 = local_14;
        if (local_14 < 4) {
          do {
            FUN_00436e64(param_1,iVar1 + iVar3,iVar2,param_2);
            FUN_00436e64(param_1,(iVar1 - iVar3) + 7,iVar2,param_2);
            iVar3 = iVar3 + 1;
          } while (iVar3 != 4);
        }
        local_14 = local_14 + 1;
        iVar2 = iVar2 + 1;
        local_18 = local_18 + -1;
      } while (local_18 != 0);
    }
  }
  return;
}

