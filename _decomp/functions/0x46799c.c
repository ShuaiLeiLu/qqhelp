// rea decompile_all
// name: FUN_0046799c
// address: 0x46799c
// body: available
// range: 0x46799c-0x467b26 inclusive
// range: 0x467b6b-0x467bb2 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4679be (push 0x467bb3 followed by fs-segment stack chaining); handler 0x467bb3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x467a00 (push 0x467b64 followed by fs-segment stack chaining); handler 0x467b64 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x467a1d (push 0x467b44 followed by fs-segment stack chaining); handler 0x467b44 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x467a56 (push 0x467b27 followed by fs-segment stack chaining); handler 0x467b27 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0046799c(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 *puVar1;
  char cVar2;
  HDC pHVar3;
  HIMAGELIST p_Var4;
  HBITMAP hbmMask;
  HBITMAP hbmImage;
  BOOL BVar5;
  undefined4 *in_FS_OFFSET;
  int iVar6;
  int iVar7;
  int iVar8;
  UINT UVar9;
  undefined4 uStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_1c;
  undefined4 local_18;
  int *local_14;
  int *local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_1c = 0;
  local_18 = 0;
  puStack_2c = &LAB_00467bb3;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_34 = (undefined1 *)0x4679c9;
  local_8 = param_1;
  cVar2 = FUN_004673b4(param_1);
  if (cVar2 != '\0') {
    puStack_34 = (undefined1 *)0x4679db;
    FUN_00468238(local_8,param_3);
    puStack_34 = (undefined1 *)0x4679e8;
    local_c = FUN_00467790(local_8,param_3,param_4);
    if (local_c != -1) {
      puStack_38 = &LAB_00467b64;
      uStack_3c = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_3c;
      puStack_40 = (undefined1 *)0x467a0f;
      puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
      local_10 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
      puStack_44 = &LAB_00467b44;
      uStack_48 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_48;
      puStack_4c = (undefined1 *)0x467a2e;
      puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
      (**(code **)(*local_10 + 0x34))(local_10,*(undefined4 *)(local_8 + 0x30));
      puStack_4c = (undefined1 *)0x467a3c;
      (**(code **)(*local_10 + 0x40))(local_10,*(undefined4 *)(local_8 + 0x34));
      puStack_4c = (undefined1 *)0x467a48;
      local_14 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
      puStack_50 = &LAB_00467b27;
      uStack_54 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_54;
      puStack_4c = (undefined1 *)((int)register0x00000010 + -4);
      FUN_0043c798(local_14,1);
      (**(code **)(*local_14 + 0x34))(local_14,*(undefined4 *)(local_8 + 0x30));
      (**(code **)(*local_14 + 0x40))(local_14,*(undefined4 *)(local_8 + 0x34));
      UVar9 = 0;
      iVar8 = 0;
      iVar7 = 0;
      FUN_0043b8dc(local_10);
      pHVar3 = (HDC)FUN_00436ed0();
      iVar6 = local_c;
      p_Var4 = (HIMAGELIST)FUN_00467588(local_8);
      ImageList_Draw(p_Var4,iVar6,pHVar3,iVar7,iVar8,UVar9);
      UVar9 = 0x10;
      iVar8 = 0;
      iVar7 = 0;
      FUN_0043b8dc(local_14);
      pHVar3 = (HDC)FUN_00436ed0();
      iVar6 = local_c;
      p_Var4 = (HIMAGELIST)FUN_00467588(local_8);
      ImageList_Draw(p_Var4,iVar6,pHVar3,iVar7,iVar8,UVar9);
      hbmMask = (HBITMAP)(**(code **)(*local_14 + 100))();
      hbmImage = (HBITMAP)(**(code **)(*local_10 + 100))();
      p_Var4 = (HIMAGELIST)FUN_00467588(local_8);
      BVar5 = ImageList_Replace(p_Var4,param_2,hbmImage,hbmMask);
      if (BVar5 == 0) {
        FUN_004077e0(PTR_PTR_00786828,&local_18);
        FUN_004124e0(PTR_DAT_00426080,1,local_18);
        FUN_00404c50();
      }
      puVar1 = puStack_4c;
      *in_FS_OFFSET = uStack_54;
      puStack_4c = &LAB_00467b2e;
      puStack_50 = (undefined1 *)0x467b26;
      FUN_004043ac(local_14,uStack_54,puVar1);
      return;
    }
    puStack_34 = (undefined1 *)0x467b78;
    FUN_004077e0(PTR_PTR_00786828,&local_1c);
    puStack_34 = (undefined1 *)0x467b87;
    FUN_004124e0(PTR_DAT_00426080,1,local_1c);
    puStack_34 = (undefined1 *)0x467b8c;
    FUN_00404c50();
  }
  puStack_34 = (undefined1 *)0x467b98;
  FUN_004045b4(local_8);
  puVar1 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_00467bba;
  puStack_2c = (undefined1 *)0x467bb2;
  FUN_00405300(&local_1c,2,puVar1);
  return;
}

