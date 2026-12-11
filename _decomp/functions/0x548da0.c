// rea decompile_all
// name: FUN_00548da0
// address: 0x548da0
// body: available
// range: 0x548da0-0x548f0a inclusive
// range: 0x548f67-0x549107 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x548de2 (push 0x549108 followed by fs-segment stack chaining); handler 0x549108 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00548da0(int param_1,undefined4 *param_2,undefined4 *param_3)

{
  int *piVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  uint uVar5;
  undefined4 **ppuVar6;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar7;
  undefined4 uStack_154;
  undefined1 *puStack_150;
  undefined1 *puStack_14c;
  undefined4 local_13c;
  undefined1 local_138 [256];
  int local_38;
  undefined4 local_34;
  int local_30;
  int local_2c;
  undefined4 *local_28 [7];
  int local_c;
  undefined4 *local_8;
  
  local_13c = 0;
  local_34 = 0;
  ppuVar6 = local_28;
  for (iVar4 = 7; iVar4 != 0; iVar4 = iVar4 + -1) {
    *ppuVar6 = (undefined4 *)*param_3;
    param_3 = param_3 + 1;
    ppuVar6 = ppuVar6 + 1;
  }
  puStack_14c = (undefined1 *)0x548dd7;
  local_2c = param_1;
  local_8 = param_2;
  FUN_0040604c(local_28,PTR_DAT_004d4a90);
  puStack_150 = &LAB_00549108;
  uStack_154 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_154;
  puStack_14c = (undefined1 *)(local_28 + 9);
  if (((((local_8[3] & 0x100) != 0x100) &&
       (puStack_14c = (undefined1 *)(local_28 + 9), cVar3 = FUN_00530f7c(local_8), cVar3 != '\0'))
      && (local_8[0xc] != 0)) &&
     ((cVar3 = FUN_00460e20(local_8), cVar3 != '\0' &&
      (cVar3 = FUN_0051ca70(local_8,7), cVar3 == '\0')))) {
    *(undefined4 **)(local_2c + 8) = local_8;
    local_c = FUN_0056d940(*(undefined4 *)(*(int *)(*(int *)(local_2c + 0xc) + 0x14) + 0xc0));
    FUN_004042fc(*local_8,local_138);
    FUN_00405540(&local_34,local_138);
    if (local_c != 0) {
      local_28[0] = local_8;
    }
    iVar4 = FUN_00406858(*(undefined4 *)(local_c + 0x7aac));
    if (-1 < iVar4 + -1) {
      uVar5 = 0;
      local_38 = iVar4;
      do {
        iVar4 = (**(code **)(**(int **)(*(int *)(local_c + 0x7aac) + uVar5 * 4) + 0x14))();
        if (-1 < iVar4 + -1) {
          uVar7 = iVar4 == 0;
          local_30 = 0;
          do {
            piVar1 = *(int **)(*(int *)(local_c + 0x7aac) + uVar5 * 4);
            (**(code **)(*piVar1 + 0xc))(piVar1,local_30,&local_13c);
            FUN_004056e8(local_13c,local_34);
            if ((bool)uVar7) {
              switch(uVar5 & 0x7f) {
              case 0:
                FUN_00548d68(PTR_PTR_004d5710);
                break;
              case 1:
                FUN_00548d68(PTR_PTR_004d4e90);
                break;
              case 2:
                FUN_00548d68(PTR_PTR_004d4f18);
                break;
              case 3:
                FUN_00548d68(PTR_PTR_004d5128);
                break;
              case 4:
                FUN_00548d68(PTR_PTR_004d5ac8);
                break;
              case 5:
                FUN_00548d68(PTR_PTR_004d5964);
                break;
              case 6:
                FUN_00548d68(PTR_PTR_004d5384);
                break;
              case 7:
                FUN_00548d68(PTR_PTR_004d58ec);
                break;
              case 8:
                FUN_00548d68(PTR_PTR_004d549c);
                break;
              case 9:
                FUN_00548d68(PTR_PTR_004d5a50);
                break;
              case 10:
                FUN_00548d68(PTR_PTR_004d5bc4);
                break;
              case 0xb:
                FUN_00548d68(PTR_PTR_004d59d8);
                break;
              case 0xc:
                FUN_00548d68(PTR_PTR_004d5b44);
                break;
              case 0xd:
                FUN_00548d68(PTR_PTR_004d5d3c);
                break;
              case 0xe:
                FUN_00548d68(PTR_PTR_004d5c44);
                break;
              case 0xf:
                FUN_00548d68(PTR_PTR_004d5dc0);
                break;
              case 0x10:
                FUN_00548d68(PTR_PTR_004d5e3c);
                break;
              case 0x12:
                FUN_00548d68(PTR_PTR_004d5784);
                break;
              case 0x13:
                FUN_00548d68(PTR_PTR_004d5018);
                break;
              case 0x14:
                FUN_00548d68(PTR_PTR_004d4c28);
                break;
              case 0x15:
                FUN_00548d68(PTR_PTR_004d5510);
                break;
              case 0x16:
                FUN_00548d68(PTR_PTR_004d57fc);
              }
              goto switchD_00548f04_caseD_11;
            }
            local_30 = local_30 + 1;
            iVar4 = iVar4 + -1;
            uVar7 = iVar4 == 0;
          } while (!(bool)uVar7);
        }
        uVar5 = uVar5 + 1;
        local_38 = local_38 + -1;
      } while (local_38 != 0);
    }
  }
switchD_00548f04_caseD_11:
  puVar2 = puStack_14c;
  *in_FS_OFFSET = uStack_154;
  puStack_14c = &LAB_0054910f;
  puStack_150 = (undefined1 *)0x5490f1;
  FUN_004052dc(&local_13c,uStack_154,puVar2);
  puStack_150 = (undefined1 *)0x5490f9;
  FUN_004052dc(&local_34);
  puStack_150 = (undefined1 *)0x549107;
  FUN_00405f08(local_28,PTR_DAT_004d4a90);
  return;
}

