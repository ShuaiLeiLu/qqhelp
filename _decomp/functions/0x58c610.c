// rea decompile_all
// name: FUN_0058c610
// address: 0x58c610
// body: available
// range: 0x58c610-0x58c837 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x58c631 (push 0x58c838 followed by fs-segment stack chaining); handler 0x58c838 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0058c610(int *param_1,undefined4 param_2)

{
  int *piVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  undefined4 unaff_EBX;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined1 local_5c;
  undefined4 local_58;
  undefined1 local_54;
  undefined4 local_50;
  undefined1 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  int local_38;
  undefined1 local_34;
  undefined1 local_2c;
  undefined4 local_28;
  undefined4 *local_24;
  undefined4 local_20;
  undefined1 *local_1c;
  undefined4 local_18;
  undefined4 local_c;
  undefined1 local_8 [4];
  
  local_18 = local_8 + 4;
  iVar4 = 0xe;
  do {
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  local_1c = &LAB_0058c838;
  local_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_20;
  local_c = 0;
  do {
    piVar1 = (int *)param_1[2];
    uVar5 = piVar1 == (int *)0x0;
    if ((bool)uVar5) {
      local_24 = (undefined4 *)0x58c654;
      FUN_004052dc(local_8 + -8);
    }
    else {
      local_24 = (undefined4 *)0x58c64a;
      (**(code **)(*piVar1 + 0x14))(piVar1,local_8 + -8);
    }
    local_24 = (undefined4 *)0x58c65f;
    FUN_004056e8(unaff_EBX,param_2);
    if ((bool)uVar5) {
      local_38 = local_c;
      local_34 = 0;
      local_2c = 0xb;
      local_24 = (undefined4 *)CONCAT31((int3)((uint)&local_18 >> 8),0xb);
      local_28 = 0x58c691;
      (**(code **)(*param_1 + 0x14))(param_1,&local_3c);
      local_20 = local_3c;
      local_1c = (undefined1 *)CONCAT31(local_1c._1_3_,0xb);
      local_28 = 0x58c6ad;
      FUN_0040e878(s_parent_d_____s___this_endtag_____0058c850,&local_38,3);
      local_24 = (undefined4 *)local_18;
      local_28 = 0x58c6bc;
      (**(code **)(*param_1 + 0xc))(param_1,param_1,1);
      local_28 = 0x58c6c6;
      (**(code **)(*param_1 + 0x14))(param_1,&local_40);
      local_28 = 0x58c6dd;
      cVar3 = (**(code **)(**(int **)(param_1[1] + 0x80) + 0x8c))
                        (*(int **)(param_1[1] + 0x80),local_40,local_8 + -0xc);
      if (cVar3 == '\0') {
        local_24 = (undefined4 *)0x58c6ef;
        (**(code **)(*param_1 + 0x14))(param_1,&local_44);
        local_24 = (undefined4 *)0x58c700;
        (**(code **)(**(int **)(param_1[1] + 0x80) + 0x38))(*(int **)(param_1[1] + 0x80),local_44);
      }
      break;
    }
    if ((param_1[2] != 0) && (*(int *)(param_1[2] + 8) != 0)) {
      local_24 = &local_48;
      local_28 = 0x58c728;
      (**(code **)(*param_1 + 0x14))(param_1,&local_64);
      local_60 = local_64;
      local_5c = 0xb;
      local_28 = 0x58c73d;
      (**(code **)(*(int *)param_1[2] + 0x14))((int *)param_1[2],&local_68);
      local_58 = local_68;
      local_54 = 0xb;
      local_28 = 0x58c755;
      (**(code **)(**(int **)(param_1[2] + 8) + 0x14))(*(int **)(param_1[2] + 8),&local_6c);
      local_50 = local_6c;
      local_4c = 0xb;
      local_28 = 0x58c771;
      FUN_0040e878(s_moving_node___s__from_parent___s_0058c89c,&local_60,2);
      local_24 = (undefined4 *)local_48;
      local_28 = 0x58c780;
      (**(code **)(*param_1 + 0xc))(param_1,param_1,0);
      local_28 = 0x58c78b;
      (**(code **)(*(int *)param_1[2] + 0x14))((int *)param_1[2],&local_70);
      local_28 = 0x58c7a2;
      cVar3 = (**(code **)(**(int **)(param_1[1] + 0x80) + 0x8c))
                        (*(int **)(param_1[1] + 0x80),local_70,local_8 + -0xc);
      if (cVar3 == '\0') {
        local_28 = 0x58c7b4;
        (**(code **)(**(int **)(param_1[2] + 8) + 0x14))(*(int **)(param_1[2] + 8),&local_74);
        local_28 = 0x58c7c5;
        (**(code **)(**(int **)(param_1[1] + 0x80) + 0x38))(*(int **)(param_1[1] + 0x80),local_74);
      }
      local_28 = 0x58c7d2;
      (**(code **)(*(int *)param_1[2] + 0xa4))((int *)param_1[2],param_1);
      local_28 = 0x58c7e2;
      (**(code **)(**(int **)(param_1[2] + 8) + 0x9c))(*(int **)(param_1[2] + 8),param_1);
    }
    local_c = local_c + 1;
    local_24 = (undefined4 *)0x58c7ed;
    iVar4 = FUN_0040559c(unaff_EBX);
  } while (iVar4 != 0);
  puVar2 = local_18;
  *in_FS_OFFSET = local_20;
  local_18 = &LAB_0058c83f;
  local_1c = (undefined1 *)0x58c812;
  FUN_00405300(&local_74,5,puVar2);
  local_1c = (undefined1 *)0x58c81a;
  FUN_004052dc(&local_48);
  local_1c = (undefined1 *)0x58c827;
  FUN_00405300(&local_44,3);
  local_1c = (undefined1 *)0x58c82f;
  FUN_004052dc(&local_18);
  local_1c = (undefined1 *)0x58c837;
  FUN_004052dc(local_8 + -8);
  return;
}

