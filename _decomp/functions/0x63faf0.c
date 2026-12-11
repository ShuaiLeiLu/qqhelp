// rea decompile_all
// name: FUN_0063faf0
// address: 0x63faf0
// body: available
// range: 0x63faf0-0x63fbb6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x63fb0d (push 0x63fbb7 followed by fs-segment stack chaining); handler 0x63fbb7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0063faf0(void)

{
  undefined1 *puVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  piVar6 = (int *)(in_stack_00000004 + -4);
  puStack_24 = &LAB_0063fbb7;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  (**(code **)(*(int *)*piVar6 + 0x44))((int *)*piVar6,&local_c);
  local_8 = 1;
  do {
    do {
      iVar4 = FUN_0040559c(local_c);
      puVar1 = puStack_20;
      if (iVar4 < local_8) {
        *in_FS_OFFSET = uStack_28;
        puStack_20 = &LAB_0063fbbe;
        puStack_24 = (undefined1 *)0x63fbb6;
        FUN_00405300(&local_10,2,puVar1);
        return;
      }
      FUN_0063423c(local_c,&local_8,&local_10);
      iVar4 = FUN_0064014c(*piVar6);
    } while (iVar4 + -1 < 0);
    iVar5 = 0;
    do {
      iVar3 = FUN_00635b1c(*(undefined4 *)(*piVar6 + 0x30),iVar5);
      iVar3 = FUN_0040ca18(local_10,*(undefined4 *)(iVar3 + 0x38));
      if (iVar3 == 0) {
        iVar4 = FUN_00635b1c(*(undefined4 *)(*piVar6 + 0x30),iVar5);
        bVar2 = *(byte *)(iVar4 + 0x94) | DAT_0063fbc8;
        iVar4 = FUN_00635b1c(*(undefined4 *)(*piVar6 + 0x30),iVar5);
        *(byte *)(iVar4 + 0x94) = bVar2;
        break;
      }
      iVar5 = iVar5 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  } while( true );
}

