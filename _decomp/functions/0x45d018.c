// rea decompile_all
// name: FUN_0045d018
// address: 0x45d018
// body: available
// range: 0x45d018-0x45d181 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045d018(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  undefined4 local_1c;
  int local_18;
  char local_14;
  int local_c;
  int local_8;
  
  (**(code **)(**(int **)(param_4 + -0xc) + 8))();
  cVar4 = (char)param_1;
  if (((*(int *)(param_4 + -0x10) != 0) &&
      (((cVar4 == '\0' || (*(char *)(*(int *)(param_4 + -0x10) + 0x57) != '\0')) ||
       (((*(byte *)(*(int *)(param_4 + -0x10) + 0x1c) & 0x10) != 0 &&
        ((*(byte *)(*(int *)(param_4 + -0x10) + 0x51) & 4) == 0)))))) &&
     (cVar4 == *(char *)(*(int *)(param_4 + -0x10) + 0x5b))) {
    FUN_00428b94(*(undefined4 *)(param_4 + -0xc),*(undefined4 *)(param_4 + -0x10));
  }
  local_c = FUN_0045d814(*(undefined4 *)(param_4 + -4));
  if (-1 < local_c + -1) {
    local_8 = 0;
    do {
      iVar2 = FUN_0045d7d8(*(undefined4 *)(param_4 + -4),local_8);
      if (((cVar4 == *(char *)(iVar2 + 0x5b)) &&
          ((((cVar4 == '\0' || (*(char *)(iVar2 + 0x57) != '\0')) ||
            (DAT_0045d184 == (DAT_0045d184 & *(uint *)(iVar2 + 0x50)))) ||
           (((*(byte *)(iVar2 + 0x1c) & 0x10) != 0 && ((*(byte *)(iVar2 + 0x51) & 4) == 0)))))) &&
         (iVar2 != *(int *)(param_4 + -0x10))) {
        for (iVar5 = 0; iVar5 < *(int *)(*(int *)(param_4 + -0xc) + 8); iVar5 = iVar5 + 1) {
          iVar6 = param_4;
          uVar3 = FUN_00428d5c(*(undefined4 *)(param_4 + -0xc),iVar5);
          cVar1 = FUN_0045cb4c(iVar2,uVar3,param_1,iVar6);
          if (cVar1 != '\0') break;
        }
        FUN_00428de0(*(undefined4 *)(param_4 + -0xc),iVar5,iVar2);
      }
      local_8 = local_8 + 1;
      local_c = local_c + -1;
    } while (local_c != 0);
  }
  local_c = *(int *)(*(int *)(param_4 + -0xc) + 8);
  if (-1 < local_c + -1) {
    local_8 = 0;
    do {
      local_1c = *(undefined4 *)(param_4 + -0xc);
      local_18 = local_8;
      iVar2 = param_4;
      local_14 = cVar4;
      uVar3 = FUN_00428d5c(*(undefined4 *)(param_4 + -0xc),local_8);
      FUN_0045cbd8(uVar3,param_1,&local_1c,iVar2);
      local_8 = local_8 + 1;
      local_c = local_c + -1;
    } while (local_c != 0);
  }
  return;
}

