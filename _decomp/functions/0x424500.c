// rea decompile_all
// name: FUN_00424500
// address: 0x424500
// body: available
// range: 0x424500-0x4245d6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42451f (push 0x4245d7 followed by fs-segment stack chaining); handler 0x4245d7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00424500(char *param_1,int param_2,undefined4 *param_3)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0;
  puStack_24 = &LAB_004245d7;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  if (*param_1 == '\x01') {
    puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0040d0a8(param_2,param_3);
  }
  else {
    iVar3 = FUN_004244f4(param_1);
    local_c = FUN_004244f4(**(undefined4 **)(iVar3 + 9));
    if ((param_1 == PTR_DAT_00401000) || (*(int *)(local_c + 1) < 0)) {
      FUN_00405330(param_3,(&PTR_s_False_007762bc)[param_2 != 0]);
      cVar2 = FUN_0040c954(*(undefined4 *)PTR_PTR_0078756c,&DAT_004245f0);
      if (cVar2 != '\0') {
        FUN_0040c860(*param_3,&local_10);
        FUN_00405330(param_3,local_10);
      }
    }
    else {
      local_8 = (byte *)(local_c + 0xd);
      for (; param_2 != 0; param_2 = param_2 + -1) {
        local_8 = local_8 + *local_8 + 1;
      }
      FUN_00405540(param_3,local_8);
    }
  }
  puVar1 = puStack_20;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_004245de;
  puStack_24 = (undefined1 *)0x4245d6;
  FUN_004052dc(&local_10,uStack_28,puVar1);
  return;
}

