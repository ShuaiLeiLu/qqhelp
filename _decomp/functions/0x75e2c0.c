// rea decompile_all
// name: FUN_0075e2c0
// address: 0x75e2c0
// body: available
// range: 0x75e2c0-0x75ec1e inclusive
// range: 0x75ec3a-0x75ec70 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x75e2e3 (push 0x75ec93 followed by fs-segment stack chaining); handler 0x75ec93 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x75e36a (push 0x75ec71 followed by fs-segment stack chaining); handler 0x75ec71 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x75e378 (push 0x75ec1f followed by fs-segment stack chaining); handler 0x75ec1f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0075e2c0(int param_1,int param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined1 *unaff_ESI;
  undefined1 *puVar5;
  int iVar6;
  undefined1 *unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined *local_5c;
  undefined1 *local_58;
  undefined1 *local_54;
  undefined1 *local_50;
  undefined1 *local_4c;
  undefined1 *local_48;
  undefined1 *local_44;
  undefined1 *local_40;
  undefined1 *local_3c;
  undefined1 *local_38;
  undefined1 *local_34;
  undefined4 local_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  undefined1 *local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  iVar4 = 0xb;
  do {
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  local_20 = &LAB_0075ec93;
  local_24 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_28 = (undefined1 *)0x75e2f4;
  puVar1 = (undefined1 *)FUN_00406858(*(undefined4 *)(param_2 + 0xa0));
  local_2c = (undefined1 *)0x75e313;
  local_28 = puVar1;
  FUN_00406a34(param_1 + 0x7cc,PTR_DAT_006eb4f4,1);
  if (-1 < (int)(puVar1 + -1)) {
    iVar4 = 0;
    puVar5 = puVar1;
    do {
      local_28 = (undefined1 *)0x75e347;
      FUN_0040616c(*(int *)(param_1 + 0x7cc) + iVar4 * 0x68,*(int *)(param_2 + 0xa0) + iVar4 * 0x68,
                   PTR_DAT_006eb4d0);
      iVar4 = iVar4 + 1;
      puVar5 = puVar5 + -1;
    } while (puVar5 != (undefined1 *)0x0);
  }
  local_28 = (undefined1 *)0x75e35f;
  FUN_00496674(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c));
  local_2c = &LAB_0075ec71;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  local_38 = &LAB_0075ec1f;
  local_3c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_3c;
  local_40 = (undefined1 *)0x75e38f;
  local_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_28 = (undefined *)((int)register0x00000010 + -4);
  iVar4 = FUN_00496560(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c));
  if ((int)puVar1 < iVar4) {
    local_40 = (undefined1 *)0x75e3ac;
    iVar4 = FUN_00496560(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c));
    iVar4 = iVar4 + -1;
    if ((int)puVar1 - iVar4 == 0 || (int)puVar1 < iVar4) {
      iVar6 = ((int)puVar1 - iVar4) + -1;
      do {
        local_40 = (undefined1 *)0x75e3cd;
        FUN_00496e68(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar4);
        iVar4 = iVar4 + -1;
        iVar6 = iVar6 + 1;
      } while (iVar6 != 0);
    }
    local_40 = (undefined1 *)0x75e3df;
    iVar4 = FUN_00406858(*(undefined4 *)(param_1 + 0x7cc));
    if (-1 < iVar4 + -1) {
      iVar6 = 0;
      do {
        local_40 = (undefined1 *)0x75e403;
        uVar2 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar6);
        local_40 = (undefined1 *)0x75e417;
        FUN_00496048(uVar2,*(int *)(param_1 + 0x7cc) + iVar6 * 0x68);
        local_40 = (undefined1 *)0x75e43c;
        FUN_0040d0a8(*(int *)(*(int *)(param_1 + 0x7cc) + iVar6 * 0x68) % *(int *)PTR_DAT_00787210 +
                     1,(int)register0x00000010 + -0x14);
        local_44 = (undefined *)0x75e456;
        local_40 = unaff_ESI;
        uVar2 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar6);
        puVar1 = local_40;
        local_40 = (undefined1 *)0x75e45c;
        FUN_00495f98(uVar2,puVar1);
        if (*(char *)(*(int *)(param_1 + 0x7cc) + 0x18 + iVar6 * 0x68) != '\0') {
          local_40 = (undefined1 *)0x75e485;
          iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar6);
          local_40 = (undefined1 *)0x75e495;
          FUN_004055e8((int)register0x00000010 + -0x18,&DAT_0075ecac,*(undefined4 *)(iVar3 + 0x24));
          local_44 = (undefined *)0x75e4af;
          local_40 = unaff_EDI;
          uVar2 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar6);
          puVar1 = local_40;
          local_40 = (undefined1 *)0x75e4b5;
          FUN_00495f98(uVar2,puVar1);
        }
        if (*(char *)(*(int *)(param_1 + 0x7cc) + 0x19 + iVar6 * 0x68) == '\0') {
          local_40 = (undefined1 *)0x75e61f;
          iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar6);
          local_40 = (undefined1 *)0x75e62e;
          (**(code **)(**(int **)(iVar3 + 8) + 0x20))(*(int **)(iVar3 + 8),0,&LAB_0075ecc4);
          local_40 = (undefined1 *)0x75e644;
          iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar6);
          local_40 = (undefined1 *)0x75e653;
          (**(code **)(**(int **)(iVar3 + 8) + 0x20))(*(int **)(iVar3 + 8),1,0);
          local_40 = (undefined1 *)0x75e669;
          iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar6);
          local_40 = (undefined1 *)0x75e678;
          (**(code **)(**(int **)(iVar3 + 8) + 0x20))(*(int **)(iVar3 + 8),2,0);
          local_40 = (undefined1 *)0x75e68e;
          iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar6);
          local_40 = (undefined1 *)0x75e69d;
          (**(code **)(**(int **)(iVar3 + 8) + 0x20))(*(int **)(iVar3 + 8),3,0);
        }
        else {
          local_40 = (undefined1 *)0x75e4e2;
          iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar6);
          local_40 = (undefined1 *)0x75e4ff;
          (**(code **)(**(int **)(iVar3 + 8) + 0x20))
                    (*(int **)(iVar3 + 8),0,
                     *(undefined4 *)
                      (*(int *)(*(int *)(param_1 + 0x7cc) + 0xc + iVar6 * 0x68) + 0x10));
          local_40 = (undefined1 *)0x75e51a;
          FUN_0040d0a8(*(undefined4 *)
                        (*(int *)(*(int *)(param_1 + 0x7cc) + 0xc + iVar6 * 0x68) + 0x14),&local_1c)
          ;
          local_40 = local_1c;
          local_44 = (undefined *)0x75e534;
          iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar6);
          puVar1 = local_40;
          local_40 = (undefined1 *)0x75e542;
          (**(code **)(**(int **)(iVar3 + 8) + 0x20))(*(int **)(iVar3 + 8),1,puVar1);
          if (*(int *)(*(int *)(*(int *)(param_1 + 0x7cc) + 0xc + iVar6 * 0x68) + 0x58) <
              *(int *)(*(int *)(param_1 + 0x7cc) + 0x10 + iVar6 * 0x68)) {
            local_40 = (undefined1 *)0x75e5f5;
            iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar6);
            local_40 = (undefined1 *)0x75e604;
            (**(code **)(**(int **)(iVar3 + 8) + 0x20))(*(int **)(iVar3 + 8),2,0);
          }
          else {
            local_40 = (undefined1 *)0x75e57f;
            FUN_0040d0a8(*(undefined4 *)(*(int *)(param_1 + 0x7cc) + 0x10 + iVar6 * 0x68),&local_24)
            ;
            local_40 = local_24;
            local_44 = &DAT_0075ecb8;
            local_48 = (undefined1 *)0x75e5a2;
            FUN_0040d0a8(*(undefined4 *)
                          (*(int *)(*(int *)(param_1 + 0x7cc) + 0xc + iVar6 * 0x68) + 0x58),
                         &local_28);
            local_48 = local_28;
            local_4c = (undefined1 *)0x75e5b2;
            FUN_0040565c(&local_20,3);
            local_4c = local_20;
            local_50 = (undefined1 *)0x75e5cc;
            iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar6);
            puVar1 = local_4c;
            local_4c = (undefined1 *)0x75e5da;
            (**(code **)(**(int **)(iVar3 + 8) + 0x20))(*(int **)(iVar3 + 8),2,puVar1);
          }
        }
        iVar6 = iVar6 + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
  }
  else {
    local_40 = (undefined1 *)0x75e6b8;
    iVar4 = FUN_00406858(*(undefined4 *)(param_1 + 0x7cc));
    if (-1 < iVar4 + -1) {
      iVar6 = 0;
      do {
        local_40 = (undefined1 *)0x75e6da;
        iVar3 = FUN_00496560(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c));
        if (iVar6 < iVar3) {
          local_40 = (undefined1 *)0x75e975;
          uVar2 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar6);
          local_40 = (undefined1 *)0x75e989;
          FUN_00496048(uVar2,*(int *)(param_1 + 0x7cc) + iVar6 * 0x68);
          local_40 = (undefined1 *)0x75e9ae;
          FUN_0040d0a8(*(int *)(*(int *)(param_1 + 0x7cc) + iVar6 * 0x68) % *(int *)PTR_DAT_00787210
                       + 1,&local_48);
          local_40 = local_48;
          local_44 = (undefined *)0x75e9c8;
          uVar2 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar6);
          puVar1 = local_40;
          local_40 = (undefined1 *)0x75e9ce;
          FUN_00495f98(uVar2,puVar1);
          if (*(char *)(*(int *)(param_1 + 0x7cc) + 0x18 + iVar6 * 0x68) != '\0') {
            local_40 = (undefined1 *)0x75e9f7;
            iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar6);
            local_40 = (undefined1 *)0x75ea07;
            FUN_004055e8(&local_4c,&DAT_0075ecac,*(undefined4 *)(iVar3 + 0x24));
            local_40 = local_4c;
            local_44 = (undefined *)0x75ea21;
            uVar2 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar6);
            puVar1 = local_40;
            local_40 = (undefined1 *)0x75ea27;
            FUN_00495f98(uVar2,puVar1);
          }
          if (*(char *)(*(int *)(param_1 + 0x7cc) + 0x19 + iVar6 * 0x68) == '\0') {
            local_40 = (undefined1 *)0x75eb91;
            iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar6);
            local_40 = (undefined1 *)0x75eb9e;
            (**(code **)(**(int **)(iVar3 + 8) + 0x38))(*(int **)(iVar3 + 8),&LAB_0075ecc4);
            local_40 = (undefined1 *)0x75ebb4;
            iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar6);
            local_40 = (undefined1 *)0x75ebc3;
            (**(code **)(**(int **)(iVar3 + 8) + 0x20))(*(int **)(iVar3 + 8),1,0);
            local_40 = (undefined1 *)0x75ebd9;
            iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar6);
            local_40 = (undefined1 *)0x75ebe8;
            (**(code **)(**(int **)(iVar3 + 8) + 0x20))(*(int **)(iVar3 + 8),2,0);
            local_40 = (undefined1 *)0x75ebfe;
            iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar6);
            local_40 = (undefined1 *)0x75ec0d;
            (**(code **)(**(int **)(iVar3 + 8) + 0x20))(*(int **)(iVar3 + 8),3,0);
          }
          else {
            local_40 = (undefined1 *)0x75ea54;
            iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar6);
            local_40 = (undefined1 *)0x75ea71;
            (**(code **)(**(int **)(iVar3 + 8) + 0x20))
                      (*(int **)(iVar3 + 8),0,
                       *(undefined4 *)
                        (*(int *)(*(int *)(param_1 + 0x7cc) + 0xc + iVar6 * 0x68) + 0x10));
            local_40 = (undefined1 *)0x75ea8c;
            FUN_0040d0a8(*(undefined4 *)
                          (*(int *)(*(int *)(param_1 + 0x7cc) + 0xc + iVar6 * 0x68) + 0x14),
                         &local_50);
            local_40 = local_50;
            local_44 = (undefined *)0x75eaa6;
            iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar6);
            puVar1 = local_40;
            local_40 = (undefined1 *)0x75eab4;
            (**(code **)(**(int **)(iVar3 + 8) + 0x20))(*(int **)(iVar3 + 8),1,puVar1);
            if (*(int *)(*(int *)(*(int *)(param_1 + 0x7cc) + 0xc + iVar6 * 0x68) + 0x58) <
                *(int *)(*(int *)(param_1 + 0x7cc) + 0x10 + iVar6 * 0x68)) {
              local_40 = (undefined1 *)0x75eb67;
              iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar6);
              local_40 = (undefined1 *)0x75eb76;
              (**(code **)(**(int **)(iVar3 + 8) + 0x20))(*(int **)(iVar3 + 8),2,0);
            }
            else {
              local_40 = (undefined1 *)0x75eaf1;
              FUN_0040d0a8(*(undefined4 *)(*(int *)(param_1 + 0x7cc) + 0x10 + iVar6 * 0x68),
                           &local_58);
              local_40 = local_58;
              local_44 = &DAT_0075ecb8;
              local_48 = (undefined1 *)0x75eb14;
              FUN_0040d0a8(*(undefined4 *)
                            (*(int *)(*(int *)(param_1 + 0x7cc) + 0xc + iVar6 * 0x68) + 0x58),
                           &local_5c);
              local_48 = local_5c;
              local_4c = (undefined1 *)0x75eb24;
              FUN_0040565c(&local_54,3);
              local_4c = local_54;
              local_50 = (undefined1 *)0x75eb3e;
              iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar6);
              puVar1 = local_4c;
              local_4c = (undefined1 *)0x75eb4c;
              (**(code **)(**(int **)(iVar3 + 8) + 0x20))(*(int **)(iVar3 + 8),2,puVar1);
            }
          }
        }
        else {
          if (*(char *)(*(int *)(param_1 + 0x7cc) + 0x18 + iVar6 * 0x68) == '\0') {
            local_40 = (undefined1 *)0x75e774;
            FUN_0040d0a8(*(int *)(*(int *)(param_1 + 0x7cc) + iVar6 * 0x68) %
                         *(int *)PTR_DAT_00787210 + 1,&local_34);
            local_40 = (undefined1 *)0x75e797;
            (**(code **)(**(int **)(param_1 + 0x5cc) + 0xd4))
                      (*(int **)(param_1 + 0x5cc),local_34,*(int *)(param_1 + 0x7cc) + iVar6 * 0x68)
            ;
          }
          else {
            local_40 = (undefined1 *)0x75e71a;
            FUN_0040d0a8(*(int *)(*(int *)(param_1 + 0x7cc) + iVar6 * 0x68) %
                         *(int *)PTR_DAT_00787210 + 1,&local_30);
            local_40 = (undefined1 *)0x75e72a;
            FUN_004055e8(&local_2c,&DAT_0075ecac,local_30);
            local_40 = (undefined1 *)0x75e74d;
            (**(code **)(**(int **)(param_1 + 0x5cc) + 0xd4))
                      (*(int **)(param_1 + 0x5cc),local_2c,*(int *)(param_1 + 0x7cc) + iVar6 * 0x68)
            ;
          }
          if (*(char *)(*(int *)(param_1 + 0x7cc) + 0x19 + iVar6 * 0x68) == '\0') {
            local_40 = (undefined1 *)0x75e8ed;
            iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar6);
            local_40 = (undefined1 *)0x75e8fa;
            (**(code **)(**(int **)(iVar3 + 8) + 0x38))(*(int **)(iVar3 + 8),&LAB_0075ecc4);
            local_40 = (undefined1 *)0x75e910;
            iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar6);
            local_40 = (undefined1 *)0x75e91a;
            (**(code **)(**(int **)(iVar3 + 8) + 0x38))(*(int **)(iVar3 + 8),0);
            local_40 = (undefined1 *)0x75e930;
            iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar6);
            local_40 = (undefined1 *)0x75e93a;
            (**(code **)(**(int **)(iVar3 + 8) + 0x38))(*(int **)(iVar3 + 8),0);
          }
          else {
            local_40 = (undefined1 *)0x75e7c4;
            iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar6);
            local_40 = (undefined1 *)0x75e7df;
            (**(code **)(**(int **)(iVar3 + 8) + 0x38))
                      (*(int **)(iVar3 + 8),
                       *(undefined4 *)
                        (*(int *)(*(int *)(param_1 + 0x7cc) + 0xc + iVar6 * 0x68) + 0x10));
            local_40 = (undefined1 *)0x75e7fa;
            FUN_0040d0a8(*(undefined4 *)
                          (*(int *)(*(int *)(param_1 + 0x7cc) + 0xc + iVar6 * 0x68) + 0x14),
                         &local_38);
            local_40 = local_38;
            local_44 = (undefined *)0x75e814;
            iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar6);
            puVar1 = local_40;
            local_40 = (undefined1 *)0x75e81d;
            (**(code **)(**(int **)(iVar3 + 8) + 0x38))(*(int **)(iVar3 + 8),puVar1);
            if (*(int *)(*(int *)(*(int *)(param_1 + 0x7cc) + 0xc + iVar6 * 0x68) + 0x58) <
                *(int *)(*(int *)(param_1 + 0x7cc) + 0x10 + iVar6 * 0x68)) {
              local_40 = (undefined1 *)0x75e8cb;
              iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar6);
              local_40 = (undefined1 *)0x75e8d5;
              (**(code **)(**(int **)(iVar3 + 8) + 0x38))(*(int **)(iVar3 + 8),0);
            }
            else {
              local_40 = (undefined1 *)0x75e85a;
              FUN_0040d0a8(*(undefined4 *)(*(int *)(param_1 + 0x7cc) + 0x10 + iVar6 * 0x68),
                           &local_40);
              local_44 = &DAT_0075ecb8;
              local_48 = (undefined1 *)0x75e87d;
              FUN_0040d0a8(*(undefined4 *)
                            (*(int *)(*(int *)(param_1 + 0x7cc) + 0xc + iVar6 * 0x68) + 0x58),
                           &local_44);
              local_48 = local_44;
              local_4c = (undefined1 *)0x75e88d;
              FUN_0040565c(&local_3c,3);
              local_4c = local_3c;
              local_50 = (undefined1 *)0x75e8a7;
              iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar6);
              puVar1 = local_4c;
              local_4c = (undefined1 *)0x75e8b0;
              (**(code **)(**(int **)(iVar3 + 8) + 0x38))(*(int **)(iVar3 + 8),puVar1);
            }
          }
          local_4c = (undefined1 *)0x75e950;
          iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),iVar6);
          local_4c = (undefined1 *)0x75e95a;
          (**(code **)(**(int **)(iVar3 + 8) + 0x38))(*(int **)(iVar3 + 8),0);
        }
        iVar6 = iVar6 + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
  }
  *in_FS_OFFSET = local_3c;
  local_34 = (undefined1 *)0x75ec4f;
  FUN_006e60a0(PTR_DAT_006cc700,*(undefined4 *)(param_1 + 0x5cc),1);
  puVar1 = local_28;
  *in_FS_OFFSET = local_30;
  local_28 = &LAB_0075ec78;
  local_2c = (undefined1 *)0x75ec70;
  FUN_00496850(*(undefined4 *)(*(int *)(param_1 + 0x5cc) + 0x22c),local_30,puVar1);
  return;
}

