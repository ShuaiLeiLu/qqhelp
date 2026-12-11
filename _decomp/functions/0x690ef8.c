// rea decompile_all
// name: FUN_00690ef8
// address: 0x690ef8
// body: available
// range: 0x690ef8-0x69144a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x690f1b (push 0x691499 followed by fs-segment stack chaining); handler 0x691499 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x690f29 (push 0x691464 followed by fs-segment stack chaining); handler 0x691464 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x690f5f (push 0x69144b followed by fs-segment stack chaining); handler 0x69144b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00690ef8(int param_1,char param_2)

{
  undefined *puVar1;
  undefined **ppuVar2;
  int iVar3;
  int iVar4;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 uVar5;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar6;
  undefined1 *local_78;
  undefined4 local_74;
  undefined1 *local_70;
  undefined1 *local_6c;
  undefined4 local_68;
  undefined **local_64;
  undefined4 local_60;
  undefined *local_5c;
  undefined **local_58;
  undefined1 *local_54;
  undefined4 local_50;
  undefined **local_4c;
  undefined1 *local_48;
  undefined *local_44;
  undefined4 local_40;
  undefined1 *local_3c;
  undefined **local_38;
  undefined1 *local_34;
  undefined1 *local_30;
  undefined **local_2c;
  undefined1 *local_28;
  undefined1 *local_24;
  undefined *local_20;
  int local_10;
  undefined *local_c [2];
  
  local_20 = (undefined *)(local_c + 2);
  local_2c = local_c + 2;
  iVar4 = 0xe;
  do {
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  local_24 = &LAB_00691499;
  local_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_30 = &LAB_00691464;
  local_34 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  local_38 = (undefined **)0x690f40;
  FUN_0042a12c(*(undefined4 *)(*(int *)(param_1 + 0x498) + 0x218));
  local_38 = (undefined **)0x690f54;
  FUN_0042a12c(*(undefined4 *)(*(int *)(param_1 + 0x4a0) + 0x218));
  local_3c = &LAB_0069144b;
  local_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_40;
  local_44 = (undefined *)0x690f73;
  local_38 = local_c + 2;
  (**(code **)(**(int **)(param_1 + 0x4a0) + 0xd8))();
  local_44 = (undefined *)0x690f84;
  (**(code **)(**(int **)(param_1 + 0x498) + 0xd8))();
  if (DAT_0078d98c == 0) {
    local_44 = (undefined *)0x690f99;
    DAT_0078d98c = FUN_0040437c(PTR_PTR_00426744,1);
  }
  local_44 = (undefined *)0x690fb5;
  (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x4c))
            (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MC_Sale_006914ac,local_c + -3);
  local_44 = (undefined *)0x690fc0;
  FUN_00405564(local_c + -2,unaff_ESI);
  local_44 = (undefined *)0x690fcd;
  FUN_0042b0d4(DAT_0078d98c,unaff_EBX);
  if (param_2 == '\0') {
    local_44 = (undefined *)0x691161;
    local_10 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_007871f4 + 4));
    if (-1 < local_10 + -1) {
      iVar4 = 0;
      do {
        local_44 = (undefined *)0x69117c;
        FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0);
        local_44 = (undefined *)0x69119d;
        iVar3 = FUN_006ad938(*(undefined4 *)PTR_DAT_00786c48,
                             *(undefined4 *)
                              (*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 4 + iVar4 * 0x90));
        uVar5 = 0;
        uVar6 = iVar3 == 0;
        if (!(bool)uVar6) {
          uVar5 = *(undefined4 *)(iVar3 + 8);
        }
        local_44 = (undefined *)0x6911c4;
        FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 4 + iVar4 * 0x90),
                     &local_40);
        local_44 = (undefined *)0x6911d4;
        FUN_0042a880(DAT_0078d98c,local_40,&local_3c);
        local_44 = (undefined *)0x6911e1;
        FUN_004056e8(local_3c,&DAT_006914c4);
        if ((bool)uVar6) {
          local_44 = &DAT_006914d0;
          local_48 = (undefined1 *)0x6911fe;
          FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x10 + iVar4 * 0x90)
                       ,&local_48);
          local_4c = &PTR_PTR_006914dc;
          local_50 = *(undefined4 *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 8 + iVar4 * 0x90);
          local_54 = &LAB_006914e8;
          local_58 = (undefined **)0x691223;
          FUN_0040d0a8(uVar5,&local_4c);
          local_58 = local_4c;
          local_5c = (undefined *)0x691233;
          FUN_0040565c(&local_44,6);
          local_5c = (undefined *)0x691255;
          (**(code **)(**(int **)(param_1 + 0x4a0) + 0xd4))
                    (*(int **)(param_1 + 0x4a0),local_44,
                     *(int *)(*(int *)PTR_DAT_007871f4 + 4) + 4 + iVar4 * 0x90);
        }
        else {
          local_44 = &DAT_006914d0;
          local_48 = (undefined1 *)0x691272;
          FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x10 + iVar4 * 0x90)
                       ,&local_54);
          local_48 = local_54;
          local_4c = &PTR_PTR_006914dc;
          local_50 = *(undefined4 *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 8 + iVar4 * 0x90);
          local_54 = &LAB_006914e8;
          local_58 = (undefined **)0x691297;
          FUN_0040d0a8(uVar5,&local_58);
          local_5c = (undefined *)0x6912a7;
          FUN_0040565c(&local_50,6);
          local_5c = (undefined *)0x6912c9;
          (**(code **)(**(int **)(param_1 + 0x498) + 0xd4))
                    (*(int **)(param_1 + 0x498),local_50,
                     *(int *)(*(int *)PTR_DAT_007871f4 + 4) + 4 + iVar4 * 0x90);
        }
        local_5c = (undefined *)0x6912e2;
        iVar3 = FUN_006ad938(*(undefined4 *)PTR_DAT_00786c48,
                             *(undefined4 *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + iVar4 * 0x90))
        ;
        uVar5 = 0;
        uVar6 = iVar3 == 0;
        if (!(bool)uVar6) {
          uVar5 = *(undefined4 *)(iVar3 + 8);
        }
        local_5c = (undefined *)0x691308;
        FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + iVar4 * 0x90),
                     &local_60);
        local_5c = (undefined *)0x691318;
        FUN_0042a880(DAT_0078d98c,local_60,&local_5c);
        puVar1 = local_5c;
        local_5c = (undefined *)0x691325;
        FUN_004056e8(puVar1,&DAT_006914c4);
        if ((bool)uVar6) {
          local_5c = &DAT_006914d0;
          local_60 = 0x691342;
          FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x10 + iVar4 * 0x90)
                       ,&local_68);
          local_60 = local_68;
          local_64 = &PTR_PTR_006914dc;
          local_68 = *(undefined4 *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0xc + iVar4 * 0x90);
          local_6c = &LAB_006914e8;
          local_70 = (undefined1 *)0x691367;
          FUN_0040d0a8(uVar5,&local_6c);
          local_70 = local_6c;
          local_74 = 0x691377;
          FUN_0040565c(&local_64,6);
          local_74 = 0x691398;
          (**(code **)(**(int **)(param_1 + 0x4a0) + 0xd4))
                    (*(int **)(param_1 + 0x4a0),local_64,
                     *(int *)(*(int *)PTR_DAT_007871f4 + 4) + iVar4 * 0x90);
        }
        else {
          local_5c = &DAT_006914d0;
          local_60 = 0x6913b5;
          FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x10 + iVar4 * 0x90)
                       ,&local_74);
          local_60 = local_74;
          local_64 = &PTR_PTR_006914dc;
          local_68 = *(undefined4 *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0xc + iVar4 * 0x90);
          local_6c = &LAB_006914e8;
          local_70 = (undefined1 *)0x6913da;
          FUN_0040d0a8(uVar5,&local_78);
          local_70 = local_78;
          local_74 = 0x6913ea;
          FUN_0040565c(&local_70,6);
          local_74 = 0x69140b;
          (**(code **)(**(int **)(param_1 + 0x498) + 0xd4))
                    (*(int **)(param_1 + 0x498),local_70,
                     *(int *)(*(int *)PTR_DAT_007871f4 + 4) + iVar4 * 0x90);
        }
        iVar4 = iVar4 + 1;
        local_10 = local_10 + -1;
      } while (local_10 != 0);
    }
  }
  else {
    local_44 = (undefined *)0x690fe7;
    local_10 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00786c48 + 0x100));
    if (-1 < local_10 + -1) {
      iVar4 = 0;
      uVar6 = true;
      do {
        local_44 = (undefined *)0x691002;
        FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0);
        uVar5 = *(undefined4 *)(*(int *)(*(int *)PTR_DAT_00786c48 + 0x100) + 8 + iVar4 * 0x18);
        local_44 = (undefined *)0x69102e;
        FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_00786c48 + 0x100) + iVar4 * 0x18),
                     &local_20);
        local_44 = (undefined *)0x69103e;
        FUN_0042a880(DAT_0078d98c,local_20,local_c + -4);
        local_44 = (undefined *)0x69104b;
        FUN_004056e8(unaff_EDI,&DAT_006914c4);
        if ((bool)uVar6) {
          local_44 = &DAT_006914d0;
          local_48 = (undefined1 *)0x69106b;
          FUN_0040d0a8(*(undefined4 *)
                        (*(int *)(*(int *)PTR_DAT_00786c48 + 0x100) + 0xc + iVar4 * 0x18),&local_28)
          ;
          local_48 = local_28;
          local_4c = &PTR_PTR_006914dc;
          local_50 = *(undefined4 *)(*(int *)(*(int *)PTR_DAT_00786c48 + 0x100) + 4 + iVar4 * 0x18);
          local_54 = &LAB_006914e8;
          local_58 = (undefined **)0x691093;
          FUN_0040d0a8(uVar5,&local_2c);
          local_58 = local_2c;
          local_5c = (undefined *)0x6910a3;
          FUN_0040565c(&local_24,6);
          local_5c = (undefined *)0x6910c7;
          (**(code **)(**(int **)(param_1 + 0x4a0) + 0xd4))
                    (*(int **)(param_1 + 0x4a0),local_24,
                     *(int *)(*(int *)PTR_DAT_00786c48 + 0x100) + iVar4 * 0x18);
        }
        else {
          local_44 = &DAT_006914d0;
          local_48 = (undefined1 *)0x6910e7;
          FUN_0040d0a8(*(undefined4 *)
                        (*(int *)(*(int *)PTR_DAT_00786c48 + 0x100) + 0xc + iVar4 * 0x18),&local_34)
          ;
          local_48 = local_34;
          local_4c = &PTR_PTR_006914dc;
          local_50 = *(undefined4 *)(*(int *)(*(int *)PTR_DAT_00786c48 + 0x100) + 4 + iVar4 * 0x18);
          local_54 = &LAB_006914e8;
          local_58 = (undefined **)0x69110f;
          FUN_0040d0a8(uVar5,&local_38);
          local_58 = local_38;
          local_5c = (undefined *)0x69111f;
          FUN_0040565c(&local_30,6);
          local_5c = (undefined *)0x691143;
          (**(code **)(**(int **)(param_1 + 0x498) + 0xd4))
                    (*(int **)(param_1 + 0x498),local_30,
                     *(int *)(*(int *)PTR_DAT_00786c48 + 0x100) + iVar4 * 0x18);
        }
        iVar4 = iVar4 + 1;
        local_10 = local_10 + -1;
        uVar6 = local_10 == 0;
      } while (!(bool)uVar6);
    }
  }
  ppuVar2 = local_38;
  *in_FS_OFFSET = local_40;
  local_38 = (undefined **)&LAB_00691452;
  local_3c = (undefined1 *)0x691436;
  FUN_0042a1e8(*(undefined4 *)(*(int *)(param_1 + 0x4a0) + 0x218),local_40,ppuVar2);
  local_3c = (undefined1 *)0x69144a;
  FUN_0042a1e8(*(undefined4 *)(*(int *)(param_1 + 0x498) + 0x218));
  return;
}

