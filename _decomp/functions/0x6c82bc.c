// rea decompile_all
// name: FUN_006c82bc
// address: 0x6c82bc
// body: available
// range: 0x6c82bc-0x6c83f7 inclusive
// range: 0x6c842a-0x6c843e inclusive
// range: 0x6c84f8-0x6c8515 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c82dc (push 0x6c8540 followed by fs-segment stack chaining); handler 0x6c8540 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c8340 (push 0x6c8516 followed by fs-segment stack chaining); handler 0x6c8516 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c834e (push 0x6c843f followed by fs-segment stack chaining); handler 0x6c843f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c83ba (push 0x6c83f8 followed by fs-segment stack chaining); handler 0x6c83f8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006c82bc(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  undefined1 *puVar4;
  int iVar5;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined4 local_1c;
  undefined1 *local_c;
  undefined4 local_8;
  
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  iVar5 = 5;
  do {
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  puStack_20 = &LAB_006c8540;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puVar4 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = param_1;
  if (*(int *)(param_1 + 0x394) == 0) {
    puStack_28 = (undefined1 *)0x6c82f7;
    uVar3 = FUN_0040437c(PTR_PTR_00426744,1);
    *(undefined4 *)(local_8 + 0x394) = uVar3;
    puVar4 = local_1c;
  }
  local_1c = puVar4;
  puStack_28 = (undefined1 *)0x6c8315;
  FUN_004055e8(&local_c,*(undefined4 *)PTR_DAT_00786f54,s_user_dat_006c8558);
  puStack_28 = (undefined1 *)0x6c8321;
  uVar3 = FUN_0040437c(PTR_PTR_00426a34,1);
  puStack_28 = (undefined1 *)0x6c8332;
  puVar4 = (undefined1 *)FUN_0042c48c(PTR_PTR_00426ab0,1,0);
  puStack_2c = &LAB_006c8516;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_38 = &LAB_006c843f;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  puStack_40 = (undefined1 *)0x6c8359;
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  cVar2 = FUN_0040d7ec(local_c);
  if (cVar2 == '\0') {
    puStack_40 = (undefined1 *)0x6c8393;
    FUN_004055e8((int)register0x00000010 + -0x18,local_c,&LAB_006c856c);
    puStack_40 = (undefined1 *)0x6c839b;
    cVar2 = FUN_0040d7ec(unaff_EDI);
    if (cVar2 == '\0') {
      puStack_40 = (undefined1 *)0x6c8432;
      FUN_006c6f40(local_8);
    }
    else {
      puStack_40 = (undefined1 *)0x0;
      puStack_44 = (undefined1 *)0x0;
      uStack_48 = 0x6c83af;
      FUN_0042bb4c(puVar4);
      puStack_44 = &LAB_006c83f8;
      uStack_48 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_48;
      puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_004055e8(&local_1c,local_c,&LAB_006c856c,puVar4);
      puVar1 = local_1c;
      FUN_004a5940();
      FUN_0042b0d4(*(undefined4 *)(local_8 + 0x394),*(undefined4 *)(puVar4 + 4));
      *in_FS_OFFSET = puVar1;
    }
  }
  else {
    puStack_44 = local_c;
    uStack_48 = 0x6c836a;
    puStack_40 = puVar4;
    FUN_004a5940();
    uStack_48 = 0x6c837e;
    FUN_0042b0d4(*(undefined4 *)(local_8 + 0x394),*(undefined4 *)(puVar4 + 4));
  }
  puVar1 = puStack_28;
  *in_FS_OFFSET = uStack_3c;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_006c851d;
  puStack_2c = (undefined1 *)0x6c850d;
  FUN_004043ac(puVar4,uStack_30,puVar1);
  puStack_2c = (undefined1 *)0x6c8515;
  FUN_004043ac(uVar3);
  return;
}

