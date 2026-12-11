// rea decompile_all
// name: FUN_0051a854
// address: 0x51a854
// body: available
// range: 0x51a854-0x51aaae inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0051a854(int *param_1,int *param_2,int *param_3,byte param_4,int *param_5)

{
  byte *pbVar1;
  byte *pbVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  byte bVar6;
  uint uVar7;
  uint uVar8;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c [2];
  int local_24 [2];
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  local_c = *param_5;
  local_8 = param_5[1];
  local_4c = *param_2;
  local_48 = param_2[1];
  local_44 = param_2[2];
  local_40 = param_2[3];
  if (local_4c < 0) {
    local_c = local_c - local_4c;
    local_4c = 0;
  }
  if (local_c < 0) {
    local_4c = local_4c - local_c;
    local_c = 0;
  }
  if (local_48 < 0) {
    local_8 = local_8 - local_48;
    local_48 = 0;
  }
  if (local_8 < 0) {
    local_48 = local_48 - local_8;
    local_8 = 0;
  }
  iVar4 = FUN_0055aa54(&local_4c,1);
  iVar5 = (**(code **)(*param_1 + 0x2c))();
  if (iVar5 < local_4c + iVar4) {
    iVar4 = (**(code **)(*param_1 + 0x2c))();
    iVar4 = iVar4 - local_4c;
    local_44 = local_4c + iVar4;
  }
  iVar5 = (**(code **)(*param_3 + 0x2c))();
  if (iVar5 < local_c + iVar4) {
    iVar4 = (**(code **)(*param_3 + 0x2c))();
    iVar4 = iVar4 - local_c;
    local_44 = local_4c + iVar4;
  }
  if (0 < iVar4) {
    iVar4 = FUN_0055aa68(&local_4c,1);
    iVar5 = (**(code **)(*param_1 + 0x20))();
    if (iVar5 < local_48 + iVar4) {
      iVar4 = (**(code **)(*param_1 + 0x20))();
      iVar4 = iVar4 - local_48;
      local_40 = local_48 + iVar4;
    }
    iVar5 = (**(code **)(*param_3 + 0x20))();
    if (iVar5 < local_8 + iVar4) {
      iVar4 = (**(code **)(*param_3 + 0x20))();
      iVar4 = iVar4 - local_8;
      local_40 = local_48 + iVar4;
    }
    if (0 < iVar4) {
      local_18 = local_8;
      cVar3 = FUN_0050b4d0(param_3,local_24,&local_30);
      if (cVar3 != '\0') {
        cVar3 = FUN_0050b4d0(param_1,local_2c,&local_34);
        if (cVar3 != '\0') {
          if (local_48 <= local_40 + -1) {
            local_38 = ((local_40 + -1) - local_48) + 1;
            local_10 = local_48;
            do {
              local_1c = local_c;
              if (local_4c <= local_44 + -1) {
                local_3c = ((local_44 + -1) - local_4c) + 1;
                local_14 = local_4c;
                do {
                  pbVar1 = (byte *)(local_30 * local_18 + local_24[0] + local_1c * 4);
                  pbVar2 = (byte *)(local_34 * local_10 + local_2c[0] + local_14 * 4);
                  if (pbVar1[3] != 0) {
                    uVar7 = (uint)pbVar1[3] * (uint)param_4;
                    uVar8 = uVar7 >> 8;
                    bVar6 = (byte)(uVar7 >> 8);
                    pbVar2[2] = (byte)((0xff - (uint)bVar6) * (uint)pbVar2[2] + pbVar1[2] * uVar8 >>
                                      8);
                    pbVar2[1] = (byte)((0xff - (uint)bVar6) * (uint)pbVar2[1] + pbVar1[1] * uVar8 >>
                                      8);
                    *pbVar2 = (byte)((0xff - (uint)bVar6) * (uint)*pbVar2 + *pbVar1 * uVar8 >> 8);
                  }
                  local_1c = local_1c + 1;
                  local_14 = local_14 + 1;
                  local_3c = local_3c + -1;
                } while (local_3c != 0);
              }
              local_18 = local_18 + 1;
              local_10 = local_10 + 1;
              local_38 = local_38 + -1;
            } while (local_38 != 0);
          }
        }
      }
    }
  }
  return;
}

