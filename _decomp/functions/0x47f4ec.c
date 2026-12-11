// rea decompile_all
// name: FUN_0047f4ec
// address: 0x47f4ec
// body: available
// range: 0x47f4ec-0x47f5ac inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x47f510 (push 0x47f5ad followed by fs-segment stack chaining); handler 0x47f5ad lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047f4ec(undefined4 param_1,char param_2)

{
  undefined1 *puVar1;
  int iVar2;
  LPCSTR pCVar3;
  LPCSTR pCVar4;
  HWND pHVar5;
  undefined4 *in_FS_OFFSET;
  LPCSTR pCVar6;
  LPCSTR pCVar7;
  INT IVar8;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  int local_c;
  undefined4 local_8;
  
  local_c = 0;
  puStack_14 = (undefined1 *)0x47f505;
  local_8 = param_1;
  FUN_0040578c(param_1);
  puStack_18 = &LAB_0047f5ad;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  iVar2 = FUN_004058e0(&DAT_0047f5c4,local_8);
  if (iVar2 == 0) {
    FUN_004055e8(&local_8,s_http____0047f5d0,local_8);
  }
  if (param_2 != '\0') {
    FUN_0047f16c(s__html_0047f5e0,&local_c);
    if (local_c != 0) {
      IVar8 = 1;
      pCVar7 = (LPCSTR)0x0;
      pCVar3 = (LPCSTR)FUN_0040579c(local_8);
      pCVar4 = (LPCSTR)FUN_0040579c(local_c);
      pCVar6 = &DAT_0047f5e8;
      pHVar5 = GetDesktopWindow();
      ShellExecuteA(pHVar5,pCVar6,pCVar4,pCVar3,pCVar7,IVar8);
      goto LAB_0047f592;
    }
  }
  IVar8 = 1;
  pCVar7 = (LPCSTR)0x0;
  pCVar6 = (LPCSTR)0x0;
  pCVar3 = (LPCSTR)FUN_0040579c(local_8);
  pCVar4 = &DAT_0047f5e8;
  pHVar5 = GetDesktopWindow();
  ShellExecuteA(pHVar5,pCVar4,pCVar3,pCVar6,pCVar7,IVar8);
LAB_0047f592:
  puVar1 = puStack_14;
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0047f5b4;
  puStack_18 = (undefined1 *)0x47f5ac;
  FUN_00405300(&local_c,2,puVar1);
  return;
}

