// rea decompile_all
// name: FUN_004d6544
// address: 0x4d6544
// body: available
// range: 0x4d6544-0x4d68be inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004d6544(int *param_1,int *param_2,int *param_3,int param_4)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int local_4c;
  int local_48;
  int iStack_44;
  int iStack_40;
  int local_3c;
  int local_38;
  int iStack_34;
  int iStack_30;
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
  
  local_4c = *param_2;
  local_48 = param_2[1];
  iStack_44 = param_2[2];
  iStack_40 = param_2[3];
  local_3c = *param_1;
  local_38 = param_1[1];
  iStack_34 = param_1[2];
  iStack_30 = param_1[3];
  cVar1 = (**(code **)(**(int **)(*(int *)(param_4 + -4) + 0x4c) + 0x1c))();
  if (cVar1 == '\0') {
    if (*(char *)(param_4 + -8) != '\0') {
      if (*(int *)(param_4 + -0x24) + local_3c < 0) {
        local_3c = -*(int *)(param_4 + -0x24);
      }
      if (*(int *)(param_4 + -0x20) + local_38 < 0) {
        local_38 = -*(int *)(param_4 + -0x20);
      }
    }
    uVar2 = FUN_0055aa68(&local_4c,0);
    uVar3 = FUN_0055aa68(&local_3c,0);
    uVar2 = FUN_0043da8c(uVar3,uVar2);
    iVar4 = (**(code **)(**(int **)(*(int *)(param_4 + -4) + 0x4c) + 0x20))();
    uVar2 = FUN_0043da8c(uVar2,iVar4 - local_38);
    iVar4 = (**(code **)(*param_3 + 0x20))();
    iVar4 = FUN_0043da8c(uVar2,iVar4 - local_48);
    iVar4 = iVar4 + -1;
    if (-1 < iVar4) {
      uVar2 = FUN_0055aa54(&local_4c,0);
      uVar3 = FUN_0055aa54(&local_3c,0);
      local_24 = FUN_0043da8c(uVar3,uVar2);
      iVar5 = (**(code **)(**(int **)(*(int *)(param_4 + -4) + 0x4c) + 0x2c))();
      local_24 = FUN_0043da8c(local_24,iVar5 - local_3c);
      iVar5 = (**(code **)(*param_3 + 0x2c))();
      local_24 = FUN_0043da8c(local_24,iVar5 - local_4c);
      local_24 = local_24 + -1;
      if (*(char *)(param_4 + -8) != '\0') {
        iVar5 = (**(code **)(**(int **)(param_4 + -0x28) + 0x2c))();
        if (iVar5 < local_3c + local_24 + *(int *)(param_4 + -0x24)) {
          iVar5 = (**(code **)(**(int **)(param_4 + -0x28) + 0x2c))();
          local_24 = (iVar5 - local_3c) - *(int *)(param_4 + -0x24);
        }
        iVar5 = (**(code **)(**(int **)(param_4 + -0x28) + 0x20))();
        if (iVar5 < local_38 + iVar4 + *(int *)(param_4 + -0x20)) {
          iVar4 = (**(code **)(**(int **)(param_4 + -0x28) + 0x20))();
          iVar4 = (iVar4 - local_38) - *(int *)(param_4 + -0x20);
        }
      }
      if ((0 < local_24) && (0 < iVar4)) {
        if (local_3c < local_4c) {
          if (local_3c < 0) {
            local_4c = local_4c - local_3c;
            iVar4 = iVar4 + local_3c;
            local_3c = 0;
          }
        }
        else if (local_4c < 0) {
          local_3c = local_3c - local_4c;
          iVar4 = iVar4 + local_4c;
          local_4c = 0;
        }
        if (local_38 < local_48) {
          if (local_38 < 0) {
            local_48 = local_48 - local_38;
            iVar4 = iVar4 + local_38;
            local_38 = 0;
          }
        }
        else if (local_48 < 0) {
          local_38 = local_38 - local_48;
          iVar4 = iVar4 + local_48;
          local_48 = 0;
        }
        local_28 = *(int *)(param_4 + -0x1c);
        if (*(char *)(param_4 + -8) == '\0') {
          if (((local_28 != 0xff00ff) &&
              (cVar1 = FUN_0050b4d0(param_3,&local_c,&local_18), cVar1 != '\0')) &&
             ((cVar1 = FUN_0050b4d0(*(undefined4 *)(*(int *)(param_4 + -4) + 0x4c),&local_8,
                                    &local_1c), cVar1 != '\0' && (-1 < iVar4)))) {
            local_2c = iVar4 + 1;
            local_20 = 0;
            do {
              if (-1 < local_24) {
                iVar5 = local_24 + 1;
                iVar4 = 0;
                do {
                  if (*(int *)((local_48 + local_20) * local_18 + local_c + (local_4c + iVar4) * 4)
                      == *(int *)PTR_DAT_00787244) {
                    *(int *)((local_38 + local_20) * local_1c + local_8 + (local_3c + iVar4) * 4) =
                         local_28;
                  }
                  iVar4 = iVar4 + 1;
                  iVar5 = iVar5 + -1;
                } while (iVar5 != 0);
              }
              local_20 = local_20 + 1;
              local_2c = local_2c + -1;
            } while (local_2c != 0);
          }
        }
        else {
          cVar1 = FUN_0050b4d0(param_3,&local_c,&local_18);
          if (((cVar1 != '\0') &&
              (cVar1 = FUN_0050b4d0(*(undefined4 *)(*(int *)(param_4 + -4) + 0x4c),&local_8,
                                    &local_1c), cVar1 != '\0')) && (-1 < iVar4)) {
            local_2c = iVar4 + 1;
            local_20 = 0;
            do {
              local_14 = (local_48 + local_20) * local_18 + local_c;
              local_10 = (local_38 + local_20) * local_1c + local_8;
              if (-1 < local_24) {
                iVar6 = local_24 + 1;
                iVar4 = local_3c;
                iVar5 = local_4c;
                do {
                  if (*(int *)(local_14 + iVar5 * 4) == *(int *)PTR_DAT_00787244) {
                    uVar2 = FUN_00522d20(*(undefined4 *)(param_4 + -0x28),
                                         *(int *)(param_4 + -0x24) + iVar4,
                                         *(int *)(param_4 + -0x20) + local_38 + local_20);
                    *(undefined4 *)(local_10 + iVar4 * 4) = uVar2;
                  }
                  iVar4 = iVar4 + 1;
                  iVar5 = iVar5 + 1;
                  iVar6 = iVar6 + -1;
                } while (iVar6 != 0);
              }
              local_20 = local_20 + 1;
              local_2c = local_2c + -1;
            } while (local_2c != 0);
          }
        }
      }
    }
  }
  return;
}

