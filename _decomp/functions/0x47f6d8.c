// rea decompile_all
// name: FUN_0047f6d8
// address: 0x47f6d8
// body: available
// range: 0x47f6d8-0x47f7c3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x47f707 (push 0x47f7c4 followed by fs-segment stack chaining); handler 0x47f7c4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047f6d8(undefined4 param_1,undefined4 param_2,undefined4 param_3,byte param_4,char param_5
                 ,undefined4 *param_6)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar6;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)0x47f6f4;
  local_c = param_2;
  local_8 = param_1;
  FUN_0040578c(param_1);
  puStack_1c = (undefined1 *)0x47f6fc;
  FUN_0040578c(local_c);
  puStack_20 = &LAB_0047f7c4;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  iVar2 = FUN_004058e0(local_8,local_c);
  if (iVar2 == 0) {
    if (param_5 == '\0') {
      FUN_00405330(param_3,local_c);
      FUN_004052dc(param_6);
    }
    else {
      FUN_004052dc(param_3);
      FUN_00405330(param_6,local_c);
    }
  }
  else {
    FUN_00405330(param_3,local_c);
    FUN_00405928(param_3,iVar2 + -1);
    iVar3 = FUN_0040559c(local_8);
    puVar6 = param_6;
    iVar4 = FUN_0040559c(local_c);
    iVar5 = FUN_0040559c(local_8);
    FUN_004057fc(local_c,iVar2 + iVar3,(iVar4 - (iVar2 + iVar3)) + iVar5 + 1,puVar6);
    if ((param_4 & 1) != 0) {
      FUN_004055a4(param_3,local_8);
    }
    if ((param_4 & 2) != 0) {
      FUN_004055e8(param_6,local_8,*param_6);
    }
  }
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0047f7cb;
  puStack_20 = (undefined1 *)0x47f7c3;
  FUN_00405300(&local_c,2,puVar1);
  return;
}

