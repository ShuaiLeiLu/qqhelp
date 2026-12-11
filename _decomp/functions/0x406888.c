// rea decompile_all
// name: FUN_00406888
// address: 0x406888
// body: available
// range: 0x406888-0x406a31 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00406888(undefined4 *param_1,int param_2,int param_3,int *param_4)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int *local_20;
  int *local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  undefined4 *local_8;
  
  local_1c = (int *)*param_1;
  iVar3 = *param_4;
  local_10 = param_3;
  local_8 = param_1;
  if (iVar3 < 1) {
    local_c = param_2;
    if (iVar3 < 0) {
      FUN_004030dc(4);
    }
    FUN_00406880(local_8,local_c);
  }
  else {
    iVar4 = 0;
    if (local_1c != (int *)0x0) {
      iVar4 = local_1c[-1];
      local_1c = local_1c + -2;
    }
    param_2 = param_2 + (uint)*(byte *)(param_2 + 1);
    iVar1 = *(int *)(param_2 + 2);
    piVar2 = *(int **)(param_2 + 6);
    if (piVar2 == (int *)0x0) {
      local_c = 0;
    }
    else {
      local_c = *piVar2;
    }
    local_18 = iVar3 * iVar1;
    if (iVar1 != local_18 / iVar3) {
      FUN_004030dc(CONCAT31((int3)((uint)(local_18 / iVar3) >> 8),4),local_18 % iVar3);
    }
    local_18 = local_18 + 8;
    if ((local_1c == (int *)0x0) || (*local_1c == 1)) {
      local_20 = local_1c;
      if ((iVar3 < iVar4) && (local_c != 0)) {
        thunk_FUN_00405f54((int)local_1c + iVar3 * iVar1 + 8,local_c,iVar4 - iVar3);
      }
      FUN_00402f30(&local_20,local_18);
      local_1c = local_20;
    }
    else {
      *local_1c = *local_1c + -1;
      local_1c = (int *)FUN_00402ee0(local_18);
      local_14 = iVar4;
      if (iVar3 < iVar4) {
        local_14 = iVar3;
      }
      if (local_c == 0) {
        FUN_00403188(*local_8,local_1c + 2,local_14 * iVar1);
      }
      else {
        FUN_00403aac(local_1c + 2,local_14 * iVar1,0);
        FUN_00406868(local_1c + 2,*local_8,local_c,local_14);
      }
    }
    *local_1c = 1;
    local_1c[1] = iVar3;
    local_1c = local_1c + 2;
    FUN_00403aac((int *)(iVar1 * iVar4 + (int)local_1c),(iVar3 - iVar4) * iVar1,0);
    if (1 < local_10) {
      local_10 = local_10 + -1;
      if (-1 < iVar3 + -1) {
        iVar4 = 0;
        do {
          FUN_00406888(local_1c + iVar4,local_c,local_10,param_4 + 1);
          iVar4 = iVar4 + 1;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
      }
    }
    *local_8 = local_1c;
  }
  return;
}

