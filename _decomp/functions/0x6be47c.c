// rea decompile_all
// name: FUN_006be47c
// address: 0x6be47c
// body: available
// range: 0x6be47c-0x6be65b inclusive
// range: 0x6be67c-0x6be699 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6be49c (push 0x6be6ec followed by fs-segment stack chaining); handler 0x6be6ec lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6be52a (push 0x6be69a followed by fs-segment stack chaining); handler 0x6be69a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6be538 (push 0x6be65c followed by fs-segment stack chaining); handler 0x6be65c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006be47c(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_5c;
  undefined4 uStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  char *pcStack_3c;
  undefined4 uStack_38;
  undefined4 local_34;
  undefined *local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  iVar5 = 6;
  do {
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_20 = &LAB_006be6ec;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_28 = *(undefined4 *)PTR_DAT_00786f54;
  local_2c = *(undefined4 *)PTR_DAT_00786928;
  local_30 = &DAT_006be704;
  local_34 = 0x6be4bf;
  local_8 = param_1;
  FUN_0040565c(&local_1c,3);
  local_34 = 0x6be4cc;
  FUN_006e9c00(PTR_DAT_006cc700,local_1c);
  local_34 = *(undefined4 *)PTR_DAT_00786f54;
  uStack_38 = *(undefined4 *)PTR_DAT_00786928;
  pcStack_3c = s__temp_dat_006be710;
  puStack_40 = (undefined1 *)0x6be4ec;
  FUN_0040565c(&local_c,3);
  puStack_40 = (undefined1 *)0x6be4f7;
  FUN_0040dafc(local_c,&local_20);
  puStack_40 = (undefined1 *)0x6be4ff;
  FUN_0040d820(local_20);
  puStack_40 = (undefined1 *)0x6be50b;
  uVar3 = FUN_0040437c(PTR_PTR_00426a34,1);
  puStack_40 = (undefined1 *)0x6be51c;
  iVar5 = FUN_0042c48c(PTR_PTR_00426ab0,1,0);
  puStack_44 = &LAB_006be69a;
  puStack_48 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_48;
  puStack_50 = &LAB_006be65c;
  uStack_54 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_54;
  puStack_4c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
  cVar2 = FUN_0040d7ec(local_c);
  if (cVar2 == '\0') {
    FUN_005e5b04(&DAT_006be730,&local_2c);
    FUN_00407318(local_8 + 0x10,local_2c);
    uStack_5c = 0;
    FUN_0042bb4c(iVar5);
    (**(code **)(**(int **)(local_8 + 0x10) + 0x8c))(*(int **)(local_8 + 0x10),&local_34);
    FUN_00405564(&local_30,local_34);
    FUN_0042c5a0(iVar5,local_30);
    FUN_004a5a54();
    FUN_0042c228(uVar3,local_c);
  }
  else {
    FUN_0042bb4c(iVar5);
    uStack_5c = local_c;
    FUN_004a5940();
    FUN_00405374((int)register0x00000010 + -0x18,*(undefined4 *)(iVar5 + 4));
    FUN_00405b74(&local_28,unaff_EDI);
    FUN_005e5b04(local_28,&local_24);
    FUN_00407318(local_8 + 0x10,local_24);
    if (*(int *)(local_8 + 0x10) == 0) {
      FUN_006be3f4();
    }
    else {
      uVar4 = (**(code **)(**(int **)(local_8 + 0x10) + 0x2c))
                        (*(int **)(local_8 + 0x10),u_test_006be720);
      (**(code **)(**(int **)(local_8 + 0x10) + 0x30))
                (*(int **)(local_8 + 0x10),u_test_006be720,uVar4 ^ 1);
      cVar2 = (**(code **)(**(int **)(local_8 + 0x10) + 0x2c))
                        (*(int **)(local_8 + 0x10),u_test_006be720);
      if ((char)uVar4 == cVar2) {
        FUN_006be3f4();
      }
    }
  }
  puVar1 = puStack_48;
  *in_FS_OFFSET = uStack_5c;
  *in_FS_OFFSET = puStack_50;
  puStack_48 = &LAB_006be6a1;
  puStack_4c = (undefined1 *)0x6be691;
  FUN_004043ac(iVar5,puStack_50,puVar1);
  puStack_4c = (undefined1 *)0x6be699;
  FUN_004043ac(uVar3);
  return;
}

