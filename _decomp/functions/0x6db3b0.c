// rea decompile_all
// name: FUN_006db3b0
// address: 0x6db3b0
// body: available
// range: 0x6db3b0-0x6db6c9 inclusive
// range: 0x6db6d4-0x6db6e9 inclusive
// range: 0x6db6f4-0x6db734 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6db3d9 (push 0x6db735 followed by fs-segment stack chaining); handler 0x6db735 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6db3e7 (push 0x6db6ea followed by fs-segment stack chaining); handler 0x6db6ea lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6db453 (push 0x6db6ca followed by fs-segment stack chaining); handler 0x6db6ca lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006db3b0(undefined4 param_1,undefined4 param_2)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  int *local_50;
  int *local_4c;
  int *local_48;
  int *local_44;
  int *local_40;
  int *local_3c;
  int *local_38;
  int *local_34;
  int *local_30;
  int *local_2c;
  int *local_28;
  int *local_24;
  undefined1 *local_20;
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  iVar6 = 9;
  do {
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  local_20 = (undefined1 *)0x6db3ce;
  local_8 = param_2;
  FUN_0040578c(param_2);
  local_24 = &DAT_006db735;
  local_28 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_30 = &DAT_006db6ea;
  local_34 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  local_38 = (int *)0x6db3f5;
  local_2c = (int *)((int)register0x00000010 + -4);
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00405b74(&local_20,local_8);
  local_38 = (int *)0x6db400;
  FUN_005e5b04(local_20,&local_c);
  if (local_c != (int *)0x0) {
    local_38 = (int *)0x6db413;
    iVar6 = (**(code **)(*local_c + 0x5c))(local_c,u_orderCfg_006db748);
    if (iVar6 != 0) {
      local_38 = (int *)0x6db431;
      iVar6 = (**(code **)(*local_c + 0x5c))(local_c,u_orderCfg_006db748);
      iVar6 = *(int *)(iVar6 + 8);
      if (-1 < iVar6 + -1) {
        local_10 = 0;
        do {
          local_3c = (int *)&LAB_006db6ca;
          local_40 = (int *)*in_FS_OFFSET;
          *in_FS_OFFSET = &local_40;
          local_44 = (int *)0x6db463;
          local_38 = (int *)((int)register0x00000010 + -4);
          uVar2 = (**(code **)(*local_c + 0x5c))(local_c,u_orderCfg_006db748);
          local_44 = (int *)0x6db46e;
          FUN_005ecadc(uVar2,local_10,&local_24);
          local_44 = (int *)0x6db47b;
          iVar3 = (**(code **)(*local_24 + 0x5c))(local_24,u_condition_crop_006db760);
          iVar3 = *(int *)(iVar3 + 8);
          if (-1 < iVar3 + -1) {
            iVar7 = 0;
            do {
              local_44 = (int *)0x6db497;
              uVar2 = (**(code **)(*local_c + 0x5c))(local_c,u_orderCfg_006db748);
              local_44 = (int *)0x6db4a2;
              FUN_005ecadc(uVar2,local_10,&local_2c);
              local_44 = (int *)0x6db4af;
              uVar2 = (**(code **)(*local_2c + 0x5c))(local_2c,u_condition_crop_006db760);
              local_44 = (int *)0x6db4b9;
              FUN_005ecadc(uVar2,iVar7,&local_28);
              local_44 = (int *)0x6db4c6;
              iVar4 = (**(code **)(*local_28 + 0x34))(local_28,u_type_006db784);
              if (iVar4 == 5) {
                local_44 = (int *)0x6db4dc;
                uVar2 = (**(code **)(*local_c + 0x5c))(local_c,u_orderCfg_006db748);
                local_44 = (int *)0x6db4e7;
                FUN_005ecadc(uVar2,local_10,&local_34);
                local_44 = (int *)0x6db4f4;
                uVar2 = (**(code **)(*local_34 + 0x5c))(local_34,u_condition_crop_006db760);
                local_44 = (int *)0x6db4fe;
                FUN_005ecadc(uVar2,iVar7,&local_30);
                local_44 = (int *)0x6db50b;
                uVar2 = (**(code **)(*local_30 + 0x34))(local_30,u_itemid_006db794);
                local_44 = (int *)0x6db51b;
                iVar4 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar2);
                if (iVar4 != 0) {
                  *(undefined1 *)(iVar4 + 0x1d) = 1;
                  local_44 = (int *)0x6db53e;
                  iVar5 = FUN_00406858(*(undefined4 *)
                                        (*(int *)PTR_DAT_00787630 + 0x10 + local_10 * 4));
                  local_44 = (int *)(iVar5 + 1);
                  local_48 = (int *)0x6db562;
                  FUN_00406a34(*(int *)PTR_DAT_00787630 + 0x10 + local_10 * 4,PTR_DAT_006c1258,1);
                  *(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 0x10 + local_10 * 4) + iVar5 * 4) =
                       iVar4;
                }
              }
              iVar7 = iVar7 + 1;
              iVar3 = iVar3 + -1;
            } while (iVar3 != 0);
          }
          local_44 = (int *)0x6db58e;
          uVar2 = (**(code **)(*local_c + 0x5c))(local_c,u_orderCfg_006db748);
          local_44 = (int *)0x6db599;
          FUN_005ecadc(uVar2,local_10,&local_38);
          local_44 = (int *)0x6db5a6;
          iVar3 = (**(code **)(*local_38 + 0x34))(local_38,&DAT_006db7a8);
          if ((iVar3 != 2) && (iVar3 != 4)) {
            local_44 = (int *)0x6db5c5;
            uVar2 = (**(code **)(*local_c + 0x5c))(local_c,u_orderCfg_006db748);
            local_44 = (int *)0x6db5d0;
            FUN_005ecadc(uVar2,local_10,&local_3c);
            local_44 = (int *)0x6db5dd;
            iVar3 = (**(code **)(*local_3c + 0x5c))(local_3c,u_condition_product_006db7b4);
            iVar3 = *(int *)(iVar3 + 8);
            if (-1 < iVar3 + -1) {
              iVar7 = 0;
              do {
                local_44 = (int *)0x6db5f9;
                uVar2 = (**(code **)(*local_c + 0x5c))(local_c,u_orderCfg_006db748);
                local_44 = (int *)0x6db604;
                FUN_005ecadc(uVar2,local_10,&local_44);
                piVar1 = local_44;
                iVar4 = *local_44;
                local_44 = (int *)0x6db611;
                uVar2 = (**(code **)(iVar4 + 0x5c))(piVar1,u_condition_product_006db7b4);
                local_44 = (int *)0x6db61b;
                FUN_005ecadc(uVar2,iVar7,&local_40);
                local_44 = (int *)0x6db628;
                iVar4 = (**(code **)(*local_40 + 0x34))(local_40,u_type_006db784);
                if (iVar4 == 0x51) {
                  local_44 = (int *)0x6db63e;
                  uVar2 = (**(code **)(*local_c + 0x5c))(local_c,u_orderCfg_006db748);
                  local_44 = (int *)0x6db649;
                  FUN_005ecadc(uVar2,local_10,&local_4c);
                  local_44 = (int *)0x6db656;
                  uVar2 = (**(code **)(*local_4c + 0x5c))(local_4c,u_condition_product_006db7b4);
                  local_44 = (int *)0x6db660;
                  FUN_005ecadc(uVar2,iVar7,&local_48);
                  local_44 = (int *)0x6db66d;
                  uVar2 = (**(code **)(*local_48 + 0x34))(local_48,u_itemid_006db794);
                  local_44 = (int *)0x6db67d;
                  iVar4 = FUN_0070c0e4(*(undefined4 *)PTR_DAT_0078692c,uVar2);
                  if (iVar4 != 0) {
                    local_44 = (int *)0x6db693;
                    uVar2 = (**(code **)(*local_c + 0x5c))(local_c,u_orderCfg_006db748);
                    local_44 = (int *)0x6db69e;
                    FUN_005ecadc(uVar2,local_10,&local_50);
                    local_44 = (int *)0x6db6ab;
                    uVar2 = (**(code **)(*local_50 + 0x34))(local_50,&DAT_006db7a8);
                    *(undefined4 *)(iVar4 + 0x18) = uVar2;
                    *(undefined1 *)(iVar4 + 0x15) = 1;
                  }
                }
                iVar7 = iVar7 + 1;
                iVar3 = iVar3 + -1;
              } while (iVar3 != 0);
            }
          }
          *in_FS_OFFSET = local_40;
          local_10 = local_10 + 1;
          iVar6 = iVar6 + -1;
        } while (iVar6 != 0);
      }
      piVar1 = local_2c;
      *in_FS_OFFSET = local_34;
      local_2c = (int *)0x6db6fc;
      FUN_00407300(&local_c,local_34,piVar1);
      goto LAB_006db6fc;
    }
  }
  *in_FS_OFFSET = local_34;
LAB_006db6fc:
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_006db73c;
  local_24 = (int *)0x6db71c;
  FUN_00405f54(&local_50,PTR_DAT_005e53f8,0xc);
  local_24 = (int *)0x6db724;
  FUN_004059e8(&local_20);
  local_24 = (int *)0x6db72c;
  FUN_00407300(&local_c);
  local_24 = (int *)0x6db734;
  FUN_004052dc(&local_8);
  return;
}

