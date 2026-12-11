// rea decompile_all
// name: FUN_004ad070
// address: 0x4ad070
// body: available
// range: 0x4ad070-0x4ad21f inclusive
// range: 0x4ad227-0x4ad259 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4ad0b3 (push 0x4ad25a followed by fs-segment stack chaining); handler 0x4ad25a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4ad107 (push 0x4ad220 followed by fs-segment stack chaining); handler 0x4ad220 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004ad070(undefined4 param_1)

{
  undefined1 *puVar1;
  undefined4 *puVar2;
  int iVar3;
  int *in_FS_OFFSET;
  byte bVar4;
  undefined4 uVar5;
  int iStack_1078;
  undefined1 *puStack_1074;
  undefined1 *puStack_1070;
  undefined1 *puStack_106c;
  undefined4 *puStack_1068;
  undefined4 *puStack_1064;
  undefined4 *puStack_1060;
  undefined4 *puStack_105c;
  int iStack_1058;
  undefined1 *puStack_1054;
  undefined1 *puStack_1050;
  undefined4 local_104c;
  undefined4 local_1048;
  undefined1 local_1044 [64];
  undefined4 uStack_1004;
  char *local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined1 local_32 [2];
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  int local_18;
  int local_14;
  int local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_104c = 0;
  local_1048 = 0;
  local_1c = 0;
  local_20 = 0;
  local_24 = 0;
  local_28 = 0;
  local_2c = 0;
  local_30 = 0;
  puStack_1050 = (undefined1 *)0x4ad0a8;
  uStack_1004 = param_1;
  local_8 = param_1;
  FUN_0040578c(param_1);
  puStack_1054 = &LAB_004ad25a;
  iStack_1058 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_1058;
  local_c = 0;
  puStack_105c = &local_24;
  puStack_1060 = &local_28;
  puStack_1064 = &local_2c;
  puStack_1068 = &local_30;
  puStack_106c = local_32;
  puStack_1070 = (undefined1 *)0x4ad0dd;
  puStack_1050 = local_32 + 0x2e;
  FUN_0047fc28(local_8,&local_1c,&local_20);
  puStack_1070 = (undefined1 *)0x0;
  puStack_1074 = (undefined1 *)0x0;
  iStack_1078 = 0;
  local_10 = InternetOpenA();
  puVar2 = puStack_1064;
  if (local_10 == 0) {
    *in_FS_OFFSET = (int)puStack_106c;
    puStack_1064 = (undefined4 *)&LAB_004ad261;
    puStack_1068 = (undefined4 *)0x4ad244;
    FUN_00405300(&local_104c,2,puVar2);
    puStack_1068 = (undefined4 *)0x4ad251;
    FUN_00405300(&local_30,6);
    puStack_1068 = (undefined4 *)0x4ad259;
    FUN_004052dc(&local_8);
    return;
  }
  puStack_1074 = &LAB_004ad220;
  iStack_1078 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_1078;
  puStack_1070 = local_32 + 0x2e;
  FUN_0040579c(local_2c);
  FUN_0040579c(local_28);
  FUN_0040579c(local_20);
  local_14 = InternetConnectA();
  local_44 = s_text_html______004ad2a8;
  local_40 = 0;
  bVar4 = local_14 == 0;
  if (!(bool)bVar4) {
    uVar5 = 0;
    FUN_004056e8(local_1c,s_https_004ad2c0);
    FUN_004055e8(&local_1048,local_24,local_30,0,0,&local_44,
                 *(undefined4 *)(&DAT_00777ad0 + (bVar4 & 0x7f) * 4),uVar5);
    FUN_0040579c(local_1048);
    local_18 = HttpOpenRequestA();
  }
  if (local_18 != 0) {
    HttpSendRequestA();
    local_3c = 0;
    local_38 = 0x1000;
    iVar3 = HttpQueryInfoA();
    if (iVar3 != 0) {
      FUN_0040554c(&local_104c,local_1044,0x1000);
      local_c = FUN_0040d250(local_104c,0);
    }
  }
  puVar1 = puStack_1070;
  iVar3 = iStack_1078;
  *in_FS_OFFSET = iStack_1078;
  puStack_1070 = (undefined1 *)0x4ad227;
  puStack_1074 = (undefined1 *)local_10;
  iStack_1078 = 0x4ad21f;
  InternetCloseHandle(local_10,iVar3,puVar1);
  return;
}

