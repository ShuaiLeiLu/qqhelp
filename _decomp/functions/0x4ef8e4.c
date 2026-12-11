// rea decompile_all
// name: FUN_004ef8e4
// address: 0x4ef8e4
// body: available
// range: 0x4ef8e4-0x4efb2c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4ef8ff (push 0x4efb2d followed by fs-segment stack chaining); handler 0x4efb2d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004ef8e4(int *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  iVar6 = 0;
  local_10 = 0;
  puStack_24 = &LAB_004efb2d;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  if (*(char *)(*(int *)(*(int *)(*(int *)(param_4 + 8) + -8) + 0x78) + 0x228) == '\0') {
    puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0045a1b0(*(undefined4 *)(*(int *)(param_4 + 8) + -4),&local_10);
    uVar5 = local_10;
    uVar3 = FUN_0043b8dc(*(undefined4 *)
                          (*(int *)(*(int *)(*(int *)(param_4 + 8) + -8) + 0x6c) + 0x4c));
    iVar6 = FUN_00436d0c(uVar3,uVar5);
    iVar4 = FUN_004ef8c8();
    iVar8 = iVar4 - iVar6 >> 1;
    if (iVar8 < 0) {
      iVar8 = iVar8 + (uint)((iVar4 - iVar6 & 1U) != 0);
    }
    iVar6 = *(int *)(*(int *)(*(int *)(*(int *)(param_4 + 8) + -8) + 0x78) + 0x230);
    if (iVar6 == 0) {
      uVar5 = FUN_0043b8dc(*(undefined4 *)
                            (*(int *)(*(int *)(*(int *)(param_4 + 8) + -8) + 0x6c) + 0x4c));
      iVar6 = FUN_00436d28(uVar5,&DAT_004efb44);
      uVar7 = *(int *)(*(int *)(*(int *)(param_4 + 8) + -4) + 0x4c) - iVar6;
      iVar6 = (int)uVar7 >> 1;
      if (iVar6 < 0) {
        iVar6 = iVar6 + (uint)((uVar7 & 1) != 0);
      }
      local_8 = iVar6;
    }
    else {
      uVar5 = FUN_0043b8dc(*(undefined4 *)
                            (*(int *)(*(int *)(*(int *)(param_4 + 8) + -8) + 0x6c) + 0x4c));
      iVar4 = FUN_00436d28(uVar5,&DAT_004efb44);
      uVar7 = ((*(int *)(*(int *)(*(int *)(param_4 + 8) + -4) + 0x4c) - *(int *)(iVar6 + 0x30)) -
              iVar4) - 3;
      iVar6 = (int)uVar7 >> 1;
      if (iVar6 < 0) {
        iVar6 = iVar6 + (uint)((uVar7 & 1) != 0);
      }
      local_8 = *(int *)(*(int *)(*(int *)(*(int *)(*(int *)(param_4 + 8) + -8) + 0x78) + 0x230) +
                        0x30) + iVar6 + 3;
    }
    local_c = FUN_004ef8c8();
    local_c = local_c - iVar8;
    FUN_00407b64(iVar8 + -1,local_8,local_c + 2,param_1,
                 *(int *)(*(int *)(*(int *)(param_4 + 8) + -4) + 0x4c) - iVar6);
  }
  else {
    iVar4 = *(int *)(*(int *)(*(int *)(*(int *)(param_4 + 8) + -8) + 0x78) + 0x230);
    if ((iVar4 == 0) || (iVar6 = *(int *)(*(int *)(param_4 + 8) + -4), *(int *)(iVar6 + 0x16c) < 0))
    {
      *param_1 = 1;
    }
    else {
      iVar6 = *(int *)(param_4 + 8);
      *param_1 = *(int *)(iVar4 + 0x34) + 6;
    }
    iVar6 = FUN_004ef8c8(*(undefined4 *)(param_4 + 8),iVar6);
    param_1[2] = iVar6 + -2;
    param_1[1] = 2;
    param_1[3] = *(int *)(*(int *)(*(int *)(param_4 + 8) + -4) + 0x4c) + -2;
  }
  if (*(int *)(*(int *)(param_4 + 8) + -0xc) != 2) goto LAB_004efb17;
  cVar2 = FUN_0056e41c(*(undefined4 *)(*(int *)(*(int *)(param_4 + 8) + -8) + 0x6c),0);
  if (cVar2 != '\0') {
    iVar6 = FUN_0056d940(*(undefined4 *)(*(int *)(*(int *)(param_4 + 8) + -8) + 0x6c));
    if (iVar6 == 0) goto LAB_004efb17;
    iVar6 = FUN_0056d940(*(undefined4 *)(*(int *)(*(int *)(param_4 + 8) + -8) + 0x6c));
    if (*(char *)(*(int *)(iVar6 + 0xbc) + 5) == '\0') goto LAB_004efb17;
  }
  FUN_00407c24(param_1,1,1);
LAB_004efb17:
  puVar1 = puStack_20;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_004efb34;
  puStack_24 = (undefined1 *)0x4efb2c;
  FUN_004052dc(&local_10,uStack_28,puVar1);
  return;
}

