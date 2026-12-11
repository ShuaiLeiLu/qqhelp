// rea decompile_all
// name: FUN_0074ffbc
// address: 0x74ffbc
// body: available
// range: 0x74ffbc-0x75015c inclusive
// range: 0x750167-0x7501c7 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74ffde (push 0x7501c8 followed by fs-segment stack chaining); handler 0x7501c8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74fff1 (push 0x75015d followed by fs-segment stack chaining); handler 0x75015d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0074ffbc(int param_1,int param_2)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int extraout_EDX;
  int extraout_EDX_00;
  int *unaff_EBX;
  int *unaff_ESI;
  int *unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 local_40;
  undefined4 local_3c;
  int *local_38;
  undefined4 local_34;
  undefined4 *local_30;
  int *local_2c;
  undefined4 local_28;
  int *local_24;
  undefined4 local_20;
  undefined4 local_10;
  undefined4 local_c;
  int local_8;
  
  local_20 = (int *)((int)register0x00000010 + -4);
  local_2c = (int *)((int)register0x00000010 + -4);
  iVar4 = 7;
  do {
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  local_24 = &DAT_007501c8;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_8 = 0;
  local_30 = &DAT_0075015d;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  if (param_2 == 0) {
    local_38 = (int *)0x750012;
    local_2c = (int *)((int)register0x00000010 + -4);
    local_20 = (int *)((int)register0x00000010 + -4);
    (**(code **)(**(int **)(param_1 + 0x698) + 0x24))
              (*(int **)(param_1 + 0x698),u_room_007501e0,(int)register0x00000010 + -0x14);
    local_38 = (int *)0x75001d;
    iVar4 = (**(code **)(*unaff_EBX + 0x90))();
    local_10 = *(int *)(iVar4 + 8);
    if (-1 < local_10 + -1) {
      iVar4 = 0;
      do {
        local_38 = (int *)0x750042;
        (**(code **)(**(int **)(param_1 + 0x698) + 0x24))
                  (*(int **)(param_1 + 0x698),u_room_007501e0,(int)register0x00000010 + -0x1c);
        local_38 = (int *)0x75004d;
        uVar2 = (**(code **)(*unaff_EDI + 0x90))();
        local_38 = (int *)0x750057;
        FUN_005ecadc(uVar2,iVar4,(int)register0x00000010 + -0x18);
        local_38 = (int *)0x750064;
        iVar3 = (**(code **)(*unaff_ESI + 0x34))(unaff_ESI,u_roomstatus_007501f0);
        if ((extraout_EDX == 0) && (iVar3 == 0)) {
          local_38 = (int *)0x750081;
          (**(code **)(**(int **)(param_1 + 0x698) + 0x24))
                    (*(int **)(param_1 + 0x698),u_room_007501e0,&local_24);
          local_38 = (int *)0x75008c;
          uVar2 = (**(code **)(*local_24 + 0x90))();
          local_38 = (int *)0x750096;
          FUN_005ecadc(uVar2,iVar4,&local_20);
          local_38 = (int *)0x7500a3;
          local_8 = (**(code **)(*local_20 + 0x34))(local_20,u_roomid_0075020c);
          *in_FS_OFFSET = local_34;
          goto LAB_00750167;
        }
        iVar4 = iVar4 + 1;
        local_10 = local_10 + -1;
      } while (local_10 != 0);
    }
  }
  else {
    local_38 = (int *)0x7500cc;
    FUN_0040d0a8(param_2,&local_34);
    local_38 = (int *)0x7500d7;
    FUN_00405b74(&local_30,local_34);
    local_38 = (int *)0x7500e8;
    (**(code **)(**(int **)(param_1 + 0x69c) + 0x24))(*(int **)(param_1 + 0x69c),local_30,&local_2c)
    ;
    local_38 = (int *)0x7500f8;
    (**(code **)(*local_2c + 0x4c))(local_2c,u_name_00750220,&local_28);
    local_38 = (int *)0x750103;
    FUN_00405564(&local_c,local_28);
    local_38 = (int *)0x75010d;
    local_8 = FUN_0074de0c(param_1,local_c);
    local_38 = (int *)0x75011b;
    FUN_0040d0a8(local_8,&local_40);
    local_38 = (int *)0x750126;
    FUN_00405b74(&local_3c,local_40);
    local_38 = (int *)0x750137;
    (**(code **)(**(int **)(param_1 + 0x698) + 0x24))(*(int **)(param_1 + 0x698),local_3c,&local_38)
    ;
    piVar1 = local_38;
    iVar4 = *local_38;
    local_38 = (int *)0x750144;
    iVar4 = (**(code **)(iVar4 + 0x34))(piVar1,u_roomstatus_007501f0);
    if (extraout_EDX_00 != 0 || iVar4 != 0) {
      local_8 = 0;
    }
  }
  *in_FS_OFFSET = local_34;
LAB_00750167:
  piVar1 = local_20;
  *in_FS_OFFSET = local_28;
  local_20 = (int *)&LAB_007501cf;
  local_24 = (int *)0x75017c;
  FUN_004052dc(&local_40,local_28,piVar1);
  local_24 = (int *)0x750184;
  FUN_004059e8(&local_3c);
  local_24 = (int *)0x75018c;
  FUN_00407300(&local_38);
  local_24 = (int *)0x750194;
  FUN_004052dc(&local_34);
  local_24 = (int *)0x75019c;
  FUN_004059e8(&local_30);
  local_24 = (int *)0x7501a4;
  FUN_00407300(&local_2c);
  local_24 = (int *)0x7501ac;
  FUN_004059e8(&local_28);
  local_24 = (int *)0x7501bf;
  FUN_00405f54(&local_24,PTR_DAT_005e53f8,5);
  local_24 = (int *)0x7501c7;
  FUN_004052dc(&local_c);
  return;
}

