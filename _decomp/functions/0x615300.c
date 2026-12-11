// rea decompile_all
// name: FUN_00615300
// address: 0x615300
// body: available
// range: 0x615300-0x6153d1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61536c (push 0x6153d2 followed by fs-segment stack chaining); handler 0x6153d2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00615300(int param_1,undefined4 param_2)

{
  int *piVar1;
  byte bVar2;
  uint uVar3;
  uint uVar4;
  undefined4 uVar5;
  int iVar6;
  int *in_FS_OFFSET;
  int iStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  int local_c;
  undefined1 local_8 [4];
  
  iVar6 = *(int *)(*(int *)(param_1 + 0x20) + 8);
  if (iVar6 < 1) {
    puStack_1c = (undefined1 *)0x61532d;
    bVar2 = FUN_0061ac64(*(undefined4 *)(param_1 + 4));
    iVar6 = 1 << (bVar2 & 0x1f);
  }
  else {
    puStack_1c = (undefined1 *)0x615321;
    bVar2 = FUN_00612ccc(*(int *)(param_1 + 0x20));
  }
  if (*(char *)(*(int *)(param_1 + 4) + 0x45) == '\x01') {
    puStack_1c = (undefined1 *)0x61534d;
    local_c = FUN_0040437c(PTR_PTR_00614c0c,1);
  }
  else {
    puStack_1c = (undefined1 *)0x61535e;
    local_c = FUN_0040437c(PTR_PTR_00615080,1);
  }
  puStack_20 = &LAB_006153d2;
  iStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_24;
  piVar1 = *(int **)(param_1 + 4);
  *(int **)(local_c + 0xc) = piVar1;
  *(undefined4 *)(local_c + 8) = *(undefined4 *)(*piVar1 + 100);
  puStack_1c = local_8 + 4;
  uVar3 = FUN_006158e0(param_1,3);
  uVar3 = uVar3 & 0xffff;
  uVar4 = FUN_006158e0(param_1,4);
  uVar4 = uVar4 & 0xffff;
  uVar5 = FUN_006164a8(param_1);
  FUN_00614a5c(local_c,param_2,bVar2,iVar6,*(undefined4 *)(param_1 + 0x18),uVar5,uVar4,uVar3);
  *in_FS_OFFSET = iVar6;
  FUN_004043ac(local_c,iVar6,uVar5,&LAB_006153d9);
  return;
}

