// rea decompile_all
// name: FUN_006f4cd4
// address: 0x6f4cd4
// body: available
// range: 0x6f4cd4-0x6f4f9c inclusive
// range: 0x6f4fa7-0x6f4fe7 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f4cff (push 0x6f4fe8 followed by fs-segment stack chaining); handler 0x6f4fe8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f4d0d (push 0x6f4f9d followed by fs-segment stack chaining); handler 0x6f4f9d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_006f4cd4(int param_1,int *param_2)

{
  undefined1 *puVar1;
  int *piVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int extraout_EDX;
  int extraout_EDX_00;
  undefined4 unaff_EBX;
  int *unaff_ESI;
  int *unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_28;
  int *local_24;
  undefined4 local_20;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  iVar5 = 4;
  do {
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_20 = (int *)0x6f4cf4;
  local_8 = param_2;
  FUN_00407374(param_2);
  local_24 = (int *)&LAB_006f4fe8;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  puStack_30 = &LAB_006f4f9d;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_20 = (int *)((int)register0x00000010 + -4);
  iVar5 = (**(code **)(*local_8 + 0x90))();
  if (iVar5 == 0) {
    iVar5 = (**(code **)(*local_8 + 0x34))(local_8,u_code_006f4ffc);
    if ((extraout_EDX == 0) && (iVar5 == 1)) {
      iVar5 = (**(code **)(*local_8 + 0x34))(local_8,u_index_006f500c);
      uVar3 = (**(code **)(*local_8 + 0x34))(local_8,u_status_o_006f501c);
      *(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x10 + iVar5 * 0x40) = uVar3;
      uVar3 = (**(code **)(*local_8 + 0x34))(local_8,&PTR_DAT_006f5034);
      *(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x14 + iVar5 * 0x40) = uVar3;
      FUN_0040d194((int)register0x00000010 + -0x14);
      FUN_004055a4(*(int *)(param_1 + 0xc0) + 0x18 + iVar5 * 0x40,unaff_EBX);
      iVar4 = FUN_0043d9a8();
      if ((iVar4 < *(int *)(*(int *)(param_1 + 0xc0) + 0x14 + iVar5 * 0x40)) ||
         (*(int *)(*(int *)(param_1 + 0xc0) + 0x10 + iVar5 * 0x40) < 1)) {
        *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x21 + iVar5 * 0x40) = 0;
      }
      else {
        *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x21 + iVar5 * 0x40) = 1;
      }
    }
  }
  else {
    iVar5 = (**(code **)(*local_8 + 0x90))();
    local_10 = *(int *)(iVar5 + 8);
    if (-1 < local_10 + -1) {
      local_c = 0;
      do {
        uVar3 = (**(code **)(*local_8 + 0x90))();
        FUN_005ecadc(uVar3,local_c,(int)register0x00000010 + -0x18);
        iVar5 = (**(code **)(*unaff_ESI + 0x34))(unaff_ESI,u_code_006f4ffc);
        if ((extraout_EDX_00 == 0) && (iVar5 == 1)) {
          uVar3 = (**(code **)(*local_8 + 0x90))();
          FUN_005ecadc(uVar3,local_c,(int)register0x00000010 + -0x1c);
          iVar4 = (**(code **)(*unaff_EDI + 0x34))(unaff_EDI,u_index_006f500c);
          uVar3 = (**(code **)(*local_8 + 0x90))();
          FUN_005ecadc(uVar3,local_c,&local_20);
          uVar3 = (**(code **)(*local_20 + 0x34))(local_20,&DAT_006f5058);
          *(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x10 + iVar4 * 0x40) = uVar3;
          uVar3 = (**(code **)(*local_8 + 0x90))();
          FUN_005ecadc(uVar3,local_c,&local_24);
          uVar3 = (**(code **)(*local_24 + 0x34))(local_24,&DAT_006f5060);
          iVar5 = *(int *)(param_1 + 0xc0);
          *(undefined4 *)(iVar5 + 0x14 + iVar4 * 0x40) = uVar3;
          FUN_0040d194(&local_28,iVar4 * 8,iVar5,*(undefined4 *)(DAT_0078dc08 + 0x20),
                       (short)*(undefined4 *)(DAT_0078dc08 + 0x24));
          FUN_004055a4(*(int *)(param_1 + 0xc0) + 0x18 + iVar4 * 0x40,local_28);
          iVar5 = FUN_0043d9a8();
          if ((iVar5 < *(int *)(*(int *)(param_1 + 0xc0) + 0x14 + iVar4 * 0x40)) ||
             (*(int *)(*(int *)(param_1 + 0xc0) + 0x10 + iVar4 * 0x40) < 1)) {
            *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x21 + iVar4 * 0x40) = 0;
          }
          else {
            *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x21 + iVar4 * 0x40) = 1;
          }
        }
        local_c = local_c + 1;
        local_10 = local_10 + -1;
      } while (local_10 != 0);
    }
  }
  FUN_00582f0c(*(undefined4 *)PTR_DAT_007874d8,1);
  FUN_006f4574(param_1);
  puVar1 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = (undefined1 *)0x6f4faf;
  FUN_00407300(&local_8,uStack_34,puVar1);
  piVar2 = local_20;
  *in_FS_OFFSET = local_28;
  local_20 = (int *)&LAB_006f4fef;
  local_24 = (int *)0x6f4fc4;
  FUN_004052dc(&local_28,local_28,piVar2);
  local_24 = (int *)0x6f4fd7;
  FUN_00405f54(&local_24,PTR_DAT_005e53f8,4);
  local_24 = (int *)0x6f4fdf;
  FUN_004052dc((int)register0x00000010 + -0x14);
  local_24 = (int *)0x6f4fe7;
  FUN_00407300(&local_8);
  return;
}

