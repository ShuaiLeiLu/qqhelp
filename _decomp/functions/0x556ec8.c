// rea decompile_all
// name: FUN_00556ec8
// address: 0x556ec8
// body: available
// range: 0x556ec8-0x557004 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x556ef1 (push 0x557005 followed by fs-segment stack chaining); handler 0x557005 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00556ec8(undefined4 param_1,int param_2,undefined4 param_3,undefined4 *param_4,uint param_5
                 ,int param_6)

{
  undefined1 *puVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  int local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  local_28 = 0;
  local_24 = 0;
  local_10 = 0;
  puStack_3c = &LAB_00557005;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  local_8 = param_3;
  FUN_00405330(param_4,param_2);
  if (param_2 != 0) {
    local_20 = 0;
    local_1c = 0;
    local_14 = 0;
    local_18 = local_8;
    uVar2 = param_5 | 0x400;
    uVar3 = FUN_0040579c(param_2);
    FUN_004054d4(&local_24,uVar3);
    FUN_00510dcc(param_1,local_24,&local_20,uVar2);
    if (param_6 < local_14) {
      local_c = FUN_0040559c(param_2);
      FUN_00405330(param_4,param_2);
      iVar4 = local_c;
      if (0 < local_c) {
        do {
          FUN_0040583c(param_4,iVar4,1);
          FUN_004055e8(&local_10,*param_4,PTR_DAT_0077aef8);
          local_18 = local_8;
          local_14 = 0;
          uVar2 = param_5 | 0x400;
          uVar3 = FUN_0040579c(local_10);
          FUN_004054d4(&local_28,uVar3);
          FUN_00510dcc(param_1,local_28,&local_20,uVar2);
          if (local_14 <= param_6) {
            FUN_004055a4(param_4,PTR_DAT_0077aef8);
            goto LAB_00556fe2;
          }
          iVar4 = iVar4 + -1;
        } while (iVar4 != 0);
      }
      FUN_00405330(param_4,PTR_DAT_0077aef8);
    }
  }
LAB_00556fe2:
  puVar1 = puStack_38;
  *in_FS_OFFSET = uStack_40;
  puStack_38 = &LAB_0055700c;
  puStack_3c = (undefined1 *)0x556ffc;
  FUN_00405300(&local_28,2,puVar1);
  puStack_3c = (undefined1 *)0x557004;
  FUN_004052dc(&local_10);
  return;
}

