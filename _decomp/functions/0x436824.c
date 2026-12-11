// rea decompile_all
// name: FUN_00436824
// address: 0x436824
// body: available
// range: 0x436824-0x4368c9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00436824(int *param_1,int param_2,int param_3,int *param_4)

{
  char cVar1;
  COLORREF CVar2;
  int iVar3;
  int iVar4;
  undefined1 *puVar5;
  undefined1 local_18 [16];
  int local_8;
  
  if (param_4 != (int *)0x0) {
    local_8 = param_3;
    cVar1 = (**(code **)(*param_4 + 0x1c))();
    if (cVar1 == '\0') {
      (**(code **)(*param_1 + 0x10))();
      FUN_00436fa4(param_1,DAT_004368cc);
      FUN_00436524(param_1[5]);
      CVar2 = FUN_004358a0();
      SetBkColor((HDC)param_1[1],CVar2);
      CVar2 = FUN_004358a0(*(undefined4 *)(param_1[3] + 0x18));
      SetTextColor((HDC)param_1[1],CVar2);
      iVar3 = (**(code **)(*param_4 + 0x20))();
      iVar3 = iVar3 + local_8;
      puVar5 = local_18;
      iVar4 = (**(code **)(*param_4 + 0x2c))();
      FUN_0042742c(param_2,local_8,iVar4 + param_2,puVar5,iVar3);
      (**(code **)(*param_4 + 0x14))(param_4,param_1,local_18);
      (**(code **)(*param_1 + 0xc))();
    }
  }
  return;
}

