// rea decompile_all
// name: FUN_00765e20
// address: 0x765e20
// body: available
// range: 0x765e20-0x765f1b inclusive
// range: 0x765f26-0x765f3e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x765e41 (push 0x765f3f followed by fs-segment stack chaining); handler 0x765f3f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x765e4f (push 0x765f1c followed by fs-segment stack chaining); handler 0x765f1c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00765e20(int param_1)

{
  undefined1 *puVar1;
  LPCSTR pCVar2;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar4;
  undefined4 uVar5;
  undefined4 uStack_12c;
  undefined1 *puStack_128;
  undefined1 *puStack_124;
  undefined4 local_120;
  undefined1 *puStack_11c;
  undefined1 *puStack_118;
  undefined4 local_108;
  CHAR local_104 [256];
  
  puStack_118 = local_104 + 0x100;
  puStack_124 = local_104 + 0x100;
  local_108 = 0;
  puStack_11c = &LAB_00765f3f;
  local_120 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_120;
  puStack_128 = &LAB_00765f1c;
  uStack_12c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_12c;
  uVar4 = *(char *)(param_1 + 0x815) == '\0';
  if ((bool)uVar4) {
    pCVar2 = (LPCSTR)FUN_0040579c(*(undefined4 *)PTR_DAT_00786e28);
    GetPrivateProfileStringA
              ((LPCSTR)&PTR_LAB_00765f58,&DAT_00765f54,&DAT_00765f50,local_104,0x100,pCVar2);
    FUN_0040dfc4(local_104,&local_108);
    FUN_004056e8(local_108,&DAT_00765f64);
    if ((bool)uVar4) {
      *in_FS_OFFSET = uStack_12c;
    }
    else {
      pCVar2 = (LPCSTR)FUN_0040579c(*(undefined4 *)PTR_DAT_00786e28);
      WritePrivateProfileStringA((LPCSTR)&PTR_LAB_00765f58,&DAT_00765f54,&DAT_00765f68,pCVar2);
      uVar5 = 1;
      uVar3 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x48c));
      uVar3 = FUN_00582728(uVar3,&LAB_00765f8c,&DAT_00765f74);
      FUN_00582c80(8000);
      FUN_00582880(uVar3);
      *in_FS_OFFSET = uVar5;
    }
  }
  else {
    *in_FS_OFFSET = uStack_12c;
    puStack_124 = local_104 + 0x100;
    puStack_118 = local_104 + 0x100;
  }
  puVar1 = puStack_11c;
  *in_FS_OFFSET = puStack_124;
  puStack_11c = &LAB_00765f46;
  local_120 = 0x765f3e;
  FUN_004052dc(&local_108,puStack_124,puVar1);
  return;
}

