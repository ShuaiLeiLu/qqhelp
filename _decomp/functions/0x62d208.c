// rea decompile_all
// name: FUN_0062d208
// address: 0x62d208
// body: available
// range: 0x62d208-0x62d3df inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x62d231 (push 0x62d3e0 followed by fs-segment stack chaining); handler 0x62d3e0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0062d208(undefined4 param_1,char param_2,undefined4 param_3,undefined4 *param_4,int param_5
                 )

{
  undefined1 *puVar1;
  int iVar2;
  undefined2 extraout_var;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_130;
  undefined1 *puStack_12c;
  undefined1 *puStack_128;
  undefined4 local_118;
  undefined4 local_114;
  char acStack_10f [257];
  char local_e;
  undefined1 local_d;
  int local_c;
  undefined4 local_8;
  
  puStack_128 = acStack_10f + 0x10b;
  local_118 = 0;
  local_114 = 0;
  puStack_12c = &LAB_0062d3e0;
  uStack_130 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_130;
  local_c = 0;
  local_e = *PTR_DAT_0078765c;
  local_d = *PTR_DAT_00787460;
  FUN_00405330(param_4,param_1);
  local_8 = (char *)FUN_0040579c(*param_4);
  iVar3 = -1;
  if (param_2 == '\x03') {
    FUN_004054c4(&local_114,local_e);
    iVar2 = FUN_004058e0(local_114,*param_4);
    if (iVar2 < 1) {
      iVar2 = FUN_0040559c(*param_4);
    }
    else {
      iVar2 = iVar2 + -1;
    }
  }
  else {
    iVar2 = 0;
  }
  if (*local_8 == '-') {
    FUN_0062d190(acStack_10f + 1,0xff,0x2d,&local_c);
    local_8 = local_8 + 1;
    if (0 < iVar2) {
      iVar2 = iVar2 + -1;
    }
  }
  while (*local_8 != '\0') {
    FUN_0062d190(acStack_10f + 1,0xff,*local_8,&local_c);
    if (*local_8 == local_e) {
      iVar3 = 0;
    }
    else if (-1 < iVar3) {
      iVar3 = iVar3 + 1;
    }
    local_8 = local_8 + 1;
    if (3 < iVar2) {
      iVar2 = iVar2 + -1;
      if (iVar2 % 3 == 0) {
        FUN_0062d190(acStack_10f + 1,0xff,local_d,&local_c);
      }
    }
  }
  if (iVar3 == -1) {
    if (0 < param_5) {
      FUN_0062d190(acStack_10f + 1,0xff,local_e,&local_c);
    }
    iVar3 = 0;
  }
  for (; iVar3 < param_5; iVar3 = iVar3 + 1) {
    FUN_0062d190(acStack_10f + 1,0xff,0x30,&local_c);
  }
  if (acStack_10f[local_c] == local_e) {
    local_c = local_c + -1;
  }
  acStack_10f[local_c + 1] = '\0';
  FUN_004053cc(param_4,acStack_10f + 1,local_c);
  FUN_0062a5e8(*param_4,CONCAT22(extraout_var,(undefined2)param_5),&local_118);
  FUN_00405330(param_4,local_118);
  puVar1 = puStack_128;
  *in_FS_OFFSET = uStack_130;
  puStack_128 = &LAB_0062d3e7;
  puStack_12c = (undefined1 *)0x62d3df;
  FUN_00405300(&local_118,2,puVar1);
  return;
}

