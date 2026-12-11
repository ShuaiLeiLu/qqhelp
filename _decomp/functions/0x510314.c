// rea decompile_all
// name: FUN_00510314
// address: 0x510314
// body: available
// range: 0x510314-0x5105cc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00510314(int *param_1,int *param_2,int *param_3,int param_4,undefined4 param_5,int *param_6
                 )

{
  byte *pbVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int local_6c;
  int local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  uint local_54;
  uint local_50;
  byte local_4a;
  char local_49;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int *local_c;
  int *local_8;
  
  iVar3 = *param_6;
  iVar4 = param_6[1];
  local_64 = param_6[2];
  local_60 = param_6[3];
  local_14 = *param_3;
  local_10 = param_3[1];
  local_3c = 0;
  local_40 = 0;
  if (iVar4 < 0) {
    local_68 = 0;
    local_1c = iVar4;
  }
  else {
    local_1c = 0;
    local_68 = iVar4;
  }
  if (iVar3 < 0) {
    local_6c = 0;
    local_18 = iVar3;
  }
  else {
    local_18 = 0;
    local_6c = iVar3;
  }
  local_c = param_2;
  local_8 = param_1;
  iVar3 = (**(code **)(*param_2 + 0x20))();
  if (iVar3 + -1 < local_60) {
    local_60 = (**(code **)(*local_c + 0x20))();
    local_60 = local_60 + -1;
  }
  iVar3 = (**(code **)(*local_c + 0x2c))();
  if (iVar3 + -1 < local_64) {
    local_64 = (**(code **)(*local_c + 0x2c))();
    local_64 = local_64 + -1;
  }
  local_28 = FUN_0055aa54(&local_6c,0);
  local_2c = (**(code **)(*local_8 + 0x2c))();
  local_2c = local_2c + -1;
  local_30 = (**(code **)(*local_8 + 0x20))();
  local_30 = local_30 + -1;
  iVar3 = (**(code **)(*local_8 + 0x20))();
  iVar3 = iVar3 - local_10;
  iVar4 = (**(code **)(*local_c + 0x20))();
  local_24 = FUN_0043da8c((iVar4 / 3) * 2 + -1,iVar3 + -1);
  local_49 = (char)(0xff / (longlong)local_24);
  local_4a = 0xff;
  uVar5 = FUN_00523998(param_5,(int)(0xff % (longlong)local_24));
  cVar2 = FUN_0050b4d0(local_c,&local_34,&local_44);
  if (cVar2 != '\0') {
    cVar2 = FUN_0050b4d0(local_8,&local_38,&local_48);
    if ((cVar2 != '\0') && (-1 < local_24)) {
      local_58 = local_24 + 1;
      local_20 = 0;
      do {
        iVar3 = local_20 + local_10;
        if (((iVar3 <= local_30) && (-1 < iVar3)) && (-1 < local_20 + local_68)) {
          local_3c = ((local_60 - local_20) - local_1c) * local_44 + local_34;
          iVar3 = iVar3 - local_1c;
          if (-1 < iVar3) {
            iVar4 = (**(code **)(*local_8 + 0x20))();
            if (iVar3 <= iVar4 + -1) {
              local_40 = (local_10 + local_20) * local_48 + local_38;
              iVar3 = local_14 - local_18;
              local_50 = (int)(((((local_24 - local_20) * 0xff) / local_24) * (uint)local_4a >> 9) *
                              (100 - param_4)) / 100 & 0xff;
              if (-1 < local_28) {
                local_5c = local_28 + 1;
                iVar4 = local_6c;
                do {
                  if (local_2c < iVar3) break;
                  if (-1 < iVar3) {
                    iVar6 = (**(code **)(*local_c + 0x2c))();
                    if (iVar4 <= iVar6 + -1) {
                      local_54 = *(uint *)(local_3c + iVar4 * 4);
                      if (local_54 != uVar5) {
                        pbVar1 = (byte *)(local_40 + iVar3 * 4);
                        pbVar1[2] = (byte)(((local_54 >> 0x10 & 0xff) - (uint)pbVar1[2]) * local_50
                                           + (uint)pbVar1[2] * 0x100 >> 8);
                        pbVar1[1] = (byte)(((local_54 >> 8 & 0xff) - (uint)pbVar1[1]) * local_50 +
                                           (uint)pbVar1[1] * 0x100 >> 8);
                        *pbVar1 = (byte)(((local_54 & 0xff) - (uint)*pbVar1) * local_50 +
                                         (uint)*pbVar1 * 0x100 >> 8);
                      }
                      iVar3 = iVar3 + 1;
                      iVar4 = iVar4 + 1;
                    }
                  }
                  local_5c = local_5c + -1;
                } while (local_5c != 0);
              }
              local_4a = local_4a - local_49;
            }
          }
        }
        local_20 = local_20 + 1;
        local_58 = local_58 + -1;
      } while (local_58 != 0);
    }
  }
  return;
}

