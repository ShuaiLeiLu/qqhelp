// rea decompile_all
// name: FUN_006fff40
// address: 0x6fff40
// body: available
// range: 0x6fff40-0x70005c inclusive
// range: 0x700067-0x7000aa inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6fff76 (push 0x7000ab followed by fs-segment stack chaining); handler 0x7000ab lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6fff84 (push 0x70005d followed by fs-segment stack chaining); handler 0x70005d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006fff40(undefined4 param_1,int param_2,int param_3)

{
  undefined1 *puVar1;
  char cVar2;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_90;
  undefined *puStack_8c;
  undefined1 *puStack_88;
  undefined4 uStack_84;
  undefined1 *puStack_80;
  undefined1 *puStack_7c;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [32];
  int local_44;
  int local_40;
  int local_2c;
  int local_28;
  int local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_6c = 0;
  local_68 = 0;
  local_8 = 0;
  local_c = 0;
  puStack_7c = (undefined1 *)0x6fff6b;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_80 = &LAB_007000ab;
  uStack_84 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_84;
  puStack_8c = &DAT_0070005d;
  uStack_90 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_90;
  puStack_88 = local_64 + 0x60;
  puStack_7c = local_64 + 0x60;
  cVar2 = FUN_006c29c4(*(undefined4 *)PTR_DAT_00787630,param_2);
  if (cVar2 == '\0') {
    local_40 = param_2 >> 0x1f;
    local_28 = param_3 >> 0x1f;
    local_44 = param_2;
    local_2c = param_3;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_SaleSeed_00700128,
                 s_http___farm__s_qq_com_cgi_bin_cg_007000ec);
    FUN_006ebda4(param_1,CONCAT22(extraout_var,0x1e),local_64,&local_8,1);
    FUN_00405b74(&local_6c,local_8);
    FUN_005e5b04(local_6c,&local_c);
    FUN_006d2aac(PTR_DAT_006cc754,CONCAT22(extraout_var_00,0x1e),local_64,local_c);
    puVar1 = puStack_88;
    *in_FS_OFFSET = uStack_90;
    puStack_88 = (undefined1 *)0x70006f;
    FUN_00407300(&local_c,uStack_90,puVar1);
  }
  else {
    local_10 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,param_2);
    if (local_10 != 0) {
      FUN_0040565c(&local_68,3);
      FUN_006d28f8(PTR_DAT_006cc754,local_68,0xff);
    }
    *in_FS_OFFSET = uStack_90;
  }
  puVar1 = puStack_7c;
  *in_FS_OFFSET = uStack_84;
  puStack_7c = &LAB_007000b2;
  puStack_80 = (undefined1 *)0x700084;
  FUN_004059e8(&local_6c,uStack_84,puVar1);
  puStack_80 = (undefined1 *)0x70008c;
  FUN_004052dc(&local_68);
  puStack_80 = (undefined1 *)0x70009a;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_80 = (undefined1 *)0x7000a2;
  FUN_00407300(&local_c);
  puStack_80 = (undefined1 *)0x7000aa;
  FUN_004052dc(&local_8);
  return;
}

