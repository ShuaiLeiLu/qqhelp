// rea decompile_all
// name: FUN_00597934
// address: 0x597934
// body: available
// range: 0x597934-0x5979fc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x597952 (push 0x5979fd followed by fs-segment stack chaining); handler 0x5979fd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00597934(undefined4 *param_1,undefined4 param_2,byte param_3,undefined4 param_4)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  bool bVar4;
  undefined4 uVar5;
  undefined4 *puVar6;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 uStack_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  local_10 = 0;
  uStack_8 = (uint)param_3 << 0x18;
  bVar4 = true;
  puStack_24 = &LAB_005979fd;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  FUN_004056e8(param_2,&DAT_00597a18);
  if (bVar4) {
    iVar2 = FUN_004058e0(param_2,*param_1);
  }
  else {
    FUN_0040c810(*param_1,&local_c);
    uVar5 = local_c;
    FUN_0040c810(param_2,&local_10);
    iVar2 = (*DAT_0077f43c)(local_10,uVar5);
  }
  if (iVar2 == 0) {
    FUN_00405330(param_4,*param_1);
    if (uStack_8._3_1_ != '\0') {
      FUN_004052dc(param_1);
    }
  }
  else {
    FUN_004057fc(*param_1,1,iVar2 + -1,param_4);
    if (uStack_8._3_1_ != '\0') {
      puVar6 = param_1;
      iVar3 = FUN_0040559c(param_2);
      FUN_004057fc(*param_1,iVar3 + iVar2,0x7fffffff,puVar6);
    }
  }
  puVar1 = puStack_20;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_00597a04;
  puStack_24 = (undefined1 *)0x5979fc;
  FUN_00405300(&local_10,2,puVar1);
  return;
}

