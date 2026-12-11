// rea decompile_all
// name: FUN_004c5650
// address: 0x4c5650
// body: available
// range: 0x4c5650-0x4c57e3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4c5673 (push 0x4c5806 followed by fs-segment stack chaining); handler 0x4c5806 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4c569b (push 0x4c57e4 followed by fs-segment stack chaining); handler 0x4c57e4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004c5650(int param_1,undefined1 param_2,undefined4 param_3)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int local_14;
  int local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0;
  local_14 = 0;
  puStack_24 = &LAB_004c5806;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_2c = (undefined1 *)0x0;
  uStack_34 = 0x4c568a;
  puStack_30 = (undefined1 *)param_3;
  local_c = param_3;
  local_8 = param_1;
  FUN_0042742c(0,0,100);
  *(undefined1 *)(local_8 + 4) = param_2;
  puStack_30 = &LAB_004c57e4;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  iVar3 = 1;
  iVar2 = 1;
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  do {
    while( true ) {
      if (*(int *)(local_8 + 0x14) < iVar3) {
        if (iVar2 < iVar3) {
          FUN_004c5b98(local_8,iVar3,iVar2);
        }
        if (*(int *)(local_8 + 0x38) < *(int *)(local_8 + 0x40)) {
          *(int *)(local_8 + 0x38) = *(int *)(local_8 + 0x40);
        }
        *(undefined4 *)(local_8 + 0x40) = 0;
        *(int *)(local_8 + 0x3c) = *(int *)(local_8 + 0x10) + *(int *)(local_8 + 0x44);
        *in_FS_OFFSET = uStack_34;
        puStack_2c = &LAB_004c57eb;
        puStack_30 = *(undefined1 **)(local_8 + 0x3c);
        uStack_34 = local_c;
        FUN_0042742c(0,0,*(undefined4 *)(local_8 + 0x38));
        *(undefined1 *)(local_8 + 4) = 0;
        return;
      }
      cVar1 = *(char *)(*(int *)(local_8 + 0x1c) + -1 + iVar3);
      if (cVar1 != '&') break;
      FUN_004c54a0(local_8,*(undefined4 *)(local_8 + 0x18),iVar3,&local_14);
      if (local_14 != 0) {
        iVar2 = FUN_0040559c(local_14);
        iVar2 = iVar3 + iVar2;
        iVar3 = iVar2 + -1;
      }
LAB_004c576a:
      iVar3 = iVar3 + 1;
    }
    if (cVar1 != '<') goto LAB_004c576a;
    if (*(char *)(*(int *)(local_8 + 0x1c) + iVar3) == '<') {
      if (iVar2 < iVar3) {
        FUN_004c5b98(local_8,iVar3,iVar2);
      }
      iVar3 = iVar3 + 1;
      iVar2 = iVar3;
      goto LAB_004c576a;
    }
    if (iVar2 < iVar3) {
      FUN_004c5b98(local_8,iVar3,iVar2);
    }
    FUN_004c3b0c(*(undefined4 *)(local_8 + 0x1c),iVar3,&local_10);
    if (local_10 != 0) {
      cVar1 = FUN_004c4320(local_8,local_10);
      if (cVar1 == '\0') {
        iVar3 = iVar3 + 1;
        FUN_004c5b98(local_8,iVar3,iVar2);
        iVar2 = iVar3;
      }
      else {
        iVar2 = FUN_0040559c(local_10);
        iVar2 = iVar3 + iVar2;
        iVar3 = iVar2 + -1;
      }
      goto LAB_004c576a;
    }
    iVar3 = iVar3 + 1;
    iVar2 = iVar3;
  } while( true );
}

