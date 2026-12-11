// rea decompile_all
// name: FUN_0063df30
// address: 0x63df30
// body: available
// range: 0x63df30-0x63dfc0 inclusive
// range: 0x63dfda-0x63dffb inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x63df95 (push 0x63dfc1 followed by fs-segment stack chaining); handler 0x63dfc1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0063df30(undefined4 param_1,byte param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  puStack_18 = (undefined1 *)0x63df44;
  iVar2 = FUN_0063dea0(param_1);
  *(byte *)(iVar2 + 0x38) = param_2;
  puStack_18 = (undefined1 *)0x63df4f;
  iVar2 = FUN_0063e6d0(param_1);
  if (iVar2 != 0) {
    puStack_18 = (undefined1 *)0x63df5f;
    iVar2 = FUN_0063e6d0(param_1);
    if ((*(byte *)(iVar2 + 0x1c) & 0x10) != 0) {
      puStack_18 = (undefined1 *)0x63df71;
      FUN_0063dea0(param_1);
      puStack_18 = (undefined1 *)0x63df76;
      cVar1 = FUN_0063ded0();
      if (cVar1 == '\0') {
        iVar2 = *(int *)(&DAT_00785970 + (uint)param_2 * 4);
        if (iVar2 == 10) {
          puStack_18 = (undefined1 *)0x63dfe2;
          FUN_0063dea0(param_1);
          puStack_18 = (undefined1 *)0x63dfe7;
          FUN_0063e67c();
          return;
        }
        puStack_1c = &LAB_0063dfc1;
        uStack_20 = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_20;
        puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
        iVar3 = FUN_0063dea0(param_1);
        iVar4 = FUN_0063dea0(param_1);
        FUN_0041bdc0(iVar4 + 0x18,iVar3 + 0x18,iVar2);
        *in_FS_OFFSET = uStack_20;
        return;
      }
    }
  }
  puStack_18 = (undefined1 *)0x63dff1;
  FUN_0063dea0(param_1);
  puStack_18 = (undefined1 *)0x63dff6;
  FUN_0063e67c();
  return;
}

