// rea decompile_all
// name: FUN_0074e698
// address: 0x74e698
// body: available
// range: 0x74e698-0x74e796 inclusive
// range: 0x74e7a1-0x74e923 inclusive
// range: 0x74e92e-0x74e981 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74e6c3 (push 0x74e982 followed by fs-segment stack chaining); handler 0x74e982 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74e6d1 (push 0x74e797 followed by fs-segment stack chaining); handler 0x74e797 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74e7ac (push 0x74e924 followed by fs-segment stack chaining); handler 0x74e924 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0074e698(int param_1,int *param_2)

{
  int *piVar1;
  undefined1 *puVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 local_54;
  undefined4 local_50;
  int local_4c;
  int *local_48;
  int *local_44;
  int *local_40;
  int *local_3c;
  int *local_38;
  int *local_34;
  int *local_30;
  int *local_2c;
  undefined1 *local_28;
  int *local_24;
  int *local_20;
  undefined4 local_1c;
  int *local_c;
  undefined4 local_8;
  
  iVar5 = 10;
  do {
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_1c = (undefined1 *)0x74e6b8;
  local_c = param_2;
  local_8 = param_1;
  FUN_00407374(param_2);
  local_20 = (int *)&LAB_0074e982;
  local_24 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_2c = &DAT_0074e797;
  local_30 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  local_34 = (int *)0x74e6e1;
  local_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_005e5b04(&DAT_0074e994,(int)register0x00000010 + -0x18);
  local_34 = (int *)0x74e6f1;
  FUN_00407318(local_8 + 0x698,unaff_EDI);
  local_34 = (int *)0x74e6ff;
  (**(code **)(*local_c + 0xb0))(local_c,&local_1c);
  local_34 = (int *)0x74e715;
  (**(code **)(**(int **)(local_8 + 0x698) + 0x28))
            (*(int **)(local_8 + 0x698),u_room_0074e9a0,local_1c);
  local_34 = (int *)0x74e720;
  iVar5 = (**(code **)(*local_c + 0x90))();
  iVar5 = *(int *)(iVar5 + 8);
  if (-1 < iVar5 + -1) {
    iVar6 = 0;
    do {
      local_34 = (int *)0x74e736;
      uVar3 = (**(code **)(*local_c + 0x90))();
      local_34 = (int *)0x74e740;
      FUN_005ecadc(uVar3,iVar6,&local_24);
      local_34 = (int *)0x74e74e;
      (**(code **)(*local_24 + 0xb0))(local_24,&local_20);
      local_34 = local_20;
      local_38 = (int *)0x74e75d;
      uVar3 = (**(code **)(*local_c + 0x90))();
      local_38 = (int *)0x74e767;
      FUN_005ecadc(uVar3,iVar6,&local_2c);
      local_38 = (int *)0x74e777;
      (**(code **)(*local_2c + 0x4c))(local_2c,u_roomid_0074e9b0,&local_28);
      piVar1 = local_34;
      local_34 = (int *)0x74e789;
      (**(code **)(**(int **)(local_8 + 0x698) + 0x28))(*(int **)(local_8 + 0x698),local_28,piVar1);
      iVar6 = iVar6 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  *in_FS_OFFSET = local_30;
  local_2c = (int *)&LAB_0074e924;
  local_30 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  *(undefined4 *)(local_8 + 0x688) = 0;
  *(undefined4 *)(local_8 + 0x684) = 0;
  local_34 = (int *)0x74e7db;
  local_28 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(**(int **)(local_8 + 0x698) + 0x24))
            (*(int **)(local_8 + 0x698),u_room_0074e9a0,&local_30);
  local_34 = (int *)0x74e7e6;
  iVar5 = (**(code **)(*local_30 + 0x90))();
  iVar5 = *(int *)(iVar5 + 8);
  if (-1 < iVar5 + -1) {
    iVar6 = 0;
    do {
      local_34 = (int *)0x74e80b;
      (**(code **)(**(int **)(local_8 + 0x698) + 0x24))
                (*(int **)(local_8 + 0x698),u_room_0074e9a0,&local_38);
      local_34 = (int *)0x74e816;
      uVar3 = (**(code **)(*local_38 + 0x90))();
      local_34 = (int *)0x74e820;
      FUN_005ecadc(uVar3,iVar6,&local_34);
      piVar1 = local_34;
      iVar4 = *local_34;
      local_34 = (int *)0x74e82d;
      iVar4 = (**(code **)(iVar4 + 0x34))(piVar1,u_roomstatus_0074e9c4);
      local_34 = (int *)0x74e846;
      (**(code **)(**(int **)(local_8 + 0x698) + 0x24))
                (*(int **)(local_8 + 0x698),u_room_0074e9a0,&local_40);
      local_34 = (int *)0x74e851;
      uVar3 = (**(code **)(*local_40 + 0x90))();
      local_34 = (int *)0x74e85b;
      FUN_005ecadc(uVar3,iVar6,&local_3c);
      local_34 = (int *)0x74e868;
      uVar3 = (**(code **)(*local_3c + 0x34))(local_3c,u_roomid_0074e9b0);
      if (iVar4 == 0) {
        *(int *)(local_8 + 0x688) = *(int *)(local_8 + 0x688) + 1;
      }
      else if (iVar4 == 1) {
        local_34 = (int *)0x74e8a2;
        (**(code **)(**(int **)(local_8 + 0x698) + 0x24))
                  (*(int **)(local_8 + 0x698),u_room_0074e9a0,&local_48);
        local_34 = (int *)0x74e8ad;
        uVar3 = (**(code **)(*local_48 + 0x90))();
        local_34 = (int *)0x74e8b7;
        FUN_005ecadc(uVar3,iVar6,&local_44);
        local_34 = (int *)0x74e8c4;
        iVar4 = (**(code **)(*local_44 + 0x34))(local_44,u_vistorid_0074e9e0);
        if (0 < iVar4) {
          local_34 = (int *)0x74e8d8;
          FUN_0040d0a8(iVar4,&local_54);
          local_34 = (int *)0x74e8e3;
          FUN_00405b74(&local_50,local_54);
          local_34 = (int *)0x74e8f7;
          (**(code **)(**(int **)(local_8 + 0x69c) + 0x24))
                    (*(int **)(local_8 + 0x69c),local_50,&local_4c);
          if (local_4c != 0) {
            *(int *)(local_8 + 0x684) = *(int *)(local_8 + 0x684) + 1;
          }
        }
      }
      else if (iVar4 == 2) {
        local_34 = (int *)0x74e912;
        FUN_0075022c(local_8,uVar3);
      }
      iVar6 = iVar6 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  puVar2 = local_1c;
  *in_FS_OFFSET = local_30;
  *in_FS_OFFSET = local_24;
  local_1c = &LAB_0074e989;
  local_20 = (int *)0x74e943;
  FUN_004052dc(&local_54,local_24,puVar2);
  local_20 = (int *)0x74e94b;
  FUN_004059e8(&local_50);
  local_20 = (int *)0x74e95e;
  FUN_00405f54(&local_4c,PTR_DAT_005e53f8,9);
  local_20 = (int *)0x74e966;
  FUN_004059e8(&local_28);
  local_20 = (int *)0x74e979;
  FUN_00405f54(&local_24,PTR_DAT_005e53f8,4);
  local_20 = (int *)0x74e981;
  FUN_00407300(&local_c);
  return;
}

