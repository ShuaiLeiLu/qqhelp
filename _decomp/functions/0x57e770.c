// rea decompile_all
// name: FUN_0057e770
// address: 0x57e770
// body: available
// range: 0x57e770-0x57e82e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0057e770(int *param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 local_14;
  
  puVar5 = &local_14;
  if ((param_1 == (int *)0x0) || (param_1[7] == 0)) {
    uVar3 = 0xfffffffe;
  }
  else {
    piVar1 = (int *)param_1[7];
    if ((param_1[1] == 0) && ((uint)piVar1[0xf] < 8)) {
      uVar3 = 0xfffffffb;
    }
    else {
      local_14 = param_3;
      if (*piVar1 != 0x1f) {
        *piVar1 = 0x1f;
        piVar1[0xe] = piVar1[0xe] << ((byte)piVar1[0xf] & 7);
        piVar1[0xf] = piVar1[0xf] - (piVar1[0xf] & 7U);
        iVar4 = 0;
        while (7 < (uint)piVar1[0xf]) {
          iVar4 = iVar4 + 1;
          *(char *)puVar5 = (char)piVar1[0xe];
          puVar5 = (undefined4 *)((int)puVar5 + 1);
          piVar1[0xe] = (uint)piVar1[0xe] >> 8;
          piVar1[0xf] = piVar1[0xf] + -8;
        }
        piVar1[0x1a] = 0;
        FUN_0057e728(piVar1 + 0x1a,&local_14,iVar4);
      }
      iVar4 = FUN_0057e728(piVar1 + 0x1a,*param_1,param_1[1]);
      param_1[1] = param_1[1] - iVar4;
      *param_1 = *param_1 + iVar4;
      param_1[2] = param_1[2] + iVar4;
      if (piVar1[0x1a] == 4) {
        iVar4 = param_1[2];
        iVar2 = param_1[5];
        FUN_0057ccd0(param_1);
        param_1[2] = iVar4;
        param_1[5] = iVar2;
        *piVar1 = 0xb;
        uVar3 = 0;
      }
      else {
        uVar3 = 0xfffffffd;
      }
    }
  }
  return uVar3;
}

