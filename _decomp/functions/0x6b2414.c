// rea decompile_all
// name: FUN_006b2414
// address: 0x6b2414
// body: available
// range: 0x6b2414-0x6b2502 inclusive
// range: 0x6b250d-0x6b2545 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b2446 (push 0x6b2546 followed by fs-segment stack chaining); handler 0x6b2546 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b2465 (push 0x6b2503 followed by fs-segment stack chaining); handler 0x6b2503 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006b2414(int param_1)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar2;
  undefined4 uStack_78;
  undefined1 *puStack_74;
  undefined1 *puStack_70;
  undefined4 uStack_6c;
  undefined1 *puStack_68;
  undefined1 *puStack_64;
  undefined4 local_54;
  undefined4 local_50;
  undefined1 local_4c [8];
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  int *local_10;
  undefined4 local_c;
  undefined1 local_5;
  
  local_54 = 0;
  local_50 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_64 = (undefined1 *)0x6b243b;
  FUN_00405e38(local_4c,PTR_DAT_006cc510);
  puStack_68 = &LAB_006b2546;
  uStack_6c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_6c;
  local_5 = 0;
  puStack_64 = local_4c + 0x48;
  if (*(char *)(param_1 + 0x144) == '\0') {
    uVar2 = 1;
    puStack_74 = &LAB_006b2503;
    uStack_78 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_78;
    puStack_70 = local_4c + 0x48;
    puStack_64 = local_4c + 0x48;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_TreeLevelUp_006b25a4,
                 s_http___mc_qzone_qq_com_cgi_bin_c_006b2560);
    local_44 = 0;
    local_40 = 0;
    local_3c = 0;
    local_38 = 0;
    FUN_0069a0c4(param_1,0x25,local_4c,&local_c,1);
    FUN_00405b74(&local_50,local_c);
    FUN_005e5b04(local_50,&local_10);
    (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_006b25b4,&local_54);
    FUN_00405cb0(local_54,&DAT_006b25c4);
    if ((bool)uVar2) {
      local_5 = 1;
      FUN_006e23a0(PTR_DAT_006cc7a8,&DAT_006b25d0,0xff);
    }
    *in_FS_OFFSET = uStack_78;
  }
  puVar1 = puStack_64;
  *in_FS_OFFSET = uStack_6c;
  puStack_64 = &LAB_006b254d;
  puStack_68 = (undefined1 *)0x6b2527;
  FUN_00405a00(&local_54,2,puVar1);
  puStack_68 = (undefined1 *)0x6b2535;
  FUN_00405f08(local_4c,PTR_DAT_006cc510);
  puStack_68 = (undefined1 *)0x6b253d;
  FUN_00407300(&local_10);
  puStack_68 = (undefined1 *)0x6b2545;
  FUN_004052dc(&local_c);
  return;
}

