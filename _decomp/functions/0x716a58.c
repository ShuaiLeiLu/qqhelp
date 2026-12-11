// rea decompile_all
// name: FUN_00716a58
// address: 0x716a58
// body: available
// range: 0x716a58-0x716a9c inclusive
// range: 0x716ab9-0x716d38 inclusive
// range: 0x716d43-0x716d4c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x716a76 (push 0x716d39 followed by fs-segment stack chaining); handler 0x716d39 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


bool FUN_00716a58(int param_1,int param_2)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  int local_20;
  int local_1c;
  int local_10;
  int local_c;
  bool local_5;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_5 = false;
  puStack_34 = &LAB_00716d39;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  uVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoCommitFlyID_00716d54);
  switch(uVar2) {
  case 0:
    if (*(int *)(*(int *)(param_1 + 0x664) + -0xc + param_2 * 0x38) != 0x27) {
      local_5 = true;
    }
    break;
  case 1:
    iVar3 = *(int *)(*(int *)(param_1 + 0x664) + -0xc + param_2 * 0x38);
    if ((iVar3 != 6) && (iVar3 != 0x27)) {
      local_5 = true;
    }
    break;
  case 2:
    iVar3 = *(int *)(*(int *)(param_1 + 0x664) + -0xc + param_2 * 0x38);
    if ((iVar3 != 0x1e) && (iVar3 != 0x27)) {
      local_5 = true;
    }
    break;
  case 3:
    if (*(int *)(*(int *)(param_1 + 0x664) + -0xc + param_2 * 0x38) != 6) {
      local_5 = true;
    }
    break;
  case 4:
    iVar3 = *(int *)(*(int *)(param_1 + 0x664) + -0xc + param_2 * 0x38);
    if ((iVar3 != 6) && (iVar3 != 0x1e)) {
      local_5 = true;
    }
    break;
  case 5:
    if (*(int *)(*(int *)(param_1 + 0x664) + -0xc + param_2 * 0x38) != 0x1e) {
      local_5 = true;
    }
    break;
  case 6:
    *in_FS_OFFSET = uStack_38;
    return true;
  }
  if (((!local_5) && (5 < param_2)) &&
     (cVar1 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_NOWorkOrder_00716d78),
     cVar1 != '\0')) {
    local_5 = *(char *)(*(int *)(param_1 + 0x664) + -0xf + param_2 * 0x38) == '\0';
  }
  if ((!local_5) &&
     (local_1c = FUN_00406858(*(undefined4 *)(*(int *)(param_1 + 0x664) + -0x34 + param_2 * 0x38)),
     -1 < local_1c + -1)) {
    local_c = 0;
    do {
      if (*(int *)(*(int *)(*(int *)(param_1 + 0x664) + -0x34 + param_2 * 0x38) + 8 + local_c * 0xc)
          == 0x51) {
        if (*(char *)(param_1 + 0x16b) != '\0') {
          local_5 = true;
          break;
        }
        iVar3 = FUN_0070c0e4(param_1,*(undefined4 *)
                                      (*(int *)(*(int *)(param_1 + 0x664) + -0x34 + param_2 * 0x38)
                                      + local_c * 0xc));
        if (iVar3 != 0) {
          if ((*(int *)(param_1 + 0x19c) < *(int *)(iVar3 + 0x1c)) &&
             (0 < *(int *)(param_1 + 0x19c))) {
            local_5 = true;
            break;
          }
          local_20 = FUN_00406858(*(undefined4 *)(iVar3 + 0x30));
          if (-1 < local_20 + -1) {
            local_10 = 0;
            do {
              iVar4 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,
                                   *(undefined4 *)(*(int *)(iVar3 + 0x30) + local_10 * 0xc));
              if (((iVar4 != 0) && (*(int *)(param_1 + 100) < *(int *)(iVar4 + 0x14))) &&
                 (0 < *(int *)(param_1 + 100))) {
                local_5 = true;
                break;
              }
              local_10 = local_10 + 1;
              local_20 = local_20 + -1;
            } while (local_20 != 0);
          }
        }
      }
      else if (((*(int *)(*(int *)(*(int *)(param_1 + 0x664) + -0x34 + param_2 * 0x38) + 8 +
                         local_c * 0xc) == 5) &&
               (iVar3 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,
                                     *(undefined4 *)
                                      (*(int *)(*(int *)(param_1 + 0x664) + -0x34 + param_2 * 0x38)
                                      + local_c * 0xc)), iVar3 != 0)) &&
              ((*(int *)(param_1 + 100) < *(int *)(iVar3 + 0x14) && (0 < *(int *)(param_1 + 100)))))
      {
        local_5 = true;
        break;
      }
      local_c = local_c + 1;
      local_1c = local_1c + -1;
    } while (local_1c != 0);
  }
  local_5 = !local_5;
  *in_FS_OFFSET = uStack_38;
  return local_5;
}

