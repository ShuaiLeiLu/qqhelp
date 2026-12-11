// rea decompile_all
// name: FUN_0040565c
// address: 0x40565c
// body: available
// range: 0x40565c-0x4056e4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0040565c(int *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  code *UNRECOVERED_JUMPTABLE;
  int iStackY_18;
  
  iVar4 = 0;
  iVar2 = *(int *)((int)register0x00000010 + param_2 * 4);
  if ((iVar2 == 0) || (*param_1 != iVar2)) {
    iVar1 = 0;
    iVar3 = param_2;
  }
  else {
    iVar1 = *(int *)(iVar2 + -4);
    iVar3 = param_2 + -1;
    iVar4 = iVar2;
  }
  do {
    iVar2 = *(int *)((int)register0x00000010 + iVar3 * 4);
    if ((iVar2 != 0) && (iVar1 = iVar1 + *(int *)(iVar2 + -4), iVar4 == iVar2)) {
      iVar4 = 0;
    }
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  if (iVar4 == 0) {
    iVar2 = FUN_004053a0();
    piVar5 = (int *)0x0;
    iStackY_18 = iVar2;
  }
  else {
    iVar4 = *(int *)(iVar4 + -4);
    piVar5 = param_1;
    FUN_00405928(param_1,iVar1,iVar2,param_1,param_2);
    param_2 = param_2 + -1;
    iVar2 = iVar4 + *piVar5;
    iStackY_18 = *piVar5;
    param_1 = piVar5;
  }
  do {
    iVar4 = *(int *)((int)register0x00000010 + param_2 * 4);
    iVar1 = iVar2;
    if (iVar4 != 0) {
      iVar1 = iVar2 + *(int *)(iVar4 + -4);
      FUN_00403188(iVar4,iVar2);
    }
    param_2 = param_2 + -1;
    iVar2 = iVar1;
  } while (param_2 != 0);
  if (piVar5 == (int *)0x0) {
    if (iStackY_18 != 0) {
      *(int *)(iStackY_18 + -8) = *(int *)(iStackY_18 + -8) + -1;
    }
    FUN_00405330(param_1);
  }
                    /* WARNING: Could not recover jumptable at 0x004056e3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(UNRECOVERED_JUMPTABLE);
  return;
}

