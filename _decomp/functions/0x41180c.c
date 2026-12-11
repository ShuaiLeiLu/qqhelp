// rea decompile_all
// name: FUN_0041180c
// address: 0x41180c
// body: available
// range: 0x41180c-0x4119d9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1 FUN_0041180c(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  char cVar1;
  undefined1 uVar2;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  int iVar3;
  undefined1 local_13;
  undefined2 local_12;
  undefined2 local_10;
  undefined2 local_e;
  ushort local_c;
  undefined1 local_9;
  undefined4 local_8;
  
  local_9 = 0;
  iVar3 = -1;
  local_8 = param_3;
  cVar1 = FUN_00410d34(param_1,param_2,*(undefined4 *)(param_4 + 0x14));
  if ((cVar1 == '\0') && (cVar1 = FUN_00410d34(param_1,param_2,&DAT_004119e4), cVar1 == '\0')) {
    cVar1 = FUN_00410d34(param_1,param_2,*(undefined4 *)(param_4 + 0x18));
    if ((cVar1 != '\0') || (cVar1 = FUN_00410d34(param_1,param_2,&DAT_004119f0), cVar1 != '\0')) {
      iVar3 = 0xc;
    }
  }
  else {
    iVar3 = 0;
  }
  if (-1 < iVar3) {
    FUN_00410c7c(param_1,param_2);
  }
  cVar1 = FUN_00410ca0(param_1,param_2,&local_c,&local_13);
  if (cVar1 == '\0') {
    return local_9;
  }
  local_e = 0;
  local_10 = 0;
  local_12 = 0;
  cVar1 = FUN_00410dc0(param_1,param_2,*(undefined1 *)(param_4 + 6));
  if (cVar1 != '\0') {
    cVar1 = FUN_00410ca0(param_1,param_2,&local_e,&local_13);
    if (cVar1 == '\0') {
      return local_9;
    }
    cVar1 = FUN_00410dc0(param_1,param_2,*(undefined1 *)(param_4 + 6));
    if (cVar1 != '\0') {
      cVar1 = FUN_00410ca0(param_1,param_2,&local_10,&local_13);
      if (cVar1 == '\0') {
        return local_9;
      }
      cVar1 = FUN_00410dc0(param_1,param_2,*(undefined1 *)(param_4 + 3));
      if ((cVar1 != '\0') &&
         (cVar1 = FUN_00410ca0(param_1,param_2,&local_12,&local_13), cVar1 == '\0')) {
        return local_9;
      }
    }
  }
  if (iVar3 < 0) {
    cVar1 = FUN_00410d34(param_1,param_2,*(undefined4 *)(param_4 + 0x14));
    if ((cVar1 == '\0') && (cVar1 = FUN_00410d34(param_1,param_2,&DAT_004119e4), cVar1 == '\0')) {
      cVar1 = FUN_00410d34(param_1,param_2,*(undefined4 *)(param_4 + 0x18));
      if ((cVar1 != '\0') || (cVar1 = FUN_00410d34(param_1,param_2,&DAT_004119f0), cVar1 != '\0')) {
        iVar3 = 0xc;
      }
    }
    else {
      iVar3 = 0;
    }
  }
  if (-1 < iVar3) {
    if (local_c == 0) {
      return local_9;
    }
    if (0xc < local_c) {
      return local_9;
    }
    if (local_c == 0xc) {
      local_c = 0;
    }
    local_c = local_c + (short)iVar3;
  }
  FUN_00410c7c(param_1,param_2);
  uVar2 = FUN_0040fb80(local_c,CONCAT22(extraout_var_01,local_e),CONCAT22(extraout_var_00,local_10),
                       local_8,CONCAT22(extraout_var,local_12));
  return uVar2;
}

