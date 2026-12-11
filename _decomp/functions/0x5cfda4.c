// rea decompile_all
// name: FUN_005cfda4
// address: 0x5cfda4
// body: available
// range: 0x5cfda4-0x5cfe89 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5cfdca (push 0x5cfe8a followed by fs-segment stack chaining); handler 0x5cfe8a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005cfda4(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 unaff_ESI;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  undefined4 uStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined1 local_88 [12];
  code *local_7c;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_98 = local_88 + 0x84;
  local_10 = 0;
  local_c = 0;
  puStack_9c = &LAB_005cfe8a;
  uStack_a0 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_a0;
  local_8 = param_3;
  FUN_005cff20(param_1);
  cVar1 = *(char *)(param_1 + 0x10);
  if (cVar1 == '\0') {
    unaff_ESI = 1;
  }
  else if (cVar1 == '\x01') {
    unaff_ESI = 2;
  }
  else if (cVar1 == '\x02') {
    unaff_ESI = 3;
  }
  else {
    FUN_004077e0(PTR_PTR_0078744c,&local_c);
    FUN_004124e0(PTR_DAT_005ce9bc,1,local_c);
    FUN_00404c50();
  }
  iVar8 = param_1 + 0x18;
  iVar7 = param_1 + 8;
  uVar6 = 0;
  uVar5 = 0;
  uVar4 = local_8;
  FUN_005cfb2c(*(undefined4 *)(param_1 + 4),&local_10);
  uVar2 = FUN_0040579c(local_10);
  FUN_005cf7c0(DAT_00781d9c,local_88);
  uVar3 = (*local_7c)();
  FUN_005cf7e0(*DAT_00781d9c,uVar3,s_AcquireCredentialsHandleA_005cfea4,param_2,uVar2,unaff_ESI,
               uVar4,param_4,uVar5,uVar6,iVar7,iVar8);
  *(undefined1 *)(param_1 + 0x11) = 1;
  *in_FS_OFFSET = param_2;
  FUN_00405300(&local_10,2,unaff_ESI,&LAB_005cfe91);
  return;
}

