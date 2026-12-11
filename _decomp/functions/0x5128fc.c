// rea decompile_all
// name: FUN_005128fc
// address: 0x5128fc
// body: available
// range: 0x5128fc-0x512b42 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005128fc(int *param_1,int param_2,int param_3,int param_4,undefined4 param_5,
                 undefined4 param_6,int *param_7,int *param_8)

{
  char cVar1;
  undefined1 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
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
  int local_c;
  int *local_8;
  
  iVar3 = *param_7;
  iVar4 = param_7[1];
  local_50 = param_7[2];
  local_4c = param_7[3];
  local_34 = 0;
  local_38 = 0;
  if (iVar4 < 0) {
    local_54 = 0;
    local_18 = iVar4;
  }
  else {
    local_18 = 0;
    local_54 = iVar4;
  }
  if (iVar3 < 0) {
    local_58 = 0;
    local_14 = iVar3;
  }
  else {
    local_14 = 0;
    local_58 = iVar3;
  }
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  iVar3 = (**(code **)(*param_8 + 0x20))();
  if (iVar3 + -1 < local_4c) {
    local_4c = (**(code **)(*param_8 + 0x20))();
    local_4c = local_4c + -1;
  }
  iVar3 = (**(code **)(*param_8 + 0x2c))();
  if (iVar3 + -1 < local_50) {
    local_50 = (**(code **)(*param_8 + 0x2c))();
    local_50 = local_50 + -1;
  }
  iVar3 = FUN_0055aa68(&local_58,0);
  local_20 = FUN_0055aa54(&local_58,0);
  local_24 = (**(code **)(*local_8 + 0x2c))();
  local_24 = local_24 + -1;
  local_28 = (**(code **)(*local_8 + 0x20))();
  local_28 = local_28 + -1;
  cVar1 = FUN_0050b4d0(param_8,&local_2c,&local_3c);
  if (((cVar1 != '\0') && (cVar1 = FUN_0050b4d0(local_8,&local_30,&local_40), cVar1 != '\0')) &&
     (-1 < iVar3)) {
    local_44 = iVar3 + 1;
    local_1c = 0;
    do {
      iVar3 = local_1c + local_10;
      if (local_28 < iVar3) {
        return;
      }
      if ((-1 < iVar3) && (-1 < local_1c + local_54)) {
        local_34 = (local_1c + local_54) * local_3c + local_2c;
        iVar3 = iVar3 - local_18;
        if (-1 < iVar3) {
          iVar4 = (**(code **)(*local_8 + 0x20))();
          if (iVar4 + -1 < iVar3) {
            return;
          }
          local_38 = iVar3 * local_40 + local_30;
          iVar3 = local_c - local_14;
          if (-1 < local_20) {
            local_48 = local_20 + 1;
            iVar4 = local_58;
            do {
              if (local_24 < iVar3) break;
              if ((-1 < iVar3) && (iVar5 = (**(code **)(*param_8 + 0x2c))(), iVar4 <= iVar5 + -1)) {
                if (*(int *)(local_34 + iVar4 * 4) != param_4) {
                  uVar2 = FUN_00403500();
                  *(undefined1 *)(local_38 + 2 + iVar3 * 4) = uVar2;
                  uVar2 = FUN_00403500();
                  *(undefined1 *)(local_38 + 1 + iVar3 * 4) = uVar2;
                  uVar2 = FUN_00403500();
                  *(undefined1 *)(local_38 + iVar3 * 4) = uVar2;
                }
                iVar3 = iVar3 + 1;
                iVar4 = iVar4 + 1;
              }
              local_48 = local_48 + -1;
            } while (local_48 != 0);
          }
        }
      }
      local_1c = local_1c + 1;
      local_44 = local_44 + -1;
    } while (local_44 != 0);
  }
  return;
}

