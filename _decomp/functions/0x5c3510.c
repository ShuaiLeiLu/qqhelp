// rea decompile_all
// name: FUN_005c3510
// address: 0x5c3510
// body: available
// range: 0x5c3510-0x5c35e0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c352a (push 0x5c35e1 followed by fs-segment stack chaining); handler 0x5c35e1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005c3510(int param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  puStack_20 = &LAB_005c35e1;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  iVar3 = FUN_0040559c(param_2);
  if (iVar3 < 1) {
    iVar3 = FUN_0040559c(*(undefined4 *)(param_1 + 0xc));
    if (iVar3 < 1) {
      FUN_00405374(&local_8,s_application_octet_stream_005c35f8);
    }
    else {
      FUN_005b6abc(*(undefined4 *)(param_1 + 0xc),&local_8);
    }
  }
  else {
    FUN_00405374(&local_8,param_2);
  }
  FUN_005bed30(local_8,s_charset_005c361c,&local_c,&local_10,2);
  FUN_00405330(param_1 + 0x14,local_10);
  if ((local_c == 0) && (*(int *)(param_1 + 0x10) == 0)) {
    cVar2 = FUN_005beb34(*(undefined4 *)(param_1 + 0x14),&DAT_005c362c);
    if (cVar2 != '\0') {
      FUN_00405374(&local_c,s_us_ascii_005c363c);
    }
  }
  if (local_c != 0) {
    FUN_00405330(param_1 + 0x10,local_c);
  }
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_005c35e8;
  puStack_20 = (undefined1 *)0x5c35e0;
  FUN_00405300(&local_10,3,puVar1);
  return;
}

