// rea decompile_all
// name: FUN_005be740
// address: 0x5be740
// body: available
// range: 0x5be740-0x5be881 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5be764 (push 0x5be882 followed by fs-segment stack chaining); handler 0x5be882 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005be740(int param_1,byte param_2,undefined4 param_3,int param_4)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_1c;
  undefined4 local_18;
  int local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 uStack_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  uStack_8 = (uint)param_2 << 0x18;
  puStack_30 = &LAB_005be882;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  FUN_004052dc(param_3);
  iVar3 = FUN_0040559c(param_1);
  if (iVar3 != 0) {
    uStack_8._0_3_ = CONCAT12(uStack_8._3_1_,(undefined2)uStack_8);
    FUN_005b596c(0,0x20,&local_18);
    FUN_0040565c(&local_c,3);
    FUN_00405374(&local_10,&DAT_005be8a4);
    if ((byte)(*(char *)(param_4 + 0xc) - 1U) < 2) {
      FUN_004055a4(&local_10,&DAT_005be8b0);
    }
    iVar3 = FUN_0040559c(param_1);
    if (0 < iVar3) {
      iVar4 = 1;
      local_14 = iVar3;
      do {
        cVar2 = FUN_0059a498(param_1,iVar4,local_10);
        if (cVar2 == '\0') {
          cVar2 = FUN_0059a498(param_1,iVar4,local_c);
          if (cVar2 != '\0') {
            uStack_8._0_3_ = CONCAT12(1,(undefined2)uStack_8);
          }
        }
        else {
          uStack_8._0_3_ = CONCAT12(1,(undefined2)uStack_8);
          FUN_004055a4(param_3,&DAT_005be8bc);
        }
        FUN_004054c4(&local_1c,*(undefined1 *)(param_1 + -1 + iVar4));
        FUN_004055a4(param_3,local_1c);
        iVar4 = iVar4 + 1;
        local_14 = local_14 + -1;
      } while (local_14 != 0);
    }
    if (uStack_8._2_1_ != '\0') {
      FUN_0040565c(param_3,3);
    }
  }
  puVar1 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_005be889;
  puStack_30 = (undefined1 *)0x5be874;
  FUN_00405300(&local_1c,2,puVar1);
  puStack_30 = (undefined1 *)0x5be881;
  FUN_00405300(&local_10,2);
  return;
}

