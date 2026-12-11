// rea decompile_all
// name: FUN_006dcf90
// address: 0x6dcf90
// body: available
// range: 0x6dcf90-0x6dd0e7 inclusive
// range: 0x6dd103-0x6dd147 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6dcfbe (push 0x6dd148 followed by fs-segment stack chaining); handler 0x6dd148 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6dcfcc (push 0x6dd0f9 followed by fs-segment stack chaining); handler 0x6dd0f9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6dcffc (push 0x6dd0e8 followed by fs-segment stack chaining); handler 0x6dd0e8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x006dd050) */

void FUN_006dcf90(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 unaff_EBX;
  int *unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined2 uVar2;
  undefined2 uStack_56;
  char *pcVar3;
  char *pcVar4;
  undefined4 uVar5;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *local_30;
  undefined1 *puStack_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar1 = 4;
  do {
    local_c = 0;
    iVar1 = iVar1 + -1;
  } while (iVar1 != 0);
  LOCK();
  UNLOCK();
  local_20 = (undefined1 *)0x6dcfb3;
  local_8 = param_2;
  FUN_0040578c(param_2);
  local_24 = &LAB_006dd148;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_30 = &LAB_006dd0f9;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  if (local_8 == 0) {
    *in_FS_OFFSET = uStack_34;
    *in_FS_OFFSET = local_28;
    local_20 = &LAB_006dd14f;
    local_24 = (undefined1 *)0x6dd11d;
    puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_00405300(&local_28,2,(int)register0x00000010 + -4);
    local_24 = (undefined1 *)0x6dd12a;
    FUN_00405a00(&local_20,2);
    local_24 = (undefined1 *)0x6dd132;
    FUN_00407300((int)register0x00000010 + -0x18);
    local_24 = (undefined1 *)0x6dd13f;
    FUN_00405300((int)register0x00000010 + -0x14,2);
    local_24 = (undefined1 *)0x6dd147;
    FUN_004052dc(&local_8);
    return;
  }
  puStack_38 = (undefined1 *)0x6dcfee;
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = FUN_0040437c(PTR_PTR_00426744,1);
  puStack_3c = &LAB_006dd0e8;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  if (DAT_0078dad0 == '\0') {
    puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_00433a84(DAT_0078da30,&local_10);
  }
  else {
    puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_00433a84(DAT_0078da34,&local_10);
  }
  FUN_005e5b04(&DAT_006dd15c,(int)register0x00000010 + -0x18);
  FUN_00405b74((int)register0x00000010 + -0x1c,local_8);
  (**(code **)(*unaff_ESI + 0x50))(unaff_ESI,&DAT_006dd168,unaff_EDI);
  (**(code **)(*unaff_ESI + 0x8c))(unaff_ESI,&local_20);
  FUN_00405564((int)register0x00000010 + -0x14,local_20);
  FUN_0042afa4(local_c,&DAT_006dd17c,unaff_EBX);
  uVar5 = 0;
  pcVar4 = s_http____006dd188;
  pcVar3 = s__tsnpc_php_r__006dd198;
  FUN_00403ae8();
  FUN_0040f778(&local_28);
  uVar2 = (undefined2)local_28;
  uStack_56 = (undefined2)((uint)local_28 >> 0x10);
  FUN_0040565c(&local_24,4);
  FUN_006cd3e4(PTR_DAT_006cc700,local_24,local_c,uVar2,pcVar3,local_10,pcVar4,param_4,uVar5);
  *in_FS_OFFSET = CONCAT22(uStack_56,uVar2);
  FUN_004043ac(local_c,CONCAT22(uStack_56,uVar2),local_10,&DAT_006dd0ef);
  return;
}

