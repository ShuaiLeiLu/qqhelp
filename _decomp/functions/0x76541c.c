// rea decompile_all
// name: FUN_0076541c
// address: 0x76541c
// body: available
// range: 0x76541c-0x76569b inclusive
// range: 0x7656a6-0x7656d6 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x765449 (push 0x7656d7 followed by fs-segment stack chaining); handler 0x7656d7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x765457 (push 0x76569c followed by fs-segment stack chaining); handler 0x76569c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0076541c(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  undefined1 *puVar1;
  char cVar2;
  short sVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  int *extraout_EDX;
  int *unaff_EBX;
  int iVar8;
  undefined4 *in_FS_OFFSET;
  int *local_44;
  int local_40;
  int *local_3c;
  int *local_38;
  int *local_34;
  undefined1 *local_30;
  int *local_2c;
  undefined1 *local_28;
  undefined1 *local_24;
  undefined4 local_14;
  undefined1 auStack_10 [12];
  
  local_24 = auStack_10 + 0xc;
  local_30 = auStack_10 + 0xc;
  iVar7 = 7;
  do {
    iVar7 = iVar7 + -1;
  } while (iVar7 != 0);
  LOCK();
  UNLOCK();
  local_28 = &LAB_007656d7;
  local_2c = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_2c;
  local_34 = &DAT_0076569c;
  local_38 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_38;
  local_3c = (int *)0x765465;
  iVar7 = FUN_00499f18(param_2,param_5,param_4);
  local_3c = (int *)0x765473;
  sVar3 = FUN_00499c38(param_2,param_5,param_4);
  if ((iVar7 != 0) && (DAT_007656e8 == sVar3)) {
    local_3c = (int *)0x7654a8;
    (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x24))
              (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_WhiteList_007656f0,&local_24);
    if (local_24 == (undefined1 *)0x0) {
      local_3c = (int *)0x7654bb;
      FUN_005e5b04(&DAT_00765708,&local_28);
      local_3c = (int *)0x7654d2;
      (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x28))
                (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_WhiteList_007656f0,local_28);
    }
    local_3c = (int *)0x7654dd;
    iVar7 = FUN_00496560(*(undefined4 *)(param_2 + 0x22c));
    if (-1 < iVar7 + -1) {
      iVar8 = 0;
      do {
        local_3c = (int *)0x7654fb;
        FUN_00496590(*(undefined4 *)(param_2 + 0x22c),iVar8);
        local_3c = (int *)0x765500;
        cVar2 = FUN_00495eec();
        if (cVar2 == '\0') {
          local_3c = (int *)0x765511;
          iVar4 = FUN_00496590(*(undefined4 *)(param_2 + 0x22c),iVar8);
          local_3c = (int *)0x765519;
          cVar2 = FUN_006f1f18(*(undefined4 *)(iVar4 + 0xc));
          if (cVar2 == '\0') {
            local_3c = (int *)0x76552e;
            FUN_005e5b04(&DAT_00765714,auStack_10 + -8);
            local_3c = (int *)0x76553b;
            iVar4 = FUN_00496590(*(undefined4 *)(param_2 + 0x22c),iVar8);
            local_3c = *(int **)(*(int *)(iVar4 + 0xc) + 0x24);
            local_40 = *(int *)(*(int *)(iVar4 + 0xc) + 0x20);
            local_44 = (int *)0x765551;
            (**(code **)(*unaff_EBX + 0x38))(unaff_EBX,&DAT_00765720);
            local_44 = (int *)0x765568;
            (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x24))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_WhiteList_007656f0,&local_2c);
            local_44 = (int *)0x765573;
            uVar5 = (**(code **)(*local_2c + 0x90))();
            local_3c = (int *)0x76557b;
            FUN_005ec858(uVar5,unaff_EBX);
          }
        }
        else {
          local_3c = (int *)0x765597;
          (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x24))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_WhiteList_007656f0,&local_30);
          if (local_30 != (undefined1 *)0x0) {
            local_3c = (int *)0x7655b8;
            (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x24))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_WhiteList_007656f0,&local_34);
            local_3c = (int *)0x7655c3;
            iVar4 = (**(code **)(*local_34 + 0x90))();
            iVar4 = *(int *)(iVar4 + 8);
            if (-1 < iVar4 + -1) {
              local_14 = 0;
              do {
                local_3c = (int *)0x7655f1;
                (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x24))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_WhiteList_007656f0,&local_3c);
                iVar6 = *local_3c;
                local_3c = (int *)0x7655fc;
                uVar5 = (**(code **)(iVar6 + 0x90))();
                local_3c = (int *)0x765607;
                FUN_005ecadc(uVar5,local_14,&local_38);
                local_3c = (int *)0x765614;
                local_40 = (**(code **)(*local_38 + 0x34))(local_38,&DAT_00765720);
                local_44 = (int *)0x765623;
                local_3c = extraout_EDX;
                iVar6 = FUN_00496590(*(undefined4 *)(param_2 + 0x22c),iVar8);
                if (*(int **)(*(int *)(iVar6 + 0xc) + 0x24) == local_3c &&
                    *(int *)(*(int *)(iVar6 + 0xc) + 0x20) == local_40) {
                  local_3c = (int *)0x765650;
                  (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x24))
                            (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_WhiteList_007656f0,&local_44)
                  ;
                  local_3c = (int *)0x76565b;
                  uVar5 = (**(code **)(*local_44 + 0x90))();
                  local_3c = (int *)0x765666;
                  FUN_005ec89c(uVar5,local_14,&local_40);
                  break;
                }
                local_14 = local_14 + 1;
                iVar4 = iVar4 + -1;
              } while (iVar4 != 0);
            }
          }
        }
        iVar8 = iVar8 + 1;
        iVar7 = iVar7 + -1;
      } while (iVar7 != 0);
    }
    local_3c = (int *)0x76568a;
    FUN_006c0e10(*(undefined4 *)PTR_DAT_00786530);
    local_3c = (int *)0x765692;
    FUN_0076522c(param_1);
  }
  puVar1 = local_30;
  *in_FS_OFFSET = local_38;
  local_30 = (undefined1 *)0x7656ae;
  FUN_00407300(auStack_10 + -8,local_38,puVar1);
  *in_FS_OFFSET = local_2c;
  local_24 = &LAB_007656de;
  local_28 = (undefined1 *)0x7656ce;
  FUN_00405f54(&local_44,PTR_DAT_005e53f8,9);
  local_28 = (undefined1 *)0x7656d6;
  FUN_00407300(auStack_10 + -8);
  return;
}

