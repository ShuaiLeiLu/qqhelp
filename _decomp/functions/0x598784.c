// rea decompile_all
// name: FUN_00598784
// address: 0x598784
// body: available
// range: 0x598784-0x5989d2 inclusive
// range: 0x5989da-0x598a04 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5987ad (push 0x598a05 followed by fs-segment stack chaining); handler 0x598a05 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5987c3 (push 0x5989d3 followed by fs-segment stack chaining); handler 0x5989d3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x005987e8) */
/* WARNING: Removing unreachable block (ram,0x005987f9) */
/* WARNING: Removing unreachable block (ram,0x00598803) */
/* WARNING: Removing unreachable block (ram,0x0059880d) */
/* WARNING: Removing unreachable block (ram,0x0059880a) */
/* WARNING: Removing unreachable block (ram,0x00598819) */
/* WARNING: Removing unreachable block (ram,0x0059882a) */
/* WARNING: Removing unreachable block (ram,0x00598842) */
/* WARNING: Removing unreachable block (ram,0x00598865) */
/* WARNING: Removing unreachable block (ram,0x00598848) */
/* WARNING: Removing unreachable block (ram,0x0059887b) */
/* WARNING: Removing unreachable block (ram,0x00598893) */
/* WARNING: Removing unreachable block (ram,0x005988a3) */
/* WARNING: Removing unreachable block (ram,0x005988dc) */
/* WARNING: Removing unreachable block (ram,0x005988a9) */

void FUN_00598784(undefined4 param_1,int *param_2,undefined4 param_3,char param_4,undefined4 param_5
                 )

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined1 **local_34;
  undefined4 local_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined1 *local_1c;
  
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  iVar4 = 7;
  do {
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  LOCK();
  UNLOCK();
  local_20 = &LAB_00598a05;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_28 = (undefined1 *)0x5987b8;
  FUN_0042a12c(param_2);
  local_2c = &LAB_005989d3;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  local_34 = (undefined1 **)0x5987ce;
  local_28 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*param_2 + 0x44))();
  local_34 = (undefined1 **)0x5987d6;
  iVar2 = FUN_0040559c(param_5);
  iVar4 = 1;
  local_34 = (undefined1 **)0x598915;
  iVar3 = FUN_004058e0(param_5,param_1);
  while (0 < iVar3) {
    local_34 = &local_1c;
    local_38 = 0x59892d;
    FUN_004057fc(param_1,iVar4,iVar3 - iVar4);
    if (local_1c != (undefined1 *)0x0) {
      if (param_4 == '\0') {
        local_34 = (undefined1 **)0x598953;
        (**(code **)(*param_2 + 0x38))(param_2,local_1c);
      }
      else {
        local_34 = (undefined1 **)0x598946;
        (**(code **)(*param_2 + 0x3c))(param_2,local_1c,iVar4);
      }
    }
    iVar4 = iVar2 + iVar3;
    local_34 = (undefined1 **)0x598965;
    iVar3 = FUN_005986c4(param_5,param_1,iVar4);
  }
  local_34 = (undefined1 **)0x598973;
  iVar3 = FUN_0040559c(param_1);
  if (iVar4 <= iVar3) {
    if (param_4 == '\0') {
      local_34 = (undefined1 **)&local_40;
      local_38 = 0x5989b2;
      FUN_004057fc(param_1,iVar4,0x7fffffff);
      local_34 = (undefined1 **)0x5989bd;
      (**(code **)(*param_2 + 0x38))(param_2,local_40);
    }
    else {
      local_34 = (undefined1 **)&local_3c;
      local_38 = 0x598990;
      FUN_004057fc(param_1,iVar4,0x7fffffff);
      local_34 = (undefined1 **)0x59899d;
      (**(code **)(*param_2 + 0x3c))(param_2,local_3c,iVar4);
    }
  }
  puVar1 = local_28;
  *in_FS_OFFSET = local_30;
  local_28 = (undefined1 *)0x5989da;
  local_2c = (undefined1 *)0x5989d2;
  FUN_0042a1e8(param_2,local_30,puVar1);
  return;
}

