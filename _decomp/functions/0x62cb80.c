// rea decompile_all
// name: FUN_0062cb80
// address: 0x62cb80
// body: available
// range: 0x62cb80-0x62cce6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0062cb80(int param_1,int param_2,undefined1 *param_3)

{
  undefined1 uVar1;
  ushort uVar2;
  ushort uVar3;
  int iVar4;
  bool bVar5;
  bool bVar6;
  undefined1 local_57;
  byte local_56;
  undefined1 local_55 [32];
  undefined1 local_35;
  byte local_34;
  undefined1 local_33 [35];
  
  FUN_0062c610(param_1,param_2,&local_57,1,&local_35);
  bVar5 = (*(byte *)(param_1 + 1) & 0x80) != 0;
  bVar6 = (*(byte *)(param_2 + 1) & 0x80) != 0;
  *param_3 = local_57;
  if ((bVar5 == bVar6) || ((local_34 & 0x3f) <= (local_56 & 0x3f))) {
    param_3[1] = local_56;
  }
  else {
    uVar1 = FUN_0062c184(local_56);
    param_3[1] = uVar1;
  }
  FUN_00403aac(param_3 + 2,0x20,0,param_2,local_55,local_33);
  if (bVar5 == bVar6) {
    FUN_0062c024();
  }
  else {
    uVar2 = FUN_0062bf28();
    uVar3 = FUN_0062bf28();
    if (uVar3 < uVar2) {
      FUN_0062bf6c();
    }
    else if (uVar2 < uVar3) {
      FUN_0062bf6c();
      uVar1 = FUN_0062c184(param_3[1]);
      param_3[1] = uVar1;
    }
    else {
      iVar4 = FUN_0062c0dc();
      if (iVar4 < 0) {
        FUN_0062bf6c();
        uVar1 = FUN_0062c184(param_3[1]);
        param_3[1] = uVar1;
      }
      else {
        FUN_0062bf6c();
      }
    }
  }
  return;
}

