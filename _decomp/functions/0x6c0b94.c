// rea decompile_all
// name: FUN_006c0b94
// address: 0x6c0b94
// body: available
// range: 0x6c0b94-0x6c0d53 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c0bb5 (push 0x6c0dc7 followed by fs-segment stack chaining); handler 0x6c0dc7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c0bc3 (push 0x6c0d85 followed by fs-segment stack chaining); handler 0x6c0d85 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c0bdc (push 0x6c0d74 followed by fs-segment stack chaining); handler 0x6c0d74 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c0c3d (push 0x6c0d54 followed by fs-segment stack chaining); handler 0x6c0d54 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006c0b94(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  LPCSTR pCVar5;
  LPCSTR pCVar6;
  DWORD DVar7;
  int iVar8;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  BOOL BVar9;
  undefined4 uStack_58;
  undefined1 *puStack_54;
  undefined1 *puStack_50;
  char *pcStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined4 local_c;
  undefined4 local_8;
  
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_2c = (undefined1 *)((int)register0x00000010 + -4);
  iVar8 = 5;
  do {
    iVar8 = iVar8 + -1;
  } while (iVar8 != 0);
  local_24 = &LAB_006c0dc7;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_30 = &LAB_006c0d85;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_38 = (undefined1 *)0x6c0bd1;
  local_8 = param_1;
  FUN_004ae1dc(*(undefined4 *)(param_1 + 8));
  puStack_3c = &LAB_006c0d74;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  uStack_44 = *(undefined4 *)PTR_DAT_00786f54;
  uStack_48 = *(undefined4 *)PTR_DAT_00786928;
  pcStack_4c = s__setting_dat_006c0de0;
  puStack_50 = (undefined1 *)0x6c0bff;
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0040565c(&local_c,3);
  puStack_50 = (undefined1 *)0x6c0c0a;
  FUN_0040dafc(local_c,(int)register0x00000010 + -0x18);
  puStack_50 = (undefined1 *)0x6c0c12;
  FUN_0040d820(unaff_ESI);
  puStack_50 = (undefined1 *)0x6c0c1e;
  uVar3 = FUN_0040437c(PTR_PTR_00426a34,1);
  puStack_50 = (undefined1 *)0x6c0c2f;
  uVar4 = FUN_0042c48c(PTR_PTR_00426ab0,1,0);
  puStack_54 = &LAB_006c0d54;
  uStack_58 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_58;
  puStack_50 = (undefined1 *)((int)register0x00000010 + -4);
  cVar2 = FUN_0040d7ec(local_c);
  if (cVar2 != '\0') {
    FUN_0042bb4c(uVar4);
    (**(code **)(**(int **)(local_8 + 4) + 0x8c))(*(int **)(local_8 + 4),&local_20);
    FUN_00405564((int)register0x00000010 + -0x1c,local_20);
    FUN_0042c5a0(uVar4,unaff_EDI);
    FUN_004a5a54();
    FUN_004055e8(&local_24,local_c,&DAT_006c0df8);
    FUN_0042c228(uVar3,local_24);
    BVar9 = 0;
    pCVar5 = (LPCSTR)FUN_0040579c(local_c);
    FUN_004055e8(&local_28,local_c,&DAT_006c0df8);
    pCVar6 = (LPCSTR)FUN_0040579c(local_28);
    CopyFileA(pCVar6,pCVar5,BVar9);
    FUN_004055e8(&local_2c,local_c,&DAT_006c0e08);
    cVar2 = FUN_0040d7ec(local_2c);
    if (cVar2 != '\0') {
      DVar7 = GetTickCount();
      if (DVar7 - *(int *)(local_8 + 0xc) < 0x493e1) goto LAB_006c0d36;
    }
    DVar7 = GetTickCount();
    *(DWORD *)(local_8 + 0xc) = DVar7;
    BVar9 = 0;
    FUN_004055e8(&local_30,local_c,&DAT_006c0e08);
    pCVar5 = (LPCSTR)FUN_0040579c(local_30);
    pCVar6 = (LPCSTR)FUN_0040579c(local_c);
    CopyFileA(pCVar6,pCVar5,BVar9);
  }
LAB_006c0d36:
  puVar1 = puStack_50;
  *in_FS_OFFSET = uStack_58;
  puStack_50 = &LAB_006c0d5b;
  puStack_54 = (undefined1 *)0x6c0d4b;
  FUN_004043ac(uVar4,uStack_58,puVar1);
  puStack_54 = (undefined1 *)0x6c0d53;
  FUN_004043ac(uVar3);
  return;
}

