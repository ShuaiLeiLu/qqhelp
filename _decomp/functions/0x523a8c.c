// rea decompile_all
// name: FUN_00523a8c
// address: 0x523a8c
// body: available
// range: 0x523a8c-0x523bc1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00523a8c(int *param_1,undefined4 *param_2,undefined4 param_3,byte param_4,uint param_5)

{
  byte *pbVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  char cVar4;
  int iVar5;
  uint uVar6;
  undefined4 uVar7;
  uint uVar8;
  int local_28;
  int local_24;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  int *local_8;
  
  uVar2 = *param_2;
  uVar7 = param_2[1];
  uVar3 = param_2[2];
  local_28 = param_2[3];
  local_8 = param_1;
  iVar5 = (**(code **)(*param_1 + 0x20))();
  if (iVar5 < local_28) {
    local_28 = (**(code **)(*local_8 + 0x20))();
  }
  uVar6 = FUN_005239a0(param_3);
  cVar4 = FUN_0050b4d0(local_8,&local_c,&local_14);
  if (cVar4 != '\0') {
    local_1c = FUN_0043db50(0,uVar7);
    uVar7 = (**(code **)(*local_8 + 0x20))();
    iVar5 = FUN_0043da8c(uVar7,local_28);
    if (local_1c <= iVar5 + -1) {
      local_24 = ((iVar5 + -1) - local_1c) + 1;
      do {
        local_10 = local_14 * local_1c + local_c;
        local_18 = FUN_0043db50(0,uVar2);
        uVar7 = (**(code **)(*local_8 + 0x2c))();
        iVar5 = FUN_0043da8c(uVar7,uVar3);
        if (local_18 <= iVar5 + -1) {
          iVar5 = ((iVar5 + -1) - local_18) + 1;
          do {
            pbVar1 = (byte *)(local_10 + local_18 * 4);
            uVar8 = param_5 & 0xff;
            pbVar1[2] = pbVar1[2] -
                        (char)((int)(((uint)pbVar1[2] - ((uVar6 & 0xff0000) >> 0x10)) * uVar8) / 100
                              );
            pbVar1[1] = pbVar1[1] -
                        (char)((int)(((uint)pbVar1[1] - ((uVar6 & 0xff00) >> 8)) * uVar8) / 100);
            *pbVar1 = *pbVar1 - (char)((int)(((uint)*pbVar1 - (uVar6 & 0xff)) * uVar8) / 100);
            pbVar1[3] = param_4;
            local_18 = local_18 + 1;
            iVar5 = iVar5 + -1;
          } while (iVar5 != 0);
        }
        local_1c = local_1c + 1;
        local_24 = local_24 + -1;
      } while (local_24 != 0);
    }
  }
  return;
}

