// rea decompile_all
// name: FUN_0041d244
// address: 0x41d244
// body: available
// range: 0x41d244-0x41d25d inclusive
// range: 0x41d2b2-0x41d41f inclusive
// range: 0x41d474-0x41d587 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_0041d244(ushort *param_1,undefined4 param_2,uint param_3)

{
  ushort uVar1;
  char cVar2;
  bool bVar3;
  uint local_8;
  
  uVar1 = *param_1;
  local_8 = param_3;
  switch(uVar1) {
  case 0:
    local_8 = 0;
    break;
  case 1:
    if ((char)PTR_LAB_00776108 != '\0') {
      FUN_0041abfc(1,0xb);
    }
    local_8 = 0;
    break;
  case 2:
    local_8 = (uint)(param_1[4] != 0);
    break;
  case 3:
    local_8 = (uint)(*(int *)(param_1 + 4) != 0);
    break;
  case 4:
    local_8 = (uint)(*(float *)(param_1 + 4) != _DAT_0041d588);
    break;
  case 5:
    local_8 = (uint)(*(double *)(param_1 + 4) != (double)_DAT_0041d588);
    break;
  case 6:
    local_8 = (uint)((float)*(longlong *)(param_1 + 4) != _DAT_0041d588);
    break;
  case 7:
    local_8 = (uint)(*(double *)(param_1 + 4) != (double)_DAT_0041d588);
    break;
  case 8:
    local_8 = FUN_0041d08c(param_1);
    local_8 = local_8 & 0xff;
    break;
  case 9:
  case 0xd:
    local_8 = FUN_0041d154(param_1);
    local_8 = local_8 & 0xff;
    break;
  default:
    if (uVar1 == 0x100) {
      local_8 = FUN_0041d08c(param_1);
      local_8 = local_8 & 0xff;
    }
    else if (uVar1 == 0x101) {
      local_8 = FUN_0041d194(param_1);
      local_8 = local_8 & 0xff;
    }
    else if ((uVar1 & 0x4000) == 0) {
      cVar2 = FUN_0041d1f8(param_1,&local_8);
      if (cVar2 == '\0') {
        local_8 = FUN_0041d154(param_1);
        local_8 = local_8 & 0xff;
      }
    }
    else {
      switch(uVar1 & 0xbfff) {
      default:
        local_8 = FUN_0041d154(param_1);
        local_8 = local_8 & 0xff;
        break;
      case 2:
        local_8 = (uint)(**(short **)(param_1 + 4) != 0);
        break;
      case 3:
        local_8 = (uint)(**(int **)(param_1 + 4) != 0);
        break;
      case 4:
        local_8 = (uint)(**(float **)(param_1 + 4) != _DAT_0041d588);
        break;
      case 5:
        local_8 = (uint)(**(double **)(param_1 + 4) != (double)_DAT_0041d588);
        break;
      case 6:
        local_8 = (uint)((float)**(longlong **)(param_1 + 4) != _DAT_0041d588);
        break;
      case 7:
        local_8 = (uint)(**(double **)(param_1 + 4) != (double)_DAT_0041d588);
        break;
      case 8:
        local_8 = FUN_0041d08c(param_1);
        local_8 = local_8 & 0xff;
        break;
      case 0xb:
        local_8 = (uint)(**(short **)(param_1 + 4) != 0);
        break;
      case 0xc:
        local_8 = FUN_0041d244(*(undefined4 *)(param_1 + 4));
        local_8 = local_8 & 0xff;
        break;
      case 0x10:
        local_8 = (uint)(**(char **)(param_1 + 4) != '\0');
        break;
      case 0x11:
        local_8 = (uint)(**(char **)(param_1 + 4) != '\0');
        break;
      case 0x12:
        local_8 = (uint)(**(short **)(param_1 + 4) != 0);
        break;
      case 0x13:
        local_8 = (uint)(**(int **)(param_1 + 4) != 0);
        break;
      case 0x14:
        bVar3 = false;
        if ((*(int **)(param_1 + 4))[1] == 0) {
          bVar3 = **(int **)(param_1 + 4) == 0;
        }
        local_8 = (uint)!bVar3;
      }
    }
    break;
  case 0xb:
    local_8 = (uint)(param_1[4] != 0);
    break;
  case 0xc:
    local_8 = FUN_0041d244(*(undefined4 *)(param_1 + 4));
    local_8 = local_8 & 0xff;
    break;
  case 0x10:
    local_8 = (uint)((char)param_1[4] != '\0');
    break;
  case 0x11:
    local_8 = (uint)((char)param_1[4] != '\0');
    break;
  case 0x12:
    local_8 = (uint)(param_1[4] != 0);
    break;
  case 0x13:
    local_8 = (uint)(*(int *)(param_1 + 4) != 0);
    break;
  case 0x14:
    bVar3 = false;
    if (*(int *)(param_1 + 6) == 0) {
      bVar3 = *(int *)(param_1 + 4) == 0;
    }
    local_8 = (uint)!bVar3;
  }
  return local_8 & 0xff;
}

