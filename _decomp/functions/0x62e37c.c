// rea decompile_all
// name: FUN_0062e37c
// address: 0x62e37c
// body: available
// range: 0x62e37c-0x62e4a1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x62e3a0 (push 0x62e4a2 followed by fs-segment stack chaining); handler 0x62e4a2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0062e37c(int param_1,byte param_2,undefined4 *param_3)

{
  char cVar1;
  bool bVar2;
  undefined1 *puVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_20;
  undefined4 local_1c;
  int local_18;
  uint local_14;
  int local_10;
  undefined4 *local_c;
  byte local_5;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_20 = 0;
  local_1c = 0;
  puStack_34 = &LAB_0062e4a2;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  local_c = param_3;
  local_5 = param_2;
  FUN_004054c4(&local_20,(char)PTR_s_L_00408d2c_0xf_0078580c);
  iVar4 = FUN_004058e0(local_20,param_1);
  if (iVar4 == 0) {
    FUN_00405330(local_c,param_1);
    if (local_5 == 1) {
      FUN_004055e8(local_c,&DAT_0062e4b8,*local_c);
    }
  }
  else {
    local_10 = 1;
    local_14 = 0;
    iVar4 = 1;
    bVar2 = false;
    local_18 = FUN_0040559c(param_1);
    if (0 < local_18) {
      do {
        cVar1 = *(char *)(param_1 + -1 + iVar4);
        if ((cVar1 == '\"') || (cVar1 == '\'')) {
          bVar2 = (bool)(bVar2 ^ 1);
        }
        else if ((*(char *)(param_1 + -1 + iVar4) == (char)PTR_s_L_00408d2c_0xf_0078580c) &&
                (!bVar2)) {
          if (local_5 == local_14) break;
          if (local_14 == 0) {
            FUN_004057fc(param_1,local_10,iVar4 - local_10,&local_1c);
          }
          local_10 = iVar4 + 1;
          local_14 = local_14 + 1;
        }
        iVar4 = iVar4 + 1;
      } while (iVar4 <= local_18);
    }
    if (local_5 == local_14) {
      FUN_004057fc(param_1,local_10,iVar4 - local_10,local_c);
    }
    else {
      FUN_00405330(local_c,local_1c);
    }
  }
  puVar3 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_0062e4a9;
  puStack_34 = (undefined1 *)0x62e4a1;
  FUN_00405300(&local_20,2,puVar3);
  return;
}

