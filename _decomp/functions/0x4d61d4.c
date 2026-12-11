// rea decompile_all
// name: FUN_004d61d4
// address: 0x4d61d4
// body: available
// range: 0x4d61d4-0x4d6410 inclusive
// range: 0x4d6418-0x4d6541 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4d63c2 (push 0x4d6411 followed by fs-segment stack chaining); handler 0x4d6411 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004d61d4(int *param_1,int param_2,int param_3,int *param_4,int param_5)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_70;
  undefined1 *puStack_6c;
  undefined1 *puStack_68;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  undefined1 local_40;
  undefined1 uStack_3f;
  undefined1 uStack_3e;
  int local_3c;
  undefined4 local_38;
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
  undefined4 local_8;
  
  local_58 = *param_4;
  local_54 = param_4[1];
  local_50 = param_4[2];
  local_4c = param_4[3];
  puStack_68 = (undefined1 *)0x4d61fd;
  local_c = param_3;
  local_8 = param_2;
  cVar1 = (**(code **)(**(int **)(*(int *)(param_5 + -4) + 0x4c) + 0x1c))();
  if (cVar1 == '\0') {
    if (local_54 < 0) {
      local_54 = 0;
    }
    puStack_68 = (undefined1 *)0x4d6217;
    iVar2 = (**(code **)(*param_1 + 0x20))();
    if (iVar2 + -1 < local_4c) {
      puStack_68 = (undefined1 *)0x4d6224;
      local_4c = (**(code **)(*param_1 + 0x20))();
      local_4c = local_4c + -1;
    }
    if (local_58 < 0) {
      local_58 = 0;
    }
    puStack_68 = (undefined1 *)0x4d623a;
    iVar2 = (**(code **)(*param_1 + 0x2c))();
    if (iVar2 + -1 < local_50) {
      puStack_68 = (undefined1 *)0x4d6247;
      local_50 = (**(code **)(*param_1 + 0x2c))();
      local_50 = local_50 + -1;
    }
    puStack_68 = (undefined1 *)0x4d6255;
    iVar2 = FUN_0055aa68(&local_58,0);
    puStack_68 = (undefined1 *)0x4d6261;
    local_3c = FUN_0055aa54(&local_58,0);
    if (*(char *)(param_5 + -8) == '\0') {
      if (*(int *)(param_5 + -0x2c) != 0xff00ff) {
        puStack_68 = (undefined1 *)0x4d6452;
        cVar1 = FUN_0050b4d0(param_1,&local_14,&local_20);
        if (cVar1 == '\0') {
          puStack_68 = (undefined1 *)0x4d646e;
          cVar1 = FUN_0050b4d0(*(undefined4 *)(*(int *)(param_5 + -4) + 0x4c),&local_14,&local_20);
          if ((cVar1 != '\0') && (-1 < iVar2)) {
            local_44 = iVar2 + 1;
            local_2c = 0;
            do {
              local_34 = local_2c + local_c;
              puStack_68 = (undefined1 *)0x4d64a0;
              iVar2 = (**(code **)(**(int **)(*(int *)(param_5 + -4) + 0x4c) + 0x20))();
              if ((local_34 <= iVar2 + -1) && (-1 < local_34)) {
                local_1c = (local_2c + local_54) * local_20 + local_14;
                local_18 = local_24 * local_34 + local_10;
                if (-1 < local_3c) {
                  local_48 = local_3c + 1;
                  local_28 = 0;
                  do {
                    local_30 = local_28 + local_8;
                    puStack_68 = (undefined1 *)0x4d64f4;
                    iVar2 = (**(code **)(**(int **)(*(int *)(param_5 + -4) + 0x4c) + 0x2c))();
                    if (((local_30 <= iVar2 + -1) && (-1 < local_30)) &&
                       (*(int *)(local_1c + (local_28 + local_58) * 4) == *(int *)PTR_DAT_00787244))
                    {
                      *(undefined4 *)(local_18 + local_30 * 4) = *(undefined4 *)(param_5 + -0x30);
                    }
                    local_28 = local_28 + 1;
                    local_48 = local_48 + -1;
                  } while (local_48 != 0);
                }
              }
              local_2c = local_2c + 1;
              local_44 = local_44 + -1;
            } while (local_44 != 0);
          }
        }
      }
    }
    else {
      puStack_68 = (undefined1 *)0x4d627c;
      cVar1 = FUN_0043b9c8(*(undefined4 *)(param_5 + -0x28));
      if (cVar1 == '\a') {
        puStack_68 = (undefined1 *)0x4d6291;
        cVar1 = FUN_0050b4d0(param_1,&local_14,&local_20);
        if (cVar1 == '\0') {
          puStack_68 = (undefined1 *)0x4d62ad;
          cVar1 = FUN_0050b4d0(*(undefined4 *)(*(int *)(param_5 + -4) + 0x4c),&local_10,&local_24);
          if ((cVar1 != '\0') && (-1 < iVar2)) {
            local_44 = iVar2 + 1;
            local_2c = 0;
            do {
              local_34 = local_2c + local_c;
              puStack_68 = (undefined1 *)0x4d62df;
              iVar2 = (**(code **)(**(int **)(*(int *)(param_5 + -4) + 0x4c) + 0x20))();
              if ((local_34 <= iVar2 + -1) && (-1 < local_34)) {
                local_1c = (local_2c + local_54) * local_20 + local_14;
                local_18 = local_24 * local_34 + local_10;
                if (-1 < local_3c) {
                  local_48 = local_3c + 1;
                  local_28 = 0;
                  do {
                    local_30 = local_28 + local_8;
                    puStack_68 = (undefined1 *)0x4d633b;
                    iVar2 = (**(code **)(**(int **)(*(int *)(param_5 + -4) + 0x4c) + 0x2c))();
                    if (((local_30 <= iVar2 + -1) && (-1 < local_30)) &&
                       (*(int *)(local_1c + (local_28 + local_58) * 4) == *(int *)PTR_DAT_00787244))
                    {
                      puStack_68 = (undefined1 *)0x4d6374;
                      iVar2 = (**(code **)(**(int **)(param_5 + -0x28) + 0x20))();
                      if (*(int *)(param_5 + -0x20) + local_34 < iVar2) {
                        puStack_68 = (undefined1 *)0x4d6390;
                        iVar2 = (**(code **)(**(int **)(param_5 + -0x28) + 0x2c))();
                        if (((*(int *)(param_5 + -0x24) + local_30 < iVar2) &&
                            (-1 < *(int *)(param_5 + -0x20) + local_34)) &&
                           (-1 < *(int *)(param_5 + -0x24) + local_30)) {
                          puStack_6c = &LAB_004d6411;
                          uStack_70 = *in_FS_OFFSET;
                          *in_FS_OFFSET = &uStack_70;
                          puStack_68 = (undefined1 *)((int)register0x00000010 + -4);
                          uVar3 = FUN_00522d20(*(undefined4 *)(param_5 + -0x28),
                                               *(int *)(param_5 + -0x24) + local_30,
                                               *(int *)(param_5 + -0x20) + local_34);
                          *in_FS_OFFSET = uStack_70;
                          uStack_3e = (undefined1)((uint)uVar3 >> 0x10);
                          uStack_3f = (undefined1)((uint)uVar3 >> 8);
                          local_40 = (undefined1)uVar3;
                          local_38 = CONCAT31(CONCAT21(CONCAT11(local_38._3_1_,uStack_3e),uStack_3f)
                                              ,local_40);
                          *(undefined4 *)(local_18 + local_30 * 4) = local_38;
                          return;
                        }
                      }
                    }
                    local_28 = local_28 + 1;
                    local_48 = local_48 + -1;
                  } while (local_48 != 0);
                }
              }
              local_2c = local_2c + 1;
              local_44 = local_44 + -1;
            } while (local_44 != 0);
          }
        }
      }
    }
  }
  return;
}

