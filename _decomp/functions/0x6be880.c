// rea decompile_all
// name: FUN_006be880
// address: 0x6be880
// body: available
// range: 0x6be880-0x6beb5d inclusive
// range: 0x6beb68-0x6bec21 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6be8a1 (push 0x6bec22 followed by fs-segment stack chaining); handler 0x6bec22 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6be8ba (push 0x6beb5e followed by fs-segment stack chaining); handler 0x6beb5e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006be880(int param_1)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  undefined4 uVar4;
  int *unaff_EBX;
  int iVar5;
  int *unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar6;
  bool bVar7;
  undefined4 local_58;
  undefined4 local_54;
  int *local_50;
  int *local_4c;
  undefined4 local_48;
  undefined4 local_44;
  int *local_40;
  int *local_3c;
  undefined4 local_38;
  int *local_34;
  int *local_30;
  undefined1 *local_2c;
  undefined4 local_28;
  int *local_24;
  undefined4 local_20;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  local_20 = (int *)((int)register0x00000010 + -4);
  local_10 = 10;
  do {
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_24 = (int *)&LAB_006bec22;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_2c = (undefined1 *)0x6be8af;
  local_8 = param_1;
  (**(code **)**(undefined4 **)PTR_DAT_007874e0)();
  local_30 = (int *)&LAB_006beb5e;
  local_34 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  local_38 = 0x6be8d0;
  local_2c = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(**(int **)(local_8 + 4) + 0x24))
            (*(int **)(local_8 + 4),u_WhiteList_006bec38,&local_c);
  uVar6 = local_c == 0;
  if (!(bool)uVar6) {
    local_38 = 0x6be8ed;
    (**(code **)(**(int **)(local_8 + 4) + 0x24))
              (*(int **)(local_8 + 4),u_WhiteList_006bec38,(int)register0x00000010 + -0x14);
    local_38 = 0x6be8fb;
    (**(code **)(*unaff_EBX + 0x8c))(unaff_EBX,&local_10);
    local_38 = 0x6be908;
    FUN_00405cb0(local_10,&DAT_006bec50);
    if (!(bool)uVar6) {
      local_38 = 0x6be921;
      (**(code **)(**(int **)(local_8 + 4) + 0x24))
                (*(int **)(local_8 + 4),u_WhiteList_006bec38,(int)register0x00000010 + -0x18);
      local_38 = 0x6be92c;
      iVar3 = (**(code **)(*unaff_ESI + 0x90))();
      iVar3 = *(int *)(iVar3 + 8);
      if (-1 < iVar3 + -1) {
        iVar5 = 0;
        do {
          local_38 = 0x6be94e;
          (**(code **)(**(int **)(local_8 + 4) + 0x24))
                    (*(int **)(local_8 + 4),u_WhiteList_006bec38,&local_24);
          local_38 = 0x6be959;
          uVar4 = (**(code **)(*local_24 + 0x90))();
          local_38 = 0x6be963;
          FUN_005ecadc(uVar4,iVar5,&local_20);
          local_38 = 0x6be973;
          (**(code **)(*local_20 + 0x4c))(local_20,&DAT_006bec5c,(int)register0x00000010 + -0x1c);
          bVar7 = true;
          local_38 = 0x6be97d;
          FUN_00405cb0(unaff_EDI);
          if (bVar7) {
            local_38 = 0x6be9eb;
            (**(code **)(**(int **)(local_8 + 4) + 0x24))
                      (*(int **)(local_8 + 4),u_WhiteList_006bec38,&local_40);
            local_38 = 0x6be9f6;
            uVar4 = (**(code **)(*local_40 + 0x90))();
            local_38 = 0x6bea00;
            FUN_005ecadc(uVar4,iVar5,&local_3c);
            local_38 = 0x6bea10;
            (**(code **)(*local_3c + 0x4c))(local_3c,&PTR_DAT_006bec68,&local_38);
            uVar4 = local_38;
            bVar7 = true;
            local_38 = 0x6bea1a;
            FUN_00405cb0(uVar4);
            if (!bVar7) {
              local_38 = 0x6bea2f;
              (**(code **)(**(int **)(local_8 + 4) + 0x24))
                        (*(int **)(local_8 + 4),u_WhiteList_006bec38,&local_50);
              local_38 = 0x6bea3a;
              uVar4 = (**(code **)(*local_50 + 0x90))();
              local_38 = 0x6bea44;
              FUN_005ecadc(uVar4,iVar5,&local_4c);
              local_38 = 0x6bea54;
              (**(code **)(*local_4c + 0x4c))(local_4c,&PTR_DAT_006bec68,&local_48);
              local_38 = 0x6bea5f;
              FUN_00405564(&local_44,local_48);
              local_38 = 0x6bea70;
              FUN_0061d138(*(undefined4 *)PTR_DAT_007874e0,local_44,0);
            }
          }
          else {
            local_38 = 0x6be992;
            (**(code **)(**(int **)(local_8 + 4) + 0x24))
                      (*(int **)(local_8 + 4),u_WhiteList_006bec38,&local_34);
            local_38 = 0x6be99d;
            uVar4 = (**(code **)(*local_34 + 0x90))();
            local_38 = 0x6be9a7;
            FUN_005ecadc(uVar4,iVar5,&local_30);
            local_38 = 0x6be9b7;
            (**(code **)(*local_30 + 0x4c))(local_30,&DAT_006bec5c,&local_2c);
            local_38 = 0x6be9c2;
            FUN_00405564(&local_28,local_2c);
            local_38 = 0x6be9d3;
            FUN_0061d138(*(undefined4 *)PTR_DAT_007874e0,local_28,0);
          }
          iVar5 = iVar5 + 1;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
      }
    }
  }
  if (*(int *)PTR_DAT_0078692c != 0) {
    local_38 = 0x6bea94;
    iVar3 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x134));
    if (-1 < iVar3 + -1) {
      iVar5 = 0;
      do {
        iVar1 = *(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x134) + iVar5 * 4);
        local_38 = *(undefined4 *)(iVar1 + 0x24);
        local_3c = *(int **)(iVar1 + 0x20);
        local_40 = (int *)0x6beabc;
        FUN_0040d194(&local_54);
        local_38 = 0x6beacb;
        uVar6 = FUN_007014d8(*(undefined4 *)PTR_DAT_0078692c,local_54);
        *(undefined1 *)(*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x134) + iVar5 * 4) + 0x11e) =
             uVar6;
        iVar5 = iVar5 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
  }
  if (*(int *)PTR_DAT_00786c48 != 0) {
    local_38 = 0x6beb02;
    iVar3 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00786c48 + 0xf4));
    if (-1 < iVar3 + -1) {
      iVar5 = 0;
      do {
        iVar1 = *(int *)(*(int *)(*(int *)PTR_DAT_00786c48 + 0xf4) + iVar5 * 4);
        local_38 = *(undefined4 *)(iVar1 + 0x24);
        local_3c = *(int **)(iVar1 + 0x20);
        local_40 = (int *)0x6beb2a;
        FUN_0040d194(&local_58);
        local_38 = 0x6beb39;
        uVar6 = FUN_006a73b8(*(undefined4 *)PTR_DAT_00786c48,local_58);
        *(undefined1 *)(*(int *)(*(int *)(*(int *)PTR_DAT_00786c48 + 0xf4) + iVar5 * 4) + 0xad) =
             uVar6;
        iVar5 = iVar5 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
  }
  piVar2 = local_20;
  *in_FS_OFFSET = local_34;
  *in_FS_OFFSET = local_28;
  local_20 = (int *)&LAB_006bec2c;
  local_24 = (int *)0x6beb82;
  FUN_00405300(&local_58,2,piVar2);
  local_24 = (int *)0x6beb95;
  FUN_00405f54(&local_50,PTR_DAT_005e53f8,2);
  local_24 = (int *)0x6beb9d;
  FUN_004059e8(&local_48);
  local_24 = (int *)0x6beba5;
  FUN_004052dc(&local_44);
  local_24 = (int *)0x6bebb8;
  FUN_00405f54(&local_40,PTR_DAT_005e53f8,2);
  local_24 = (int *)0x6bebc0;
  FUN_004059e8(&local_38);
  local_24 = (int *)0x6bebd3;
  FUN_00405f54(&local_34,PTR_DAT_005e53f8,2);
  local_24 = (int *)0x6bebdb;
  FUN_004059e8(&local_2c);
  local_24 = (int *)0x6bebe3;
  FUN_004052dc(&local_28);
  local_24 = (int *)0x6bebf6;
  FUN_00405f54(&local_24,PTR_DAT_005e53f8,2);
  local_24 = (int *)0x6bebfe;
  FUN_004059e8((int)register0x00000010 + -0x1c);
  local_24 = (int *)0x6bec11;
  FUN_00405f54((int)register0x00000010 + -0x18,PTR_DAT_005e53f8,2);
  local_24 = (int *)0x6bec19;
  FUN_004059e8(&local_10);
  local_24 = (int *)0x6bec21;
  FUN_00407300(&local_c);
  return;
}

