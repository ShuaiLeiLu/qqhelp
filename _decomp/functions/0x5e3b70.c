// rea decompile_all
// name: FUN_005e3b70
// address: 0x5e3b70
// body: available
// range: 0x5e3b70-0x5e3bfc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e3b87 (push 0x5e3bfd followed by fs-segment stack chaining); handler 0x5e3bfd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005e3b70(int param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  char cVar2;
  char cVar3;
  undefined **ppuVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_1c = &LAB_005e3bfd;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  FUN_00405330(param_1 + 0xb0,param_2);
  *(undefined4 *)(param_1 + 0xac) = 0xffffffff;
  *(undefined1 *)(param_1 + 0xbc) = 0;
  FUN_004057fc(*(undefined4 *)(param_1 + 0xb0),6,3,&local_8);
  cVar3 = '\0';
  ppuVar4 = &PTR_DAT_007826f0;
  do {
    cVar2 = FUN_0059a348(*ppuVar4,local_8);
    puVar1 = puStack_18;
    if (cVar2 != '\0') {
      *(char *)(param_1 + 0xbc) = cVar3;
      break;
    }
    cVar3 = cVar3 + '\x01';
    ppuVar4 = ppuVar4 + 1;
  } while (cVar3 != '\x02');
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_005e3c04;
  puStack_1c = (undefined1 *)0x5e3bfc;
  FUN_004052dc(&local_8,uStack_20,puVar1);
  return;
}

