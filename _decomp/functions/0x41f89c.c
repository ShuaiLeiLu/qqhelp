// rea decompile_all
// name: FUN_0041f89c
// address: 0x41f89c
// body: available
// range: 0x41f89c-0x41f935 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041f89c(undefined4 param_1,short *param_2,undefined4 param_3)

{
  short sVar1;
  char cVar2;
  undefined4 uVar3;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 uVar4;
  undefined4 local_c;
  
  sVar1 = *param_2;
  local_c = param_3;
  if (sVar1 == 0) {
    FUN_00407300(param_1);
  }
  else if (sVar1 == 1) {
    if ((char)PTR_LAB_00776108 != '\0') {
      FUN_0041abfc(1,9);
    }
    FUN_00407300(param_1);
  }
  else if (sVar1 == 9) {
    FUN_00407318(param_1,*(undefined4 *)(param_2 + 4));
  }
  else if (sVar1 == 0x4009) {
    FUN_00407318(param_1,**(undefined4 **)(param_2 + 4));
  }
  else {
    cVar2 = FUN_0042368c(*param_2,&local_c);
    uVar4 = extraout_var;
    if (cVar2 != '\0') {
      uVar3 = FUN_00407300(param_1);
      cVar2 = FUN_00404460(local_c,&DAT_0041f938,uVar3);
      uVar4 = extraout_var_00;
      if (cVar2 != '\0') {
        return;
      }
    }
    FUN_0041abfc(*param_2,CONCAT22(uVar4,9));
  }
  return;
}

