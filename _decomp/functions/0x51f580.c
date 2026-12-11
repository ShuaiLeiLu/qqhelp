// rea decompile_all
// name: FUN_0051f580
// address: 0x51f580
// body: available
// range: 0x51f580-0x51f938 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x51f5ad (push 0x51f939 followed by fs-segment stack chaining); handler 0x51f939 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0051f580(int param_1,int param_2,int param_3,undefined4 *param_4,int *param_5)

{
  undefined1 *puVar1;
  byte bVar2;
  char cVar3;
  int iVar4;
  undefined4 uVar5;
  HGDIOBJ h;
  HDC hdc;
  undefined4 uVar6;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 uVar7;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar8;
  bool bVar9;
  undefined4 *puVar10;
  undefined4 uVar11;
  undefined4 uStack_64;
  undefined1 *puStack_60;
  undefined1 *puStack_5c;
  undefined4 local_4c;
  int local_48 [2];
  int local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  int local_30 [3];
  char local_24 [4];
  undefined1 local_20 [16];
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_5c = local_20 + 0x1c;
  local_4c = 0;
  local_38 = 0;
  local_3c = 0;
  local_40 = 0;
  local_34 = 0;
  local_c = 0;
  puStack_60 = &LAB_0051f939;
  uStack_64 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_64;
  puVar1 = local_20 + 0x1c;
  local_8 = param_3;
  if ((*(byte *)(param_2 + 0x1c) & 8) == 0) {
    PTR_LAB_00408cff_1_0077ae74._0_1_ = 1;
    uVar8 = 1;
    FUN_00521e1c(param_1,param_2,0,local_30,0,0,0);
    FUN_004056e8(*(undefined4 *)(param_2 + 0x30),&DAT_0051f954);
    if ((bool)uVar8) {
      *(undefined1 *)(param_1 + 4) = 1;
    }
    else {
      cVar3 = FUN_0051fc20(param_1,param_2);
      if (cVar3 == '\0') {
        *(undefined1 *)(param_1 + 4) = 2;
      }
      else {
        *(undefined1 *)(param_1 + 4) = 0;
      }
    }
    if (((local_30[0] == 0) &&
        (local_30[0] = FUN_0046c618(*(undefined4 *)(param_2 + 100),0),
        (char)PTR_LAB_00408cff_1_0077ae7c == '\0')) &&
       (bVar9 = (*(byte *)(*(int *)(param_1 + 0x38) + 0x1c) & 0x10) == 0, bVar9)) {
      FUN_004056e8(*(undefined4 *)(local_30[0] + 8),s_SkinSelectItem_0051f960);
      if (bVar9) {
        local_24[0] = '\0';
      }
      else {
        PTR_LAB_00408cff_1_0077ae7c._0_1_ = 1;
        FUN_00405330(&DAT_0078cc08,s_EXTRALINE_0051f978);
        if (DAT_0078cc0c != 0) {
          FUN_00414340(&DAT_0078cc0c);
        }
        FUN_00405330(&DAT_0078cc04,s_Use_OnGetExtraLineData_event_0051f98c);
        local_24[0] = '\x01';
        iVar4 = *(int *)(param_1 + 0x38);
        if (*(short *)(iVar4 + 0x62) != 0) {
          (**(code **)(iVar4 + 0x60))
                    (*(undefined4 *)(iVar4 + 100),local_30[0],&DAT_0078cc08,local_24,&DAT_0078cc0c,
                     &DAT_0078cc04);
        }
        FUN_0055add8(DAT_0078cc04,0x26,&local_34);
        FUN_00405330(&DAT_0078cc04,local_34);
        if ((local_24[0] == '\0') && (DAT_0078cc0c != 0)) {
          FUN_00414340(&DAT_0078cc0c);
        }
        PTR_LAB_00408cff_1_0077ae7c._0_1_ = '\0';
      }
    }
    if (DAT_0077ae78 == 0) {
      if (*(int *)(*(int *)PTR_DAT_007876e4 + 0x88) != 0) {
        (**(code **)(**(int **)(local_8 + 0xc) + 8))
                  (*(int **)(local_8 + 0xc),*(int *)(*(int *)PTR_DAT_007876e4 + 0x88));
      }
    }
    else {
      (**(code **)(**(int **)(local_8 + 0xc) + 8))(*(int **)(local_8 + 0xc),DAT_0077ae78);
    }
    thunk_FUN_0046cbc8(param_2);
    iVar4 = FUN_0051cb04();
    if (iVar4 != 0) {
      uVar5 = FUN_00436088(*(undefined4 *)(iVar4 + 0x68));
      FUN_00436090(*(undefined4 *)(local_8 + 0xc),uVar5);
    }
    if (*(char *)(param_2 + 0x3a) != '\0') {
      uVar5 = *(undefined4 *)(local_8 + 0xc);
      bVar2 = FUN_00436020(uVar5);
      FUN_0043602c(uVar5,bVar2 | DAT_0051f9ac);
    }
    if (*(char *)(param_1 + 4) == '\0') {
      FUN_0040565c(&local_c,3);
    }
    else if (*(char *)(param_1 + 4) != '\x01') {
      puVar10 = &local_38;
      FUN_00469cb0(CONCAT22((short)((uint)puVar10 >> 0x10),*(undefined2 *)(param_2 + 0x60)),
                   &local_3c);
      uVar5 = local_3c;
      FUN_00469cb0(*(undefined2 *)(param_2 + 0x60),&local_40);
      FUN_0055a8e4(local_40 == 0,0,uVar5,puVar10);
      FUN_004055e8(&local_c,*(undefined4 *)(param_2 + 0x30),local_38);
    }
    if (*(byte *)(param_1 + 4) < 2) {
      FUN_00407b64(0,0,1,local_20,0);
      uVar7 = extraout_var;
    }
    else {
      FUN_00407b64(0,0,800,local_20,0);
      uVar7 = extraout_var_00;
    }
    local_10 = *(undefined4 *)(local_8 + 0xc);
    iVar4 = *(int *)(param_1 + 0x38);
    if (*(short *)(iVar4 + 0xa2) != 0) {
      (**(code **)(iVar4 + 0xa0))
                (*(undefined4 *)(iVar4 + 0xa4),param_2,CONCAT22(uVar7,DAT_0051f9b0),local_10);
      h = (HGDIOBJ)FUN_00435d74(*(undefined4 *)(local_8 + 0xc));
      hdc = (HDC)FUN_00436ed0(local_8);
      SelectObject(hdc,h);
    }
    if (local_c == 0) {
      FUN_0051da94(param_2,0,local_48);
      *param_5 = local_48[0] * 2 + *(int *)(param_1 + 8) * 3 + *(int *)(param_1 + 0x20);
    }
    else {
      uVar11 = 0x550;
      uVar5 = FUN_00436ed0(local_8);
      uVar6 = FUN_0040579c(local_c);
      FUN_004054d4(&local_4c,uVar6);
      FUN_00510dcc(uVar5,local_4c,local_20,uVar11);
      FUN_0051da94(param_2,0,local_48);
      iVar4 = FUN_0055aa54(local_20,0);
      *param_5 = local_48[0] * 2 + iVar4 + *(int *)(param_1 + 8) * 3 + *(int *)(param_1 + 0x20);
    }
    if ((local_24[0] != '\0') && (cVar3 = FUN_0051da5c(param_2), cVar3 == '\0')) {
      iVar4 = FUN_0052131c(param_1,local_30);
      *param_5 = *param_5 + iVar4;
    }
    uVar5 = FUN_0051fab0(param_1,local_8,param_2);
    *param_4 = uVar5;
    puVar1 = puStack_5c;
  }
  puStack_5c = puVar1;
  puVar1 = puStack_5c;
  *in_FS_OFFSET = uStack_64;
  puStack_5c = &LAB_0051f940;
  puStack_60 = (undefined1 *)0x51f923;
  FUN_004052dc(&local_4c,uStack_64,puVar1);
  puStack_60 = (undefined1 *)0x51f930;
  FUN_00405300(&local_40,4);
  puStack_60 = (undefined1 *)0x51f938;
  FUN_004052dc(&local_c);
  return;
}

