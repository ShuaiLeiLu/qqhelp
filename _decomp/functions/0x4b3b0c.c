// rea decompile_all
// name: FUN_004b3b0c
// address: 0x4b3b0c
// body: available
// range: 0x4b3b0c-0x4b3e2a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4b3b39 (push 0x4b3e4e followed by fs-segment stack chaining); handler 0x4b3e4e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4b3b4c (push 0x4b3e2b followed by fs-segment stack chaining); handler 0x4b3e2b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004b3b0c(int *param_1,char *param_2,undefined4 *param_3,undefined4 param_4,uint *param_5)

{
  int *piVar1;
  byte bVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_67c;
  undefined1 *puStack_678;
  undefined1 *puStack_674;
  undefined4 uStack_670;
  undefined1 *puStack_66c;
  undefined1 *puStack_668;
  uint local_658 [256];
  uint auStack_258 [128];
  undefined1 local_58 [32];
  uint *local_38;
  undefined4 *local_34;
  uint local_30;
  uint local_2c;
  uint *local_28;
  uint *local_24;
  uint *local_20;
  uint *local_1c;
  uint *local_18;
  int local_14;
  uint local_10;
  undefined4 *local_c;
  undefined4 local_8;
  
  puStack_668 = (undefined1 *)0x4b3b2e;
  local_c = param_3;
  local_8 = param_1;
  FUN_00405e38(local_58,PTR_DAT_004256c4);
  puStack_66c = &LAB_004b3e4e;
  uStack_670 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_670;
  local_14 = 0;
  puStack_678 = &LAB_004b3e2b;
  uStack_67c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_67c;
  uVar7 = (uint)(byte)param_2[1];
  puStack_674 = local_58 + 0x54;
  puStack_668 = local_58 + 0x54;
  if (0x40 < uVar7) {
    puStack_674 = local_58 + 0x54;
    puStack_668 = local_58 + 0x54;
    FUN_0041259c(PTR_DAT_004b30c0,1,PTR_PTR_00786af8);
    FUN_00404c50();
  }
  if (uVar7 != 0) {
    local_18 = param_5;
    local_1c = local_658 + uVar7 * 4;
    uVar5 = 0;
    do {
      local_1c = local_1c + -4;
      local_10 = (uint)(param_2[uVar5 + 3] & 0x7f);
      bVar2 = param_2[uVar5 + 3] & 0x80;
      if (local_10 == 10) {
        *local_1c = 10;
        local_1c[2] = 0x80020004;
      }
      else {
        if (local_10 == 0x48) {
          local_24 = auStack_258 + local_14 * 2;
          if (bVar2 == 0) {
            uVar3 = FUN_004063d0(*local_18);
            *local_24 = uVar3;
            local_24[1] = 0;
            *local_1c = 8;
            local_1c[2] = *local_24;
          }
          else {
            uVar3 = FUN_004063d0(*(undefined4 *)*local_18);
            *local_24 = uVar3;
            local_24[1] = *local_18;
            *local_1c = 0x4008;
            local_1c[2] = (uint)local_24;
          }
          local_14 = local_14 + 1;
        }
        else if (bVar2 == 0) {
          if (local_10 == 0xc) {
            if ((short)*local_18 == 0x100) {
              local_28 = auStack_258 + local_14 * 2;
              uVar3 = FUN_004063d0(local_18[2]);
              *local_28 = uVar3;
              local_28[1] = 0;
              *local_1c = 8;
              local_1c[2] = *local_28;
              local_14 = local_14 + 1;
            }
            else {
              local_20 = local_18;
              *local_1c = *local_18;
              local_1c[1] = local_20[1];
              local_1c[2] = local_20[2];
              local_1c[3] = local_20[3];
              local_18 = local_18 + 3;
            }
          }
          else {
            *local_1c = local_10;
            local_1c[2] = *local_18;
            if ((4 < (int)local_10) && ((int)local_10 < 8)) {
              local_18 = local_18 + 1;
              local_1c[3] = *local_18;
            }
          }
        }
        else {
          if ((local_10 == 0xc) && (*(short *)*local_18 == 0x100)) {
            FUN_0041bdc0(*local_18,*local_18,8);
          }
          *local_1c = local_10 | 0x4000;
          local_1c[2] = *local_18;
        }
        local_18 = local_18 + 1;
      }
      uVar5 = uVar5 + 1;
    } while (uVar7 != uVar5);
  }
  piVar1 = local_8;
  local_38 = local_658;
  local_34 = local_c + 1;
  local_2c = (uint)(byte)param_2[2];
  if (*param_2 == '\x04') {
    *local_c = 0xfffffffd;
    local_34 = local_c;
    local_2c = local_2c + 1;
  }
  local_30 = uVar7;
  iVar4 = (**(code **)(*local_8 + 0x18))();
  iVar6 = local_14;
  if (iVar4 != 0) {
    FUN_004b4104(iVar4,local_58);
    iVar6 = local_14;
  }
  while (iVar6 != 0) {
    iVar6 = iVar6 + -1;
    if (auStack_258[iVar6 * 2 + 1] != 0) {
      FUN_004063ac(auStack_258[iVar6 * 2],auStack_258[iVar6 * 2 + 1]);
    }
  }
  *in_FS_OFFSET = piVar1;
  iVar6 = local_14;
  while (iVar6 != 0) {
    iVar6 = iVar6 + -1;
    SysFreeString((BSTR)auStack_258[iVar6 * 2]);
  }
  return;
}

