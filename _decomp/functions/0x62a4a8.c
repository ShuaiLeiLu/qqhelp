// rea decompile_all
// name: FUN_0062a4a8
// address: 0x62a4a8
// body: available
// range: 0x62a4a8-0x62a5c0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x62a4bd (push 0x62a5c1 followed by fs-segment stack chaining); handler 0x62a5c1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0062a4a8(int *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined1 *puVar4;
  undefined4 *in_FS_OFFSET;
  int *piVar5;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_1c = &LAB_0062a5c1;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  cVar1 = *(char *)*param_1;
  puVar4 = (undefined1 *)((int)register0x00000010 + -4);
  if (cVar1 == '-') {
    piVar5 = param_1;
    iVar2 = FUN_0040559c(*param_1,param_2,param_3,param_1);
    FUN_004057fc(*param_1,2,iVar2 + -1,piVar5);
    puVar4 = puStack_18;
  }
  puStack_18 = puVar4;
  iVar2 = FUN_0040559c(*param_1);
  iVar3 = thunk_FUN_004057a8(param_1);
  *(char *)(iVar3 + -1 + iVar2) = *(char *)(*param_1 + -1 + iVar2) + '\x01';
  while ((iVar3 = iVar2, 1 < iVar3 && (*(char *)(*param_1 + -1 + iVar3) == ':'))) {
    iVar2 = thunk_FUN_004057a8(param_1);
    *(undefined1 *)(iVar2 + -1 + iVar3) = 0x30;
    iVar2 = iVar3 + -1;
    if (0 < iVar2) {
      if (*(char *)(*param_1 + -1 + iVar2) == *(char *)(param_4 + -1)) {
        piVar5 = param_1;
        FUN_004054c4(&local_8,*(undefined1 *)(param_4 + -1));
        iVar2 = FUN_004058e0(local_8,*param_1);
        FUN_004057fc(*param_1,1,iVar2 + -1,piVar5);
        iVar2 = iVar3 + -2;
      }
      iVar3 = thunk_FUN_004057a8(param_1);
      *(char *)(iVar3 + -1 + iVar2) = *(char *)(*param_1 + -1 + iVar2) + '\x01';
    }
  }
  if ((iVar3 == 1) && (*(char *)*param_1 == ':')) {
    puVar4 = (undefined1 *)thunk_FUN_004057a8(param_1);
    *puVar4 = 0x30;
    FUN_004055e8(param_1,&DAT_0062a5d8,*param_1);
  }
  if (cVar1 != '-') {
    FUN_00405330(param_1,*param_1);
  }
  else {
    FUN_004055e8(param_1,&DAT_0062a5e4,*param_1);
  }
  puVar4 = puStack_18;
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0062a5c8;
  puStack_1c = (undefined1 *)0x62a5c0;
  FUN_004052dc(&local_8,uStack_20,puVar4);
  return;
}

