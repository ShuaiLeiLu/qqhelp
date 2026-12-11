// rea decompile_all
// name: FUN_00406094
// address: 0x406094
// body: available
// range: 0x406094-0x406152 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x4060cd to 0x4030dc FUN_004030dc (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00406094(undefined4 *param_1,char *param_2,int param_3)

{
  char cVar1;
  undefined4 uVar2;
  bool bVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  
  if (param_3 != 0) {
    cVar1 = *param_2;
    uVar4 = (uint)(byte)param_2[1];
    if (cVar1 == '\n') {
      do {
        uVar2 = *param_1;
        param_1 = param_1 + 1;
        FUN_0040578c(uVar2);
        iVar6 = param_3 + -1;
        bVar3 = 0 < param_3;
        param_3 = iVar6;
      } while (iVar6 != 0 && bVar3);
    }
    else if (cVar1 == '\v') {
      do {
        FUN_00405e18(param_1);
        iVar6 = param_3 + -1;
        bVar3 = 0 < param_3;
        param_1 = param_1 + 1;
        param_3 = iVar6;
      } while (iVar6 != 0 && bVar3);
    }
    else if (cVar1 == '\f') {
      do {
        FUN_0040607c(param_1);
        iVar6 = param_3 + -1;
        bVar3 = 0 < param_3;
        param_1 = param_1 + 4;
        param_3 = iVar6;
      } while (iVar6 != 0 && bVar3);
    }
    else if (cVar1 == '\r') {
      do {
        iVar6 = *(int *)(param_2 + uVar4 + 2);
        FUN_00406094(param_1,**(undefined4 **)(param_2 + uVar4 + 10),
                     *(undefined4 *)(param_2 + uVar4 + 6));
        iVar5 = param_3 + -1;
        bVar3 = 0 < param_3;
        param_1 = (undefined4 *)((int)param_1 + iVar6);
        param_3 = iVar5;
      } while (iVar5 != 0 && bVar3);
    }
    else if (cVar1 == '\x0e') {
      do {
        iVar6 = *(int *)(param_2 + uVar4 + 2);
        FUN_0040604c(param_1,param_2);
        iVar5 = param_3 + -1;
        bVar3 = 0 < param_3;
        param_1 = (undefined4 *)((int)param_1 + iVar6);
        param_3 = iVar5;
      } while (iVar5 != 0 && bVar3);
    }
    else if (cVar1 == '\x0f') {
      do {
        uVar2 = *param_1;
        param_1 = param_1 + 1;
        FUN_00407374(uVar2);
        iVar6 = param_3 + -1;
        bVar3 = 0 < param_3;
        param_3 = iVar6;
      } while (iVar6 != 0 && bVar3);
    }
    else {
      if (cVar1 != '\x11') {
        FUN_004030dc(2);
        return;
      }
      do {
        uVar2 = *param_1;
        param_1 = param_1 + 1;
        FUN_00406bc4(uVar2);
        iVar6 = param_3 + -1;
        bVar3 = 0 < param_3;
        param_3 = iVar6;
      } while (iVar6 != 0 && bVar3);
    }
  }
  return;
}

