// rea decompile_all
// name: FUN_00705280
// address: 0x705280
// body: available
// range: 0x705280-0x705469 inclusive
// range: 0x705474-0x7054af inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7052b2 (push 0x7054b0 followed by fs-segment stack chaining); handler 0x7054b0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7052c0 (push 0x70546a followed by fs-segment stack chaining); handler 0x70546a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00705280(int param_1,char param_2)

{
  undefined1 *puVar1;
  char cVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  int extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_8c;
  undefined1 *puStack_88;
  undefined1 *puStack_84;
  undefined4 local_80;
  undefined1 *puStack_7c;
  undefined1 *puStack_78;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_3c;
  undefined4 local_38;
  int local_2c;
  int local_28;
  int local_14;
  int *local_10;
  undefined4 local_c;
  char local_5;
  
  local_68 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_78 = (undefined1 *)0x7052a7;
  local_5 = param_2;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_7c = &LAB_007054b0;
  local_80 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_80;
  puStack_88 = &LAB_0070546a;
  uStack_8c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_8c;
  cVar3 = *PTR_DAT_0078685c;
  if (cVar3 != '\0') {
    local_3c = 0;
    local_38 = 0;
  }
  puStack_84 = local_64 + 0x60;
  puStack_78 = local_64 + 0x60;
  cVar2 = FUN_00724158(param_1);
  if (cVar2 != '\0') {
    local_3c = 1;
    local_38 = 0;
  }
  if (cVar2 != '\0' || cVar3 != '\0') {
    if ((local_5 == '\0') &&
       (cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoYearTool_007054c4),
       cVar3 == '\0')) {
      *in_FS_OFFSET = uStack_8c;
    }
    else {
      local_14 = 0;
      iVar4 = FUN_00406858(*(undefined4 *)(param_1 + 0x638));
      if (-1 < iVar4 + -1) {
        iVar5 = 0;
        do {
          if (**(int **)(*(int *)(param_1 + 0x638) + iVar5 * 8) == 1) {
            local_14 = local_14 + *(int *)(*(int *)(param_1 + 0x638) + 4 + iVar5 * 8);
          }
          iVar5 = iVar5 + 1;
          iVar4 = iVar4 + -1;
        } while (iVar4 != 0);
      }
      local_14 = 99999 - local_14;
      FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_GetYTool_00705524,
                   s_https___farm_qzone_qq_com_cgi_bi_007054e8);
      local_5c = 0;
      local_58 = 0;
      local_54 = 0;
      local_50 = 0;
      local_2c = local_14;
      if (1000 < local_14) {
        iVar4 = local_14 / 1000;
        local_2c = 1000;
        local_28 = 0;
        if (-1 < iVar4 + -1) {
          do {
            FUN_006ebda4(param_1,0xe,local_64,&local_c,1);
            iVar4 = iVar4 + -1;
          } while (iVar4 != 0);
        }
        local_2c = local_14 % 1000;
      }
      local_28 = local_2c >> 0x1f;
      FUN_006ebda4(param_1,CONCAT22((short)(local_2c >> 0x1f),0xe),local_64,&local_c,1);
      FUN_00405b74(&local_68,local_c);
      FUN_005e5b04(local_68,&local_10);
      iVar4 = (**(code **)(*local_10 + 0x34))(local_10,u_code_00705534);
      if ((extraout_EDX == 0) && (iVar4 == 1)) {
        FUN_006d28f8(PTR_DAT_006cc754,&DAT_00705548,0xff);
      }
      puVar1 = puStack_84;
      *in_FS_OFFSET = uStack_8c;
      puStack_84 = (undefined1 *)0x70547c;
      FUN_00407300(&local_10,uStack_8c,puVar1);
    }
  }
  else {
    *in_FS_OFFSET = uStack_8c;
  }
  puVar1 = puStack_78;
  *in_FS_OFFSET = local_80;
  puStack_78 = &LAB_007054b7;
  puStack_7c = (undefined1 *)0x705491;
  FUN_004059e8(&local_68,local_80,puVar1);
  puStack_7c = (undefined1 *)0x70549f;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_7c = (undefined1 *)0x7054a7;
  FUN_00407300(&local_10);
  puStack_7c = (undefined1 *)0x7054af;
  FUN_004052dc(&local_c);
  return;
}

