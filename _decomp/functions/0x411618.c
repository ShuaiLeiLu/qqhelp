// rea decompile_all
// name: FUN_00411618
// address: 0x411618
// body: available
// range: 0x411618-0x4117f3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_00411618(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  undefined2 extraout_var;
  undefined4 uVar2;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  int iVar3;
  ushort local_1c;
  undefined2 local_1a;
  undefined2 local_18;
  undefined2 local_16;
  undefined1 local_14 [4];
  
  iVar3 = -1;
  cVar1 = FUN_00410d34(param_1,param_2,DAT_0078a8c0,param_3);
  if ((cVar1 == '\0') && (cVar1 = FUN_00410d34(param_1,param_2,&DAT_004117fc), cVar1 == '\0')) {
    cVar1 = FUN_00410d34(param_1,param_2,DAT_0078a8c4);
    if ((cVar1 != '\0') || (cVar1 = FUN_00410d34(param_1,param_2,&DAT_00411808), cVar1 != '\0')) {
      iVar3 = 0xc;
    }
  }
  else {
    iVar3 = 0;
  }
  if (-1 < iVar3) {
    FUN_00410c7c(param_1,param_2);
  }
  cVar1 = FUN_00410ca0(param_1,param_2,&local_1c,local_14);
  if (cVar1 == '\0') {
    return 0;
  }
  local_1a = 0;
  local_18 = 0;
  local_16 = 0;
  cVar1 = FUN_00410dc0(param_1,param_2,DAT_0078a8bc);
  if (cVar1 != '\0') {
    cVar1 = FUN_00410ca0(param_1,param_2,&local_1a,local_14);
    if (cVar1 == '\0') {
      return 0;
    }
    cVar1 = FUN_00410dc0(param_1,param_2,DAT_0078a8bc);
    if (cVar1 != '\0') {
      cVar1 = FUN_00410ca0(param_1,param_2,&local_18,local_14);
      if (cVar1 == '\0') {
        return 0;
      }
      cVar1 = FUN_00410dc0(param_1,param_2,DAT_0078a8af);
      if ((cVar1 != '\0') &&
         (cVar1 = FUN_00410ca0(param_1,param_2,&local_16,local_14), cVar1 == '\0')) {
        return 0;
      }
    }
  }
  if (iVar3 < 0) {
    cVar1 = FUN_00410d34(param_1,param_2,DAT_0078a8c0);
    if ((cVar1 == '\0') && (cVar1 = FUN_00410d34(param_1,param_2,&DAT_004117fc), cVar1 == '\0')) {
      cVar1 = FUN_00410d34(param_1,param_2,DAT_0078a8c4);
      if ((cVar1 != '\0') || (cVar1 = FUN_00410d34(param_1,param_2,&DAT_00411808), cVar1 != '\0')) {
        iVar3 = 0xc;
      }
    }
    else {
      iVar3 = 0;
    }
  }
  if (-1 < iVar3) {
    if (local_1c == 0) {
      return 0;
    }
    if (0xc < local_1c) {
      return 0;
    }
    if (local_1c == 0xc) {
      local_1c = 0;
    }
    local_1c = local_1c + (short)iVar3;
  }
  FUN_00410c7c(param_1,param_2);
  uVar2 = FUN_0040fb80(local_1c,CONCAT22(extraout_var_01,local_1a),
                       CONCAT22(extraout_var_00,local_18),param_3,CONCAT22(extraout_var,local_16));
  return uVar2;
}

