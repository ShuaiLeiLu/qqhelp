// rea decompile_all
// name: FUN_00474e00
// address: 0x474e00
// body: available
// range: 0x474e00-0x475153 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00474e00(int *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int local_24;
  int local_1c;
  int local_18;
  int local_14;
  
  if ((*(char *)((int)param_1 + 0x231) != '\0') && (*(int *)(DAT_0078af2c + 0x44) != 0)) {
    local_24 = 0;
    if (*(char *)((int)param_1 + 0x231) == '\x02') {
      iVar1 = FUN_00474818(*(undefined4 *)(DAT_0078af2c + 0x44));
      local_24 = *(int *)(iVar1 + 4);
    }
    else if ((*(char *)((int)param_1 + 0x231) == '\x03') && (*(int *)(DAT_0078af30 + 0x68) != 0)) {
      iVar1 = FUN_00474818(*(undefined4 *)(DAT_0078af30 + 0x68));
      local_24 = *(int *)(iVar1 + 4);
    }
    else if (*(char *)((int)param_1 + 0x231) == '\x01') {
      iVar1 = FUN_004782d0(DAT_0078af30,0);
      local_24 = *(int *)(iVar1 + 4);
    }
    iVar1 = FUN_00474818(param_1);
    iVar1 = *(int *)(iVar1 + 4);
    local_14 = FUN_004782e4(DAT_0078af30);
    if (-1 < local_14 + -1) {
      iVar8 = 0;
      do {
        iVar2 = FUN_004782d0(DAT_0078af30,iVar8);
        if ((*(int *)(iVar2 + 4) == local_24) && (local_24 != iVar1)) {
          iVar2 = FUN_004782e4(DAT_0078af30);
          if (-1 < iVar2 + -1) {
            local_1c = 0;
            do {
              iVar3 = FUN_004782d0(DAT_0078af30,local_1c);
              if (*(int *)(iVar3 + 4) == iVar1) {
                if ((char)param_1[0x8c] == '\x04') {
                  iVar3 = param_1[0x13];
                  FUN_004782d0(DAT_0078af30,iVar8);
                  iVar4 = FUN_00477fd4();
                  FUN_004782d0(DAT_0078af30,iVar8);
                  iVar5 = FUN_00477fb8();
                  iVar6 = iVar5 - iVar3 >> 1;
                  if (iVar6 < 0) {
                    iVar6 = iVar6 + (uint)((iVar5 - iVar3 & 1U) != 0);
                  }
                  FUN_004782d0(DAT_0078af30,iVar8);
                  iVar3 = FUN_00477fa0();
                  FUN_004782d0(DAT_0078af30,iVar8);
                  iVar5 = FUN_00477fec();
                  iVar7 = iVar5 - param_1[0x12] >> 1;
                  if (iVar7 < 0) {
                    iVar7 = iVar7 + (uint)((iVar5 - param_1[0x12] & 1U) != 0);
                  }
                  (**(code **)(*param_1 + 0x84))(param_1,iVar3 + iVar7,iVar4 + iVar6);
                }
                else if ((char)param_1[0x8c] == '\x06') {
                  iVar3 = param_1[0x13];
                  FUN_004782d0(DAT_0078af30,iVar8);
                  iVar4 = FUN_00477fd4();
                  FUN_004782d0(DAT_0078af30,iVar8);
                  iVar5 = FUN_00477fb8();
                  iVar6 = iVar5 - iVar3 >> 1;
                  if (iVar6 < 0) {
                    iVar6 = iVar6 + (uint)((iVar5 - iVar3 & 1U) != 0);
                  }
                  FUN_004782d0(DAT_0078af30,iVar8);
                  iVar3 = FUN_00477fa0();
                  FUN_004782d0(DAT_0078af30,iVar8);
                  iVar5 = FUN_00477fec();
                  iVar7 = iVar5 - param_1[0x12] >> 1;
                  if (iVar7 < 0) {
                    iVar7 = iVar7 + (uint)((iVar5 - param_1[0x12] & 1U) != 0);
                  }
                  (**(code **)(*param_1 + 0x84))(param_1,iVar3 + iVar7,iVar4 + iVar6);
                }
                else {
                  FUN_004782d0(DAT_0078af30,iVar8);
                  iVar4 = FUN_00477fa0();
                  iVar3 = param_1[0x10];
                  FUN_004782d0(DAT_0078af30,local_1c);
                  iVar5 = FUN_00477fa0();
                  iVar5 = (iVar4 + iVar3) - iVar5;
                  FUN_004782d0(DAT_0078af30,iVar8);
                  iVar3 = FUN_00477fa0();
                  FUN_004782d0(DAT_0078af30,iVar8);
                  iVar4 = FUN_00477fec();
                  if (iVar3 + iVar4 < param_1[0x12] + iVar5) {
                    FUN_004782d0(DAT_0078af30,iVar8);
                    iVar3 = FUN_00477fa0();
                    FUN_004782d0(DAT_0078af30,iVar8);
                    iVar4 = FUN_00477fec();
                    iVar5 = (iVar3 + iVar4) - param_1[0x12];
                  }
                  FUN_004782d0(DAT_0078af30,iVar8);
                  local_18 = FUN_00477fd4();
                  local_18 = local_18 + param_1[0x11];
                  FUN_004782d0(DAT_0078af30,local_1c);
                  iVar3 = FUN_00477fd4();
                  local_18 = local_18 - iVar3;
                  FUN_004782d0(DAT_0078af30,iVar8);
                  iVar3 = FUN_00477fd4();
                  FUN_004782d0(DAT_0078af30,iVar8);
                  iVar4 = FUN_00477fb8();
                  if (iVar3 + iVar4 < local_18 + param_1[0x13]) {
                    FUN_004782d0(DAT_0078af30,iVar8);
                    iVar3 = FUN_00477fd4();
                    FUN_004782d0(DAT_0078af30,iVar8);
                    iVar4 = FUN_00477fb8();
                    local_18 = (iVar3 + iVar4) - param_1[0x13];
                  }
                  (**(code **)(*param_1 + 0x84))(param_1,iVar5,local_18,param_1[0x13],param_1[0x12])
                  ;
                }
              }
              local_1c = local_1c + 1;
              iVar2 = iVar2 + -1;
            } while (iVar2 != 0);
          }
        }
        iVar8 = iVar8 + 1;
        local_14 = local_14 + -1;
      } while (local_14 != 0);
    }
  }
  return;
}

