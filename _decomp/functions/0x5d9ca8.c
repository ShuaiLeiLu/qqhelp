// rea decompile_all
// name: FUN_005d9ca8
// address: 0x5d9ca8
// body: available
// range: 0x5d9ca8-0x5d9ddb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5d9cca (push 0x5d9ddc followed by fs-segment stack chaining); handler 0x5d9ddc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005d9ca8(undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  undefined4 uVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_11c;
  undefined1 *puStack_118;
  undefined1 *puStack_114;
  undefined1 local_10c [24];
  undefined1 local_f4 [193];
  undefined1 local_33 [7];
  undefined1 auStack_2c [7];
  undefined1 local_25 [16];
  undefined1 local_15 [5];
  undefined4 local_10;
  undefined4 *local_c;
  undefined4 local_8;
  
  puStack_114 = local_15 + 0x11;
  local_10 = 0;
  puStack_118 = &LAB_005d9ddc;
  uStack_11c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_11c;
  local_c = param_3;
  local_8 = param_2;
  FUN_0040c810(param_1,&local_10);
  uVar1 = FUN_0040559c(local_10);
  iVar2 = FUN_00598624(uVar1,0xe);
  if (0 < iVar2) {
    uVar1 = thunk_FUN_004057a8(&local_10);
    FUN_00403188(uVar1,local_33,iVar2);
  }
  if ((iVar2 < 0xe) && (iVar2 < 0xe)) {
    puVar3 = local_33 + iVar2;
    do {
      *puVar3 = 0;
      iVar2 = iVar2 + 1;
      puVar3 = puVar3 + 1;
    } while (iVar2 != 0xe);
  }
  FUN_005d9b38(local_33,local_f4);
  (**(code **)PTR_DAT_00786ca0)();
  FUN_005d9b38(auStack_2c,local_f4);
  (**(code **)PTR_DAT_00786ca0)();
  FUN_00403aac(local_15,5,0);
  FUN_005d9c00(local_25,local_8,local_10c);
  FUN_00406a34(local_c,PTR_DAT_005952f4,1,0x18);
  FUN_00403188(local_10c,*local_c,0x18);
  puVar3 = puStack_114;
  *in_FS_OFFSET = uStack_11c;
  puStack_114 = &LAB_005d9de3;
  puStack_118 = (undefined1 *)0x5d9ddb;
  FUN_004052dc(&local_10,uStack_11c,puVar3);
  return;
}

