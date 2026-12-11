// rea decompile_all
// name: FUN_00593828
// address: 0x593828
// body: available
// range: 0x593828-0x59399f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x59384c (push 0x5939a0 followed by fs-segment stack chaining); handler 0x5939a0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00593828(int *param_1,undefined4 param_2)

{
  int *piVar1;
  undefined1 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar7;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  int local_28;
  undefined1 local_24;
  undefined4 local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  local_20 = 0;
  local_c = 0;
  local_10 = 0;
  puStack_3c = &LAB_005939a0;
  puStack_40 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_40;
  iVar5 = 0;
  local_18 = 0;
  local_14 = 0;
  local_8 = param_2;
  do {
    iVar3 = FUN_00593b2c(param_1,local_8,local_14,&local_1c);
    if ((iVar3 != 0) && (local_18 = local_18 + 1, iVar5 == 0)) {
      FUN_0043de24(*(undefined4 *)(param_1[0xe] + 0x38),iVar3);
    }
    if (local_1c < 1) {
      if (0 < iVar5) {
        piVar1 = (int *)(local_c + iVar5 * 4);
        *piVar1 = *piVar1 + -1;
        while ((*(int *)(local_c + iVar5 * 4) == 0 && (0 < iVar5))) {
          iVar5 = iVar5 + -1;
          if (0 < iVar5) {
            piVar1 = (int *)(local_c + iVar5 * 4);
            *piVar1 = *piVar1 + -1;
          }
        }
        if (iVar5 == 0) {
          local_14 = 0;
        }
        else {
          local_14 = *(int *)(local_10 + iVar5 * 4);
        }
      }
    }
    else {
      iVar6 = iVar5 + 1;
      local_14 = iVar3;
      iVar4 = FUN_00406858(local_c);
      if (iVar4 <= iVar6) {
        FUN_00406a34(&local_c,PTR_DAT_005937e0,1,iVar5 + 2);
        FUN_00406a34(&local_10,PTR_DAT_00593804,1,iVar5 + 2);
      }
      *(int *)(local_10 + iVar6 * 4) = iVar3;
      *(int *)(local_c + iVar6 * 4) = local_1c;
      iVar5 = iVar6;
    }
    if (local_18 % 100 == 0) {
      FUN_0042bac8(local_8);
      FUN_0058efb0(param_1[0xe]);
    }
  } while (iVar3 != 0);
  local_28 = local_18;
  local_24 = 0;
  FUN_0040e878(s_total_node_count___d_005939b8,&local_28,0,&local_20);
  uVar7 = local_20;
  (**(code **)(*param_1 + 0x30))(param_1,param_1,0);
  puVar2 = puStack_40;
  *in_FS_OFFSET = uVar7;
  puStack_40 = &LAB_005939a7;
  FUN_004052dc(&local_20,uVar7,puVar2);
  FUN_00406b60(&local_10,PTR_DAT_00593804);
  FUN_00406b60(&local_c,PTR_DAT_005937e0);
  return;
}

