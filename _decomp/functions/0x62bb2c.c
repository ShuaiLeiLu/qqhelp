// rea decompile_all
// name: FUN_0062bb2c
// address: 0x62bb2c
// body: available
// range: 0x62bb2c-0x62bc07 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x62bb45 (push 0x62bc08 followed by fs-segment stack chaining); handler 0x62bc08 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0062bb2c(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  bool bVar4;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_1c = &LAB_0062bc08;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  cVar2 = FUN_0062b418(param_1);
  bVar4 = cVar2 == '\0';
  if (!bVar4) {
    cVar2 = FUN_0062b418(param_2);
    bVar4 = cVar2 == '\0';
    if (!bVar4) {
      bVar4 = param_1 == 0;
      if (!bVar4) {
        FUN_004056e8(param_1,&DAT_0062bc20);
        if (!bVar4) {
          FUN_004077e0(PTR_PTR_00787548,&local_8);
          FUN_00629a0c(local_8);
          goto LAB_0062bbf2;
        }
      }
      FUN_00405330(param_3,&DAT_0062bc20);
      goto LAB_0062bbf2;
    }
  }
  FUN_004056e8(param_2,&DAT_0062bc2c);
  if (bVar4) {
    FUN_00405330(param_3,param_1);
  }
  else {
    FUN_004056e8(param_2,&DAT_0062bc38);
    if (bVar4) {
      FUN_004055e8(param_3,&DAT_0062bc44,param_1);
    }
    else {
      iVar3 = FUN_0040c8b0(param_1,param_2);
      if (iVar3 == 0) {
        FUN_00405330(param_3,&DAT_0062bc2c);
      }
      else {
        FUN_0062b9b4(param_1,param_2,param_3);
      }
    }
  }
LAB_0062bbf2:
  puVar1 = puStack_18;
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0062bc0f;
  puStack_1c = (undefined1 *)0x62bc07;
  FUN_004052dc(&local_8,uStack_20,puVar1);
  return;
}

