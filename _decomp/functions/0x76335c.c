// rea decompile_all
// name: FUN_0076335c
// address: 0x76335c
// body: available
// range: 0x76335c-0x763547 inclusive
// range: 0x763552-0x763588 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x763380 (push 0x7635c7 followed by fs-segment stack chaining); handler 0x7635c7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x76338e (push 0x76359a followed by fs-segment stack chaining); handler 0x76359a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x763496 (push 0x763589 followed by fs-segment stack chaining); handler 0x763589 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7634a4 (push 0x763548 followed by fs-segment stack chaining); handler 0x763548 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0076335c(int param_1,int param_2)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_60;
  undefined1 *puStack_5c;
  undefined1 *puStack_58;
  undefined4 uStack_54;
  undefined1 *puStack_50;
  undefined4 *puStack_4c;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined1 local_18;
  undefined4 local_14;
  undefined1 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
  local_24 = 0;
  local_20 = 0;
  local_c = 0;
  puStack_38 = &LAB_007635c7;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  puStack_44 = &LAB_0076359a;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  puStack_4c = (undefined4 *)0x76339c;
  local_8 = param_1;
  iVar2 = FUN_00406858(*(undefined4 *)(param_2 + 0xc0));
  puStack_50 = (undefined1 *)0x7633b7;
  puStack_4c = (undefined4 *)iVar2;
  FUN_00406a34(local_8 + 0x7d4,PTR_DAT_006eb544,1);
  if (-1 < iVar2 + -1) {
    iVar4 = 0;
    do {
      puStack_4c = (undefined4 *)0x7633ee;
      FUN_0040616c(*(int *)(local_8 + 0x7d4) + iVar4 * 0x40,*(int *)(param_2 + 0xc0) + iVar4 * 0x40,
                   PTR_DAT_006eb524);
      iVar4 = iVar4 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  puVar1 = *(undefined4 **)(param_2 + 0x118);
  if (puVar1 == (undefined4 *)0x0) {
    puStack_4c = (undefined4 *)0x763448;
    FUN_0045a1e0(*(undefined4 *)(local_8 + 0x5e4),0);
  }
  else {
    puStack_4c = &local_c;
    local_1c = *puVar1;
    local_18 = 0;
    local_14 = puVar1[1];
    local_10 = 0xb;
    puStack_50 = (undefined1 *)0x763425;
    FUN_0040e878(&DAT_007635e0,&local_1c,1);
    puStack_4c = (undefined4 *)0x763436;
    FUN_0045a1e0(*(undefined4 *)(local_8 + 0x5e4),local_c);
  }
  puStack_4c = (undefined4 *)0x763456;
  FUN_0040d0a8(*(undefined4 *)(param_2 + 0x9c),&local_20);
  puStack_4c = (undefined4 *)0x763467;
  FUN_0045a1e0(*(undefined4 *)(local_8 + 0x5d4),local_20);
  puStack_4c = (undefined4 *)0x763477;
  FUN_0045a1e0(*(undefined4 *)(local_8 + 0x5dc),0);
  puStack_4c = (undefined4 *)0x76348b;
  FUN_00496674(*(undefined4 *)(*(int *)(local_8 + 0x5ec) + 0x22c));
  puStack_50 = &LAB_00763589;
  uStack_54 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_54;
  puStack_5c = &LAB_00763548;
  uStack_60 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_60;
  puStack_58 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_4c = (undefined4 *)((int)register0x00000010 + -4);
  (**(code **)(**(int **)(local_8 + 0x5ec) + 0xd8))();
  iVar2 = FUN_00406858(*(undefined4 *)(local_8 + 0x7d4));
  if (-1 < iVar2 + -1) {
    iVar4 = 0;
    do {
      iVar3 = FUN_004964f8(*(undefined4 *)(*(int *)(local_8 + 0x5ec) + 0x22c));
      FUN_0040d0a8(iVar4 + 1,&local_24);
      FUN_00495f98(iVar3,local_24);
      FUN_00496048(iVar3,*(int *)(local_8 + 0x7d4) + iVar4 * 0x40);
      (**(code **)(**(int **)(iVar3 + 8) + 0x38))
                (*(int **)(iVar3 + 8),
                 *(undefined4 *)(*(int *)(*(int *)(local_8 + 0x7d4) + 0xc + iVar4 * 0x40) + 4));
      (**(code **)(**(int **)(iVar3 + 8) + 0x38))(*(int **)(iVar3 + 8),0);
      iVar4 = iVar4 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  *in_FS_OFFSET = uStack_60;
  puStack_58 = (undefined1 *)0x763567;
  FUN_006e60a0(PTR_DAT_006cc700,*(undefined4 *)(local_8 + 0x5ec),1);
  puVar1 = puStack_4c;
  *in_FS_OFFSET = uStack_54;
  puStack_4c = (undefined4 *)&LAB_00763590;
  puStack_50 = (undefined1 *)0x763588;
  FUN_00496850(*(undefined4 *)(*(int *)(local_8 + 0x5ec) + 0x22c),uStack_54,puVar1);
  return;
}

