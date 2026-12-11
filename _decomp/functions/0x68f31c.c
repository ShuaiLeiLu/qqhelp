// rea decompile_all
// name: FUN_0068f31c
// address: 0x68f31c
// body: available
// range: 0x68f31c-0x68f395 inclusive
// range: 0x68f3c4-0x68f508 inclusive
// range: 0x68f513-0x68f54c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x68f33d (push 0x68f54d followed by fs-segment stack chaining); handler 0x68f54d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x68f361 (push 0x68f396 followed by fs-segment stack chaining); handler 0x68f396 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x68f3eb (push 0x68f509 followed by fs-segment stack chaining); handler 0x68f509 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0068f31c(int param_1)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int *piVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int extraout_EDX;
  undefined4 extraout_EDX_00;
  int *unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 local_38;
  undefined4 local_34;
  int *local_30;
  int *local_2c;
  int *local_28;
  int *local_24;
  undefined4 uStack_20;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  uStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  iVar7 = 6;
  do {
    iVar7 = iVar7 + -1;
  } while (iVar7 != 0);
  local_24 = &DAT_0068f54d;
  local_28 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_2c = (int *)0x68f351;
  (**(code **)(**(int **)(param_1 + 1000) + 0xd8))();
  local_30 = (int *)&LAB_0068f396;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  local_38 = 0x68f37b;
  local_2c = (int *)((int)register0x00000010 + -4);
  (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x24))
            (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_WhiteList_0068f560,
             (int)register0x00000010 + -0x1c);
  local_38 = 0x68f386;
  iVar7 = (**(code **)(*unaff_EDI + 0x90))();
  iVar7 = *(int *)(iVar7 + 8);
  *in_FS_OFFSET = local_34;
  local_10 = 0;
  if (-1 < iVar7 + -1) {
    local_c = 0;
    do {
      local_30 = (int *)&LAB_0068f509;
      uVar4 = *in_FS_OFFSET;
      *in_FS_OFFSET = &local_34;
      local_38 = 0x68f3fa;
      uVar2 = local_34;
      local_34 = uVar4;
      piVar3 = local_2c;
      local_2c = (int *)((int)register0x00000010 + -4);
      FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0,uVar2,piVar3);
      local_38 = 0x68f411;
      (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x24))
                (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_WhiteList_0068f560,&local_28);
      local_38 = 0x68f41c;
      uVar4 = (**(code **)(*local_28 + 0x90))();
      local_38 = 0x68f427;
      FUN_005ecadc(uVar4,local_c,&local_24);
      local_38 = 0x68f434;
      iVar5 = (**(code **)(*local_24 + 0x34))(local_24,&DAT_0068f584);
      if ((extraout_EDX == 0) && (iVar5 == 0)) {
        *in_FS_OFFSET = local_34;
      }
      else {
        local_38 = 0x68f462;
        (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x24))
                  (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_WhiteList_0068f560,&local_30);
        local_38 = 0x68f46d;
        uVar4 = (**(code **)(*local_30 + 0x90))();
        local_38 = 0x68f478;
        FUN_005ecadc(uVar4,local_c,&local_2c);
        local_38 = 0x68f485;
        (**(code **)(*local_2c + 0x34))(local_2c,&DAT_0068f584);
        local_38 = extraout_EDX_00;
        iVar5 = FUN_006a5a8c(*(undefined4 *)PTR_DAT_00786c48);
        if (iVar5 == 0) {
          *in_FS_OFFSET = local_34;
        }
        else {
          local_38 = 0x68f4b7;
          iVar6 = FUN_004964f8(*(undefined4 *)(*(int *)(param_1 + 1000) + 0x22c));
          local_38 = 0x68f4c2;
          FUN_00496048(iVar6,iVar5);
          local_38 = 0x68f4ce;
          FUN_0040d0a8(local_10 + 1,&local_34);
          local_38 = 0x68f4d8;
          FUN_00495f98(iVar6,local_34);
          local_38 = 0x68f4e3;
          (**(code **)(**(int **)(iVar6 + 8) + 0x38))
                    (*(int **)(iVar6 + 8),*(undefined4 *)(iVar5 + 0x18));
          local_38 = *(undefined4 *)(iVar5 + 0x5c);
          FUN_0040d194(&local_38);
          uVar4 = local_38;
          local_38 = 0x68f4fc;
          (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar4);
          local_10 = local_10 + 1;
          *in_FS_OFFSET = local_34;
        }
      }
      local_c = local_c + 1;
      iVar7 = iVar7 + -1;
    } while (iVar7 != 0);
  }
  puVar1 = uStack_20;
  *in_FS_OFFSET = local_28;
  uStack_20 = &LAB_0068f554;
  local_24 = (int *)0x68f539;
  FUN_00405300(&local_38,2,puVar1);
  local_24 = (int *)0x68f54c;
  FUN_00405f54(&local_30,PTR_DAT_005e53f8,6);
  return;
}

