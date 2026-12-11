// rea decompile_all
// name: FUN_0047b0f0
// address: 0x47b0f0
// body: available
// range: 0x47b0f0-0x47b1a6 inclusive
// range: 0x47b1bc-0x47b1ff inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x47b10f (push 0x47b200 followed by fs-segment stack chaining); handler 0x47b200 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x47b16a (push 0x47b1a7 followed by fs-segment stack chaining); handler 0x47b1a7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047b0f0(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  DWORD DVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  undefined4 local_10;
  char local_9;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0;
  local_14 = 0;
  puStack_28 = &LAB_0047b200;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_30 = (undefined1 *)0x47b11a;
  local_8 = param_1;
  uVar3 = FUN_0047b078(param_1);
  if ((*(char *)(local_8 + 0x88) != '\0') && (*(int *)(local_8 + 0x48) == 0)) {
    puStack_30 = (undefined1 *)0x47b139;
    FUN_0047b648(local_8);
  }
  puStack_30 = (undefined1 *)0x47b143;
  FUN_00478f10(uVar3,&local_14);
  puStack_30 = (undefined1 *)0x47b14e;
  FUN_004572a4(local_14,&local_10);
  puStack_30 = (undefined1 *)0x47b15b;
  FUN_0047b2b0(DAT_0078af2c,local_10);
  local_9 = '\x01';
  puStack_34 = &LAB_0047b1a7;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  if (*(short *)(local_8 + 0x102) != 0) {
    puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
    (**(code **)(local_8 + 0x100))(*(undefined4 *)(local_8 + 0x104),local_8,&local_9);
  }
  if (local_9 != '\0') {
    FUN_0047b014(local_8);
  }
  *in_FS_OFFSET = uStack_38;
  puStack_30 = (undefined1 *)0x47b1c1;
  DVar4 = GetCurrentThreadId();
  if (DVar4 == *(DWORD *)PTR_DAT_00787764) {
    puStack_30 = (undefined1 *)0x47b1d2;
    cVar2 = FUN_00431bac(0);
    if (cVar2 != '\0') {
      local_9 = '\0';
    }
  }
  if (local_9 != '\0') {
    puStack_30 = (undefined1 *)0x47b1e5;
    WaitMessage();
  }
  puVar1 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_0047b207;
  puStack_28 = (undefined1 *)0x47b1ff;
  FUN_00405300(&local_14,2,puVar1);
  return;
}

