// rea decompile_all
// name: FUN_00420e58
// address: 0x420e58
// body: available
// range: 0x420e58-0x420f3d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1 FUN_00420e58(undefined4 param_1,char param_2,int param_3)

{
  char cVar1;
  int iVar2;
  undefined1 uVar3;
  
  uVar3 = 1;
  cVar1 = (char)param_1;
  if (param_3 == 0xe) {
    if ((char)PTR_LAB_00408d01_1_00776100 == '\0') {
      FUN_0041acec();
    }
    else if ((char)PTR_LAB_00408d01_1_00776100 == '\x01') {
      uVar3 = DAT_007761c8;
    }
    else if ((char)PTR_LAB_00408d01_1_00776100 == '\x02') {
      if ((cVar1 == '\x02') && (param_2 == '\x02')) {
        iVar2 = 1;
      }
      else {
        iVar2 = 0;
      }
      uVar3 = (&DAT_007761c8)[iVar2];
    }
  }
  else if (param_3 == 0xf) {
    if ((char)PTR_LAB_00408d01_1_00776100 == '\0') {
      FUN_0041acec();
    }
    else if ((char)PTR_LAB_00408d01_1_00776100 == '\x01') {
      uVar3 = DAT_007761ca;
    }
    else if ((char)PTR_LAB_00408d01_1_00776100 == '\x02') {
      if ((cVar1 == '\x02') && (param_2 == '\x02')) {
        iVar2 = 0;
      }
      else {
        iVar2 = 1;
      }
      uVar3 = (&DAT_007761ca)[iVar2];
    }
  }
  else if (param_3 - 0x10U < 4) {
    if ((char)PTR_LAB_00408d01_1_00776104 == '\0') {
      FUN_0041acec();
    }
    else if ((char)PTR_LAB_00408d01_1_00776104 == '\x01') {
      uVar3 = (&DAT_007761ac)[param_3 * 2];
    }
    else if ((char)PTR_LAB_00408d01_1_00776104 == '\x02') {
      if (cVar1 == '\x02') {
        if (param_2 == '\x02') {
          uVar3 = 1;
        }
        else {
          uVar3 = 0;
        }
      }
      else {
        uVar3 = 2;
      }
    }
  }
  else {
    FUN_0041ac98(param_1,param_3 + -0x14);
  }
  return uVar3;
}

