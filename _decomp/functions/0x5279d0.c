// rea decompile_all
// name: FUN_005279d0
// address: 0x5279d0
// body: available
// range: 0x5279d0-0x527c4e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005279d0(int *param_1,int param_2,int param_3,int param_4,int *param_5,int *param_6)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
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
  int local_c;
  int local_8;
  
  local_44 = *param_6;
  local_40 = param_6[1];
  local_3c = param_6[2];
  local_38 = param_6[3];
  if (local_40 < 0) {
    local_40 = 0;
  }
  local_c = param_3;
  local_8 = param_2;
  iVar2 = (**(code **)(*param_1 + 0x20))();
  if (iVar2 + -1 < local_38) {
    local_38 = (**(code **)(*param_1 + 0x20))();
    local_38 = local_38 + -1;
  }
  if (local_44 < 0) {
    local_44 = 0;
  }
  iVar2 = (**(code **)(*param_1 + 0x2c))();
  if (iVar2 + -1 < local_3c) {
    local_3c = (**(code **)(*param_1 + 0x2c))();
    local_3c = local_3c + -1;
  }
  iVar2 = FUN_0055aa68(&local_44,0);
  local_2c = FUN_0055aa54(&local_44,0);
  cVar1 = FUN_0050b4d0(param_1,&local_10,&local_20);
  if ((cVar1 != '\0') &&
     (cVar1 = FUN_0050b4d0(*(undefined4 *)(param_4 + 0x4c),&local_14,&local_24), cVar1 != '\0')) {
    if (((char)param_5[0xc] == '\x02') && (*param_5 != 0)) {
      if (-1 < iVar2) {
        local_30 = iVar2 + 1;
        local_28 = 0;
        do {
          iVar6 = local_28 + local_c;
          iVar2 = (**(code **)(*(int *)*param_5 + 0x20))();
          if (((param_5[3] + iVar6 < iVar2) && (-1 < param_5[3] + iVar6)) &&
             ((iVar2 = (**(code **)(**(int **)(param_4 + 0x4c) + 0x20))(), iVar6 <= iVar2 + -1 &&
              (-1 < iVar6)))) {
            local_1c = (local_28 + local_40) * local_20 + local_10;
            local_18 = local_24 * iVar6 + local_14;
            if (-1 < local_2c) {
              local_34 = local_2c + 1;
              iVar2 = 0;
              do {
                iVar5 = local_8 + iVar2;
                iVar3 = (**(code **)(**(int **)(param_4 + 0x4c) + 0x2c))();
                if (((iVar5 <= iVar3 + -1) && (-1 < iVar5)) &&
                   ((*(int *)(local_1c + (local_44 + iVar2) * 4) == 0xff00ff &&
                    ((iVar3 = (**(code **)(*(int *)*param_5 + 0x2c))(), param_5[2] + iVar5 < iVar3
                     && (-1 < param_5[2] + iVar5)))))) {
                  uVar4 = FUN_00522d20(*param_5,param_5[2] + iVar5,param_5[3] + iVar6);
                  *(undefined4 *)(local_18 + iVar5 * 4) = uVar4;
                }
                iVar2 = iVar2 + 1;
                local_34 = local_34 + -1;
              } while (local_34 != 0);
            }
          }
          local_28 = local_28 + 1;
          local_30 = local_30 + -1;
        } while (local_30 != 0);
      }
    }
    else if ((param_5[1] != 0xff00ff) && (-1 < iVar2)) {
      local_30 = iVar2 + 1;
      local_28 = 0;
      do {
        iVar6 = local_28 + local_c;
        iVar2 = (**(code **)(**(int **)(param_4 + 0x4c) + 0x20))();
        if ((iVar6 <= iVar2 + -1) && (-1 < iVar6)) {
          local_1c = (local_28 + local_40) * local_20 + local_10;
          local_18 = local_24 * iVar6 + local_14;
          if (-1 < local_2c) {
            local_34 = local_2c + 1;
            iVar2 = 0;
            do {
              iVar3 = local_8 + iVar2;
              iVar6 = (**(code **)(**(int **)(param_4 + 0x4c) + 0x2c))();
              if (((iVar3 <= iVar6 + -1) && (-1 < iVar3)) &&
                 (*(int *)(local_1c + (local_44 + iVar2) * 4) == 0xff00ff)) {
                *(int *)(local_18 + iVar3 * 4) = param_5[1];
              }
              iVar2 = iVar2 + 1;
              local_34 = local_34 + -1;
            } while (local_34 != 0);
          }
        }
        local_28 = local_28 + 1;
        local_30 = local_30 + -1;
      } while (local_30 != 0);
    }
  }
  return;
}

