// rea decompile_all
// name: FUN_005c7d9c
// address: 0x5c7d9c
// body: available
// range: 0x5c7d9c-0x5c7eff inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c7db7 (push 0x5c7f00 followed by fs-segment stack chaining); handler 0x5c7f00 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005c7d9c(void)

{
  undefined2 uVar1;
  undefined4 *puVar2;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  char *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (byte *)0x0;
  local_c = 0;
  local_10 = (char *)0x0;
  puVar2 = (undefined4 *)(in_stack_00000004 + -4);
  puStack_1c = &LAB_005c7f00;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  FUN_00406a34(&local_8,PTR_DAT_005952f4,1,1);
  FUN_00406a34(&local_c,PTR_DAT_005952f4,1,2);
  FUN_00406a34(&local_10,PTR_DAT_005952f4,1,1);
  FUN_00594ff4(PTR_DAT_00594ebc,*puVar2,1,3,0);
  FUN_00594f1c(PTR_DAT_00594ebc,*puVar2,&local_8,0,1);
  FUN_00594ff4(PTR_DAT_00594ebc,*puVar2,1,6,0);
  if ((*local_8 & 4) == 4) {
    FUN_00594f1c(PTR_DAT_00594ebc,*puVar2,&local_c,0,2);
    uVar1 = FUN_00599a2c(local_c,0);
    FUN_00594ff4(PTR_DAT_00594ebc,*puVar2,1,uVar1,0);
  }
  if ((*local_8 & 8) == 8) {
    do {
      FUN_00594f1c(PTR_DAT_00594ebc,*puVar2,&local_10,0,1);
    } while (*local_10 != '\0');
  }
  if ((*local_8 & 0x10) == 0x10) {
    do {
      FUN_00594f1c(PTR_DAT_00594ebc,*puVar2,&local_10,0,1);
    } while (*local_10 != '\0');
  }
  if ((*local_8 & 2) == 2) {
    FUN_00594ff4(PTR_DAT_00594ebc,*puVar2,1,2,0);
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_005c7f07;
  puStack_1c = (undefined1 *)0x5c7eff;
  FUN_00405f54(&local_10,PTR_DAT_005952f4,3);
  return;
}

