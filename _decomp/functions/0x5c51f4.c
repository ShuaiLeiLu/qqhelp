// rea decompile_all
// name: FUN_005c51f4
// address: 0x5c51f4
// body: available
// range: 0x5c51f4-0x5c5290 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c521e (push 0x5c5291 followed by fs-segment stack chaining); handler 0x5c5291 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005c51f4(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_14 = 0;
  puStack_24 = (undefined1 *)0x5c5213;
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  FUN_0040578c(param_2);
  puStack_28 = &LAB_005c5291;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  iVar3 = (**(code **)(**(int **)(local_8 + 0xc) + 0x14))();
  if (-1 < iVar3 + -1) {
    iVar4 = 0;
    do {
      (**(code **)(**(int **)(local_8 + 0xc) + 0xc))(*(int **)(local_8 + 0xc),iVar4,&local_14);
      cVar2 = FUN_0059a360(local_14,local_c);
      if (cVar2 != '\0') {
        (**(code **)(**(int **)(local_8 + 0xc) + 0xc))(*(int **)(local_8 + 0xc),iVar4,local_10);
        goto LAB_005c5273;
      }
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  FUN_004052dc(local_10);
LAB_005c5273:
  puVar1 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_005c5298;
  puStack_28 = (undefined1 *)0x5c5288;
  FUN_004052dc(&local_14,uStack_2c,puVar1);
  puStack_28 = (undefined1 *)0x5c5290;
  FUN_004052dc(&local_c);
  return;
}

