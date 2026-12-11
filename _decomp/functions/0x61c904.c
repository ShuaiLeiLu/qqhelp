// rea decompile_all
// name: FUN_0061c904
// address: 0x61c904
// body: available
// range: 0x61c904-0x61ca1c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int * FUN_0061c904(int *param_1,undefined4 *param_2,undefined4 param_3,uint param_4,int *param_5)

{
  char cVar1;
  int iVar2;
  int *piVar3;
  
  cVar1 = (**(code **)(*param_1 + 0x1c))();
  if (((cVar1 == '\0') && (*param_5 < param_5[2])) && (param_5[1] < param_5[3])) {
    iVar2 = FUN_00612f1c(param_1[0xb]);
    if (iVar2 == 1) {
      param_4 = CONCAT22((short)(~(uint)DAT_0061ca20 >> 0x10),
                         (ushort)~(uint)DAT_0061ca20 & (ushort)param_4);
    }
    piVar3 = (int *)FUN_006198b0(PTR_PTR_0060e99c,1,param_2,param_4,param_5,param_3,param_1);
    FUN_004291a4(param_1[0xe],piVar3);
    piVar3[0x26] = param_1[0x1a];
    piVar3[0x27] = param_1[0x1b];
    piVar3[0x28] = param_1[0x1c];
    piVar3[0x29] = param_1[0x1d];
    piVar3[0x2a] = param_1[0x1e];
    piVar3[0x2b] = param_1[0x1f];
    piVar3[0x2c] = param_1[0x20];
    piVar3[0x2d] = param_1[0x21];
    piVar3[0x2e] = param_1[0x22];
    piVar3[0x2f] = param_1[0x23];
    if ((param_4 & 1) == 0) {
      (**(code **)(*piVar3 + 4))();
      piVar3 = (int *)0x0;
      if (param_2 != (undefined4 *)0x0) {
        *param_2 = 0;
      }
    }
    else {
      FUN_00431ff4(piVar3,(char)param_1[0x16]);
    }
  }
  else {
    piVar3 = (int *)0x0;
    if (param_2 != (undefined4 *)0x0) {
      *param_2 = 0;
    }
  }
  return piVar3;
}

