// rea decompile_all
// name: FUN_004a8280
// address: 0x4a8280
// body: available
// range: 0x4a8280-0x4a8543 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4a82d8 (push 0x4a8544 followed by fs-segment stack chaining); handler 0x4a8544 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a8280(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  uint uVar1;
  undefined1 *puVar2;
  int iVar3;
  int extraout_EDX;
  int iVar4;
  undefined1 *puVar5;
  uint *in_FS_OFFSET;
  uint uStack_54;
  undefined1 *puStack_50;
  char *pcStack_4c;
  uint local_3c;
  int local_30;
  undefined1 *local_2c;
  undefined1 local_28 [4];
  int *local_24;
  undefined1 local_20 [8];
  undefined1 local_18 [8];
  char local_10 [8];
  undefined4 local_8;
  
  local_30 = 0;
  pcStack_4c = (char *)0x4a82a3;
  local_8 = param_1;
  FUN_00405e38(local_10,PTR_LAB_004a5d10);
  pcStack_4c = (char *)0x4a82b1;
  FUN_00405e38(local_18,PTR_LAB_004a5d10);
  pcStack_4c = (char *)0x4a82bf;
  FUN_00405e38(local_20,PTR_LAB_004a5d10);
  pcStack_4c = (char *)0x4a82cd;
  FUN_00405e38(local_28,PTR_LAB_004a5d10);
  puStack_50 = &LAB_004a8544;
  uStack_54 = *in_FS_OFFSET;
  *in_FS_OFFSET = (uint)&uStack_54;
  pcStack_4c = local_10 + 0xc;
  FUN_004a7354(param_2,&local_30);
  local_2c = (undefined1 *)**(undefined4 **)(param_3 + 4);
  uVar1 = *(uint *)(*(int *)(param_3 + 4) + 4 + (int)local_2c * 8);
  puVar5 = local_2c;
  if ((uVar1 >> 0x1e == 0) &&
     ((*(uint *)(*(int *)(param_3 + 4) + (int)local_2c * 8) >> 0x1e | uVar1 << 2) == 1)) {
    puVar5 = local_2c + 1;
  }
  FUN_00406a34(&local_24,PTR_DAT_004a5cf0,1,puVar5 + 1);
  *local_24 = (int)puVar5;
  local_24[1] = (int)puVar5 >> 0x1f;
  local_28[0] = 1;
  if (0 < (int)puVar5) {
    iVar4 = 1;
    puVar2 = puVar5;
    do {
      local_24[iVar4 * 2] = 0;
      local_24[iVar4 * 2 + 1] = 0;
      iVar4 = iVar4 + 1;
      puVar2 = puVar2 + -1;
    } while (puVar2 != (undefined1 *)0x0);
  }
  if (((int)puVar5 >> 0x1f == (*(undefined4 **)(param_3 + 4))[1]) &&
     (puVar5 == (undefined1 *)**(undefined4 **)(param_3 + 4))) {
    local_3c = 0x7fffffff;
    iVar4 = 0x1d;
    do {
      local_3c = local_3c >> 1;
      iVar3 = FUN_00406538(*(undefined4 *)(*(int *)(param_3 + 4) + (int)puVar5 * 8),
                           *(undefined4 *)(*(int *)(param_3 + 4) + 4 + (int)puVar5 * 8),iVar4);
      if ((extraout_EDX == 0) && (iVar3 == 1)) {
        local_24[(int)puVar5 * 2] = 1 << ((char)iVar4 + 1U & 0x1f);
        local_24[(int)puVar5 * 2 + 1] = 0;
        break;
      }
      iVar4 = iVar4 + -1;
    } while (iVar4 != -1);
  }
  else {
    local_24[(int)puVar5 * 2] = 1;
    local_24[(int)puVar5 * 2 + 1] = 0;
    local_3c = 0x7fffffff;
  }
  FUN_004a869c(param_3,local_28,local_10);
  if (local_10[0] == '\0') {
    FUN_004a6d6c(local_10,local_20);
  }
  else {
    FUN_004a6d6c(local_28,local_20);
    FUN_004a6df8(local_20,local_10);
  }
  FUN_004a6d68(local_20);
  FUN_004a671c(local_10);
  FUN_004a7a6c(local_28,param_3,param_4);
  FUN_004a7db8(local_8,param_4,param_3,local_10);
  FUN_004a671c(local_28);
  iVar4 = FUN_0040559c(local_30);
  if (0 < iVar4) {
    do {
      if (*(char *)(local_30 + -1 + iVar4) == '1') {
        FUN_004a6f5c(param_4,local_10,local_18);
        FUN_004a671c(param_4);
        FUN_004a80ec(local_18,param_3,local_20,local_3c,0,local_2c,param_4);
        FUN_004a671c(local_18);
      }
      pcStack_4c = (char *)0x4a84ad;
      FUN_004a713c(local_10,local_18);
      pcStack_4c = (char *)0x4a84b5;
      FUN_004a671c(local_10);
      pcStack_4c = local_10;
      puStack_50 = local_2c;
      uStack_54 = 0;
      FUN_004a80ec(local_18,param_3,local_20,local_3c);
      FUN_004a671c(local_18);
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  FUN_004a671c(local_10);
  puVar5 = local_2c;
  FUN_004a80ec(param_4,param_3,local_20,local_3c,0,local_2c,local_18);
  FUN_004a6d6c(local_18,param_4);
  FUN_004a671c(local_18);
  FUN_004a671c(local_20);
  *in_FS_OFFSET = local_3c;
  FUN_004052dc(&local_30,local_3c,puVar5,&LAB_004a854b);
  FUN_00405f54(local_28,PTR_LAB_004a5d10,4);
  return;
}

