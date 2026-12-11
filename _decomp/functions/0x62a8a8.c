// rea decompile_all
// name: FUN_0062a8a8
// address: 0x62a8a8
// body: available
// range: 0x62a8a8-0x62aa3f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x62a8e8 (push 0x62aa40 followed by fs-segment stack chaining); handler 0x62aa40 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0062a8a8(undefined4 param_1,undefined4 param_2,undefined4 param_3,int *param_4,int *param_5
                 ,int *param_6,int param_7,int param_8,undefined4 *param_9)

{
  undefined1 *puVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  undefined4 unaff_EBX;
  undefined4 uVar5;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  int *in_FS_OFFSET;
  undefined1 **ppuVar6;
  undefined1 *in_stack_ffffffd0;
  undefined1 *local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined1 auStack_e [2];
  undefined4 local_c;
  undefined4 local_8;
  
  iVar4 = 4;
  do {
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  LOCK();
  UNLOCK();
  local_20 = (undefined1 *)0x62a8d5;
  local_c = param_2;
  local_8 = param_1;
  FUN_0040578c(param_1);
  local_20 = (undefined1 *)0x62a8dd;
  FUN_0040578c(local_c);
  local_24 = &LAB_0062aa40;
  local_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_28;
  uVar5 = CONCAT31((int3)((uint)PTR_DAT_0078765c >> 8),*PTR_DAT_0078765c);
  *param_4 = 0;
  local_20 = auStack_e + 10;
  iVar4 = FUN_0062a7f4(local_8,local_c);
  if (iVar4 < 2) {
    FUN_00405330(param_9,local_8);
    FUN_00405330(0,local_c);
    *param_6 = param_7;
    *param_5 = param_8;
  }
  else {
    FUN_00405330(0,local_8);
    FUN_00405330(param_9,local_c);
    *param_6 = param_8;
    *param_5 = param_7;
  }
  FUN_004054c4(auStack_e + -6,uVar5);
  iVar4 = FUN_004058e0(unaff_EBX,uRam00000000);
  FUN_004054c4(auStack_e + -10,uVar5);
  iVar2 = FUN_004058e0(unaff_ESI,*param_9);
  if ((iVar4 == 0) && (iVar2 == 0)) {
    *param_4 = -0xff;
  }
  else {
    if (0 < iVar4) {
      uVar3 = (uint)DAT_0062aa50;
      in_stack_ffffffd0 = auStack_e + -0xe;
      FUN_004054c4(&local_20,uVar5);
      FUN_00413aa4(uRam00000000,local_20,0,in_stack_ffffffd0,uVar3);
      FUN_00405330(0,unaff_EDI);
      *param_4 = *param_6 - iVar4;
      *param_6 = *param_6 + -1;
    }
    if (0 < iVar2) {
      uVar3 = (uint)DAT_0062aa50;
      ppuVar6 = &local_24;
      FUN_004054c4(&local_28,uVar5);
      FUN_00413aa4(*param_9,local_28,0,ppuVar6,uVar3);
      FUN_00405330(param_9,local_24);
      *param_4 = *param_4 + (*param_5 - iVar2);
      *param_5 = *param_5 + -1;
    }
  }
  puVar1 = local_28;
  *in_FS_OFFSET = (int)in_stack_ffffffd0;
  local_28 = &LAB_0062aa47;
  FUN_00405300(&local_28,6,puVar1);
  FUN_00405300(&local_c,2);
  return;
}

