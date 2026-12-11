// rea decompile_all
// name: FUN_0046e3e8
// address: 0x46e3e8
// body: available
// range: 0x46e3e8-0x46e4bc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x46e406 (push 0x46e4bd followed by fs-segment stack chaining); handler 0x46e4bd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0046e3e8(HMENU param_1,ushort param_2,int param_3,undefined1 param_4,int param_5)

{
  undefined1 *puVar1;
  HMENU pHVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar5;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 uStack_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  uStack_8 = (uint)param_2 << 0x10;
  puStack_24 = &LAB_0046e4bd;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  if ((uStack_8 & 0x100000) == 0) {
    iVar3 = FUN_0046dba0(*(undefined4 *)(param_5 + -4),param_1,1);
    if ((iVar3 != 0) && (iVar4 = FUN_0046c608(iVar3), param_3 < iVar4)) {
      iVar3 = FUN_0046c618(iVar3,param_3);
    }
  }
  else {
    puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
    pHVar2 = GetSubMenu(param_1,param_3);
    iVar3 = FUN_0046dba0(*(undefined4 *)(param_5 + -4),pHVar2,1);
  }
  if ((iVar3 != 0) && (*(int *)(iVar3 + 0x30) != 0)) {
    FUN_004054c4(&local_c,param_4);
    uVar5 = local_c;
    FUN_004054c4(&local_10,
                 CONCAT31((int3)((uint)*(undefined1 **)(iVar3 + 0x30) >> 8),
                          **(undefined1 **)(iVar3 + 0x30)));
    iVar4 = FUN_0040ca18(local_10,uVar5);
    if (iVar4 == 0) {
      FUN_0046f380(*(undefined4 *)(iVar3 + 0x30),&local_14);
    }
  }
  puVar1 = puStack_20;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_0046e4c4;
  puStack_24 = (undefined1 *)0x46e4bc;
  FUN_00405300(&local_14,3,puVar1);
  return;
}

