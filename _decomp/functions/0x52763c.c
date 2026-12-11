// rea decompile_all
// name: FUN_0052763c
// address: 0x52763c
// body: available
// range: 0x52763c-0x5279cf inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0052763c(int *param_1,int *param_2,int *param_3,int param_4,int param_5,int *param_6)

{
  byte *pbVar1;
  byte *pbVar2;
  char cVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  int local_64;
  int local_60;
  int iStack_5c;
  int iStack_58;
  int local_54;
  int local_50;
  int iStack_4c;
  int iStack_48;
  int local_44;
  int local_40;
  uint local_3c;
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
  int local_c;
  int local_8;
  
  local_64 = *param_2;
  local_60 = param_2[1];
  iStack_5c = param_2[2];
  iStack_58 = param_2[3];
  local_54 = *param_1;
  local_50 = param_1[1];
  iStack_4c = param_1[2];
  iStack_48 = param_1[3];
  local_2c = FUN_0055aa68(param_4 + 0xc,0);
  local_2c = local_2c / (*(short *)(param_4 + 0x1e) + 1);
  uVar4 = FUN_0055aa68(&local_64,0);
  uVar5 = FUN_0055aa68(&local_54,0);
  uVar4 = FUN_0043da8c(uVar5,uVar4);
  iVar6 = (**(code **)(*param_3 + 0x20))();
  uVar4 = FUN_0043da8c(uVar4,(iVar6 - local_50) + -1);
  iVar6 = (**(code **)(*param_6 + 0x20))();
  iVar6 = FUN_0043da8c(uVar4,((iVar6 - local_60) - local_2c) + -1);
  if (*(short *)(param_4 + 0x1c) < 1) {
    iVar6 = FUN_0043da8c(iVar6,(local_2c - local_60) + -1);
  }
  uVar4 = FUN_0055aa54(&local_64,0);
  uVar5 = FUN_0055aa54(&local_54,0);
  local_28 = FUN_0043da8c(uVar5,uVar4);
  iVar7 = (**(code **)(*param_3 + 0x2c))();
  local_28 = FUN_0043da8c(local_28,(iVar7 - local_54) + -1);
  if (*(short *)(param_4 + 0x1c) < 1) {
    iVar7 = (**(code **)(*param_6 + 0x2c))();
    local_28 = FUN_0043da8c(local_28,(iVar7 - local_64) + -1);
  }
  if (*(short *)(param_4 + 0x1e) == 0) {
    FUN_0051584c(param_3,param_6,local_54,PTR_DAT_00786d20,0xff00ff,&local_64,local_50);
  }
  else {
    local_3c = local_3c & 0xffffff;
    iVar7 = (**(code **)(*param_6 + 0x20))();
    if (local_60 + iVar6 <= iVar7) {
      local_34 = local_50;
      local_38 = local_60;
      cVar3 = FUN_0043b9c8(param_3);
      if (cVar3 == '\a') {
        cVar3 = FUN_0050b4d0(param_6,&local_14,&local_1c);
        if (cVar3 != '\0') {
          cVar3 = FUN_0050b4d0(param_3,&local_8,&local_20);
          if ((cVar3 != '\0') && (-1 < iVar6)) {
            local_40 = iVar6 + 1;
            do {
              local_18 = local_1c * local_38 + local_14;
              local_c = local_20 * local_34 + local_8;
              local_10 = (local_38 + local_2c) * local_1c + local_14;
              local_30 = local_54;
              if (-1 < local_28) {
                local_44 = local_28 + 1;
                local_24 = 0;
                iVar6 = local_64;
                do {
                  local_3c = *(undefined4 *)(local_18 + (local_64 + local_24) * 4);
                  pbVar1 = (byte *)(local_c + local_30 * 4);
                  pbVar2 = (byte *)(local_18 + iVar6 * 4);
                  if ((*(int *)pbVar2 != 0xff00ff) && (*(char *)(local_10 + 2 + iVar6 * 4) != -1)) {
                    if (param_5 == 1) {
                      pbVar1[2] = (byte)(((uint)pbVar1[2] - (uint)pbVar2[2]) *
                                         (uint)*(byte *)(local_10 + 2 + iVar6 * 4) +
                                         (uint)pbVar2[2] * 0x100 >> 8);
                      pbVar1[1] = (byte)(((uint)pbVar1[1] - (uint)pbVar2[1]) *
                                         (uint)*(byte *)(local_10 + 1 + iVar6 * 4) +
                                         (uint)pbVar2[1] * 0x100 >> 8);
                      *pbVar1 = (byte)(((uint)*pbVar1 - (uint)*pbVar2) *
                                       (uint)*(byte *)(local_10 + iVar6 * 4) + (uint)*pbVar2 * 0x100
                                      >> 8);
                      pbVar1[3] = pbVar1[3] +
                                  (char)((0xff - (uint)pbVar1[3]) *
                                         (0xff - (uint)*(byte *)(local_10 + 2 + iVar6 * 4)) >> 8);
                    }
                    else {
                      iVar7 = FUN_0043da8c(*(byte *)(local_10 + 2 + iVar6 * 4) + 100,0xff);
                      pbVar1[2] = (byte)(iVar7 * ((uint)pbVar1[2] - (uint)pbVar2[2]) +
                                         (uint)pbVar2[2] * 0x100 >> 8);
                      iVar7 = FUN_0043da8c(*(byte *)(local_10 + 1 + iVar6 * 4) + 100,0xff);
                      pbVar1[1] = (byte)(iVar7 * ((uint)pbVar1[1] - (uint)pbVar2[1]) +
                                         (uint)pbVar2[1] * 0x100 >> 8);
                      iVar7 = FUN_0043da8c(*(byte *)(local_10 + iVar6 * 4) + 100,0xff);
                      *pbVar1 = (byte)(iVar7 * ((uint)*pbVar1 - (uint)*pbVar2) +
                                       (uint)*pbVar2 * 0x100 >> 8);
                      pbVar1[3] = pbVar1[3] +
                                  (char)((0xff - (uint)pbVar1[3]) *
                                         (0xff - (uint)*(byte *)(local_10 + 2 + iVar6 * 4)) >> 8);
                    }
                  }
                  local_30 = local_30 + 1;
                  iVar6 = iVar6 + 1;
                  local_24 = local_24 + 1;
                  local_44 = local_44 + -1;
                } while (local_44 != 0);
              }
              local_34 = local_34 + 1;
              local_38 = local_38 + 1;
              local_40 = local_40 + -1;
            } while (local_40 != 0);
          }
        }
      }
    }
  }
  return;
}

