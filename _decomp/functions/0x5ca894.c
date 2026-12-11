// rea decompile_all
// name: FUN_005ca894
// address: 0x5ca894
// body: available
// range: 0x5ca894-0x5ca9a7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ca8af (push 0x5ca9a8 followed by fs-segment stack chaining); handler 0x5ca9a8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005ca894(int param_1,int param_2)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined **local_18;
  char *local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = (char *)0x0;
  local_18 = (undefined **)0x0;
  puStack_28 = &LAB_005ca9a8;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  if (param_2 == 0) {
    FUN_004052dc(param_1 + 0x4c);
    FUN_004052dc(param_1 + 0x10);
    goto LAB_005ca98d;
  }
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_005bed30(param_2,s_charset_005ca9c0,&local_c,&local_10,3);
  FUN_00405330(param_1 + 0x4c,local_10);
  iVar3 = FUN_005caa6c(param_1);
  if ((iVar3 != 0) && ((*(byte *)(iVar3 + 0x1c) & 2) != 0)) goto LAB_005ca98d;
  if ((local_c == 0) && (*(int *)(param_1 + 0x10) == 0)) {
    cVar2 = FUN_005beb34(*(undefined4 *)(param_1 + 0x4c),&DAT_005ca9d0);
    if (cVar2 != '\0') {
      FUN_005bec00(*(undefined4 *)(param_1 + 0x4c),&local_8);
      local_18 = &PTR_DAT_005ca9e0;
      local_14 = s_xml_external_parsed_entity_005ca9ec;
      iVar3 = FUN_0059766c(local_8,&local_18,1,0);
      if (iVar3 < 0) {
        cVar2 = FUN_0059a3a8(local_8,&DAT_005caa10);
        if (cVar2 == '\0') {
          FUN_00405374(&local_c,s_ISO_8859_1_005caa34);
          goto LAB_005ca96a;
        }
      }
      FUN_00405374(&local_c,s_us_ascii_005caa20);
    }
  }
LAB_005ca96a:
  if (local_c != 0) {
    FUN_00405330(param_1 + 0x10,local_c);
  }
LAB_005ca98d:
  puVar1 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_005ca9af;
  puStack_28 = (undefined1 *)0x5ca9a7;
  FUN_00405300(&local_10,3,puVar1);
  return;
}

