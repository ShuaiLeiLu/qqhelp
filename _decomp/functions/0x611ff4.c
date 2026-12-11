// rea decompile_all
// name: FUN_00611ff4
// address: 0x611ff4
// body: available
// range: 0x611ff4-0x6120c0 inclusive
// range: 0x6120e9-0x61221f inclusive
// range: 0x61223c-0x612460 inclusive
// range: 0x612489-0x612494 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x612022 (push 0x612472 followed by fs-segment stack chaining); handler 0x612472 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x612096 (push 0x612461 followed by fs-segment stack chaining); handler 0x612461 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int * FUN_00611ff4(int *param_1,char param_2,undefined1 param_3,undefined4 param_4,byte param_5)

{
  undefined2 uVar1;
  undefined1 uVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int *piVar7;
  undefined1 *extraout_EDX;
  undefined1 *puVar8;
  undefined4 *in_FS_OFFSET;
  HGDIOBJ pvVar9;
  undefined4 uVar10;
  undefined4 uStack_60;
  undefined1 *puStack_5c;
  undefined1 *puStack_58;
  undefined4 uStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  undefined2 local_3b;
  undefined1 local_39;
  undefined1 *local_38;
  int local_34;
  undefined2 *local_30;
  int local_2c;
  undefined4 *local_28;
  undefined4 *local_24;
  int local_20;
  int *local_1c;
  int local_18;
  HGDIOBJ local_14;
  int *local_10;
  undefined1 local_9;
  undefined4 local_8;
  
  puStack_4c = (undefined1 *)0x612014;
  local_9 = param_3;
  local_8 = param_1;
  local_10 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
  puStack_50 = &LAB_00612472;
  uStack_54 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_54;
  if (param_2 == '\0') {
    puStack_58 = (undefined1 *)0x612034;
    puStack_4c = (undefined1 *)((int)register0x00000010 + -4);
    (**(code **)(*local_10 + 8))(local_10,local_8);
    puStack_58 = (undefined1 *)0x61203e;
    FUN_0060f090(local_10,6);
    *in_FS_OFFSET = uStack_54;
  }
  else {
    puStack_58 = (undefined1 *)0x612053;
    puStack_4c = (undefined1 *)((int)register0x00000010 + -4);
    iVar3 = (**(code **)(*local_8 + 0x2c))();
    puStack_58 = (undefined1 *)0x61205d;
    iVar4 = (**(code **)(*local_8 + 0x20))();
    if (500000 < iVar3 * iVar4) {
      puStack_58 = (undefined1 *)0x612072;
      FUN_0060f090(local_10,1);
    }
    local_18 = 0;
    local_1c = (int *)0x0;
    local_24 = (undefined4 *)0x0;
    local_28 = (undefined4 *)0x0;
    local_14 = (HGDIOBJ)0x0;
    puStack_5c = &LAB_00612461;
    uStack_60 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_60;
    puStack_58 = (undefined1 *)((int)register0x00000010 + -4);
    local_28 = (undefined4 *)FUN_0060f1f0(PTR_PTR_0060f0f0,1,local_8,6);
    switch(param_2) {
    default:
      FUN_00404cfc();
      *in_FS_OFFSET = uStack_54;
      return local_10;
    case '\x01':
      local_14 = GetStockObject(0xf);
      break;
    case '\x02':
      local_14 = (HGDIOBJ)FUN_00611f9c();
      break;
    case '\x03':
      local_14 = (HGDIOBJ)FUN_00611f40();
      break;
    case '\x04':
      local_14 = (HGDIOBJ)FUN_00611ee4();
      break;
    case '\x05':
      local_14 = (HGDIOBJ)FUN_00611e94();
      break;
    case '\x06':
      local_14 = (HGDIOBJ)FUN_0060ec18();
      break;
    case '\a':
      local_14 = (HGDIOBJ)FUN_00611cec(local_28,1 << (param_5 & 0x1f),8,0);
      break;
    case '\b':
      local_14 = (HGDIOBJ)FUN_00611e2c(local_8,0x100,8,1);
      break;
    case '\t':
      local_14 = (HGDIOBJ)FUN_0043b09c(param_4);
    }
    if (param_2 == '\x04') {
      local_18 = FUN_0060fc38(PTR_PTR_0060f950,1,local_14);
    }
    else if (param_2 == '\x05') {
      local_18 = FUN_0060fbc0(PTR_PTR_0060f8e8,1,local_14);
    }
    else if (param_2 == '\x06') {
      local_18 = FUN_0060fb04(PTR_PTR_0060f87c,1,local_14);
    }
    else if (param_2 == '\a') {
      local_18 = FUN_0060f9f0(PTR_PTR_0060f814,1,local_14);
    }
    else {
      local_18 = FUN_0060f9f0(PTR_PTR_0060f814,1,local_14);
    }
    if (*(int *)(local_18 + 4) != 0) {
      switch(local_9) {
      case 0:
        iVar3 = local_18;
        uVar5 = (**(code **)(*local_8 + 0x2c))();
        local_1c = (int *)FUN_0061002c(PTR_PTR_0060fcd0,1,uVar5,iVar3);
        break;
      case 1:
        iVar3 = local_18;
        uVar5 = (**(code **)(*local_8 + 0x2c))();
        local_1c = (int *)FUN_006100e0(PTR_PTR_0060fd38,1,uVar5,iVar3);
        break;
      case 2:
        iVar3 = local_18;
        uVar5 = (**(code **)(*local_8 + 0x2c))();
        local_1c = (int *)FUN_00610994(PTR_PTR_0060fe14,1,uVar5,iVar3);
        break;
      case 3:
        iVar3 = local_18;
        uVar5 = (**(code **)(*local_8 + 0x2c))();
        local_1c = (int *)FUN_00610a4c(PTR_PTR_0060fe80,1,uVar5,iVar3);
        break;
      case 4:
        iVar3 = local_18;
        uVar5 = (**(code **)(*local_8 + 0x2c))();
        local_1c = (int *)FUN_00610b00(PTR_PTR_0060feec,1,uVar5,iVar3);
        break;
      case 5:
        iVar3 = local_18;
        uVar5 = (**(code **)(*local_8 + 0x2c))();
        local_1c = (int *)FUN_00610bc4(PTR_PTR_0060ff58,1,uVar5,iVar3);
        break;
      case 6:
        iVar3 = local_18;
        uVar5 = (**(code **)(*local_8 + 0x2c))();
        local_1c = (int *)FUN_00611370(PTR_PTR_0060ffc4,1,uVar5,iVar3);
        break;
      default:
        FUN_00404cfc();
        *in_FS_OFFSET = uStack_54;
        return local_10;
      }
      uVar10 = 3;
      uVar5 = (**(code **)(*local_8 + 0x2c))();
      uVar6 = (**(code **)(*local_8 + 0x20))();
      pvVar9 = local_14;
      local_24 = (undefined4 *)FUN_0060f280(PTR_PTR_0060f14c,1,local_10,local_14,uVar6,uVar5,uVar10)
      ;
      local_20 = 0;
      while (iVar3 = (**(code **)(*local_8 + 0x20))(), local_20 < iVar3) {
        local_2c = (**(code **)*local_28)(local_28,local_20);
        local_34 = (**(code **)*local_24)(local_24,local_20);
        local_30 = (undefined2 *)(local_1c[2] * 3 + local_2c);
        puVar8 = extraout_EDX;
        local_38 = (undefined1 *)(local_1c[2] + local_34);
        while ((local_1c[2] < local_1c[4] && (-1 < local_1c[2]))) {
          uVar1 = *local_30;
          local_39 = *(undefined1 *)(local_30 + 1);
          local_3b._0_1_ = (undefined1)uVar1;
          uVar6 = CONCAT31((int3)((uint)local_30 >> 8),(undefined1)local_3b);
          local_3b._1_1_ = (undefined1)((ushort)uVar1 >> 8);
          uVar2 = local_3b._1_1_;
          local_3b = uVar1;
          uVar2 = (**(code **)(*local_1c + 4))
                            (local_1c,CONCAT31((int3)(CONCAT22((short)((uint)puVar8 >> 0x10),uVar1)
                                                     >> 8),local_39),uVar2,&local_3b,
                             (int)&local_3b + 1,&local_39,uVar6);
          *local_38 = uVar2;
          local_30 = (undefined2 *)((int)local_30 + local_1c[1] * 3);
          puVar8 = local_38;
          local_38 = local_38 + local_1c[1];
        }
        local_20 = local_20 + 1;
        (**(code **)(*local_1c + 8))();
      }
      piVar7 = (int *)0x0;
      *in_FS_OFFSET = pvVar9;
      if (local_18 != 0) {
        piVar7 = (int *)FUN_004043ac(local_18,pvVar9,uVar5,&DAT_00612468);
      }
      if (local_1c != (int *)0x0) {
        piVar7 = (int *)FUN_004043ac(local_1c);
      }
      if (local_24 != (undefined4 *)0x0) {
        piVar7 = (int *)FUN_004043ac(local_24);
      }
      if (local_28 != (undefined4 *)0x0) {
        piVar7 = (int *)FUN_004043ac(local_28);
      }
      if (local_14 != (HGDIOBJ)0x0) {
        piVar7 = (int *)DeleteObject(local_14);
      }
      return piVar7;
    }
    FUN_00404cfc();
    *in_FS_OFFSET = uStack_54;
  }
  return local_10;
}

