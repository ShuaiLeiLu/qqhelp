// rea decompile_all
// name: FUN_0041f7d0
// address: 0x41f7d0
// body: available
// range: 0x41f7d0-0x41f888 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041f7d0(undefined4 param_1,ushort *param_2,undefined4 param_3)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  undefined4 uVar4;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 uVar5;
  undefined4 local_c;
  
  uVar2 = (uint)*param_2;
  local_c = param_3;
  if (uVar2 < 0xe) {
    if (uVar2 != 0xd) {
      if (uVar2 == 0) {
        FUN_00407300(param_1);
        return;
      }
      if (uVar2 == 1) {
        if ((char)PTR_LAB_00776108 != '\0') {
          FUN_0041abfc(1,0xd);
        }
        FUN_00407300(param_1);
        return;
      }
      iVar3 = uVar2 - 9;
      if (iVar3 != 0) goto LAB_0041f851;
    }
    FUN_00407318(param_1,*(undefined4 *)(param_2 + 4));
  }
  else {
    if (uVar2 == 0x101) {
      FUN_0041f758(param_1,param_2);
      return;
    }
    if ((uVar2 == 0x4009) || (iVar3 = uVar2 - 0x400d, iVar3 == 0)) {
      FUN_00407318(param_1,**(undefined4 **)(param_2 + 4));
      return;
    }
LAB_0041f851:
    cVar1 = FUN_0042368c(CONCAT22((short)((uint)iVar3 >> 0x10),*param_2),&local_c);
    uVar5 = extraout_var;
    if (cVar1 != '\0') {
      uVar4 = FUN_00407300(param_1);
      cVar1 = FUN_00404460(local_c,&DAT_0041f88c,uVar4);
      uVar5 = extraout_var_00;
      if (cVar1 != '\0') {
        return;
      }
    }
    FUN_0041abfc(*param_2,CONCAT22(uVar5,0xd));
  }
  return;
}

