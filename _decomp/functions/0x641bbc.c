// rea decompile_all
// name: FUN_00641bbc
// address: 0x641bbc
// body: available
// range: 0x641bbc-0x641d50 inclusive
// range: 0x641d58-0x641d61 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x641c37 (push 0x641d51 followed by fs-segment stack chaining); handler 0x641d51 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_00641bbc(int *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  char cVar4;
  undefined4 uVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  int local_14;
  undefined1 local_10 [12];
  
  puStack_24 = (undefined1 *)0x641bd2;
  FUN_0064259c(param_1);
  puStack_24 = (undefined1 *)0x641be2;
  (**(code **)(*param_1 + 0xfc))();
  if (((param_2 < 1) || (*(char *)((int)param_1 + 0xa1) != '\0')) &&
     ((-1 < param_2 || ((char)param_1[0x28] != '\0')))) {
    return 0;
  }
  *(undefined1 *)(param_1 + 0x28) = 0;
  *(undefined1 *)((int)param_1 + 0xa1) = 0;
  iVar1 = param_1[0x14];
  local_14 = 0;
  puStack_28 = &LAB_00641d51;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_24 = local_10 + 0xc;
  for (; 0 < param_2; param_2 = param_2 + -1) {
    iVar2 = param_1[0x14];
    if (param_1[0x15] < iVar2 + -1) {
      param_1[0x15] = param_1[0x15] + 1;
    }
    else {
      iVar3 = param_1[0x13];
      cVar4 = (**(code **)(*param_1 + 0x140))();
      if (cVar4 == '\0') {
        *(undefined1 *)((int)param_1 + 0xa1) = 1;
        break;
      }
      local_14 = local_14 - (uint)(iVar3 <= iVar2);
      if (param_1[0x15] < param_1[0x14] + -1) {
        param_1[0x15] = param_1[0x15] + 1;
      }
    }
  }
  do {
    if (-1 < param_2) {
LAB_00641d0c:
      *in_FS_OFFSET = uStack_2c;
      puStack_24 = (undefined1 *)0x641d58;
      if (param_1[0x14] == iVar1) {
        puStack_28 = (undefined1 *)0x641d45;
        (**(code **)(*param_1 + 0xac))(param_1,3,local_14);
      }
      else {
        puStack_28 = (undefined1 *)0x641d33;
        (**(code **)(*param_1 + 0xac))(param_1,2,0);
      }
      puStack_28 = (undefined1 *)0x641d50;
      uVar5 = (**(code **)(*param_1 + 0xd8))();
      return uVar5;
    }
    if (param_1[0x15] < 1) {
      iVar3 = param_1[0x14];
      iVar2 = param_1[0x13];
      cVar4 = (**(code **)(*param_1 + 0x148))();
      if (cVar4 == '\0') {
        *(undefined1 *)(param_1 + 0x28) = 1;
        goto LAB_00641d0c;
      }
      local_14 = local_14 + (uint)(iVar2 <= iVar3);
      if (0 < param_1[0x15]) {
        param_1[0x15] = param_1[0x15] + -1;
      }
    }
    else {
      param_1[0x15] = param_1[0x15] + -1;
    }
    param_2 = param_2 + 1;
  } while( true );
}

