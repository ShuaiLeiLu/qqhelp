// rea decompile_all
// name: FUN_006ea1d0
// address: 0x6ea1d0
// body: available
// range: 0x6ea1d0-0x6ea362 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ea1ff (push 0x6ea363 followed by fs-segment stack chaining); handler 0x6ea363 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006ea1d0(undefined4 param_1,int param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined1 local_1c;
  undefined1 local_1b;
  undefined1 local_18 [4];
  undefined4 local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  local_14 = 0;
  puStack_38 = (undefined1 *)0x6ea1f4;
  local_8 = param_2;
  FUN_0040578c(param_2);
  puStack_3c = &LAB_006ea363;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  puStack_38 = local_18 + 0x14;
  FUN_004052dc(param_3);
  iVar2 = FUN_0040559c(local_8);
  if (0 < iVar2) {
    iVar3 = 1;
    do {
      if (*(char *)(local_8 + -1 + iVar3) == '%') {
        FUN_00403990(local_18,&DAT_006ea374);
        local_1b = *(undefined1 *)(local_8 + iVar3);
        local_1c = 1;
        FUN_00403960(local_18,&local_1c,2);
        FUN_00405540(&local_14,local_18);
        local_c = FUN_0040d214(local_14);
        local_c = local_c << 4;
        FUN_00403990(local_18,&DAT_006ea374);
        local_1b = *(undefined1 *)(local_8 + 1 + iVar3);
        local_1c = 1;
        FUN_00403960(local_18,&local_1c,2);
        FUN_00405540(&local_20,local_18);
        local_10 = FUN_0040d214(local_20);
        FUN_004054c4(&local_24,local_c + local_10);
        FUN_004055a4(param_3,local_24);
      }
      else if ((((*(char *)(local_8 + -2 + iVar3) != '%') || (*(char *)(local_8 + iVar3) == '%')) &&
               ((*(char *)(local_8 + -3 + iVar3) != '%' ||
                ((*(char *)(local_8 + -2 + iVar3) == '%' || (*(char *)(local_8 + iVar3) != '%'))))))
              && ((*(char *)(local_8 + -3 + iVar3) != '%' ||
                  ((*(char *)(local_8 + -2 + iVar3) == '%' || (*(char *)(local_8 + iVar3) == '%'))))
                 )) {
        FUN_004054c4(&local_28,*(undefined1 *)(local_8 + -1 + iVar3));
        FUN_004055a4(param_3,local_28);
      }
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  puVar1 = puStack_38;
  *in_FS_OFFSET = uStack_40;
  puStack_38 = &LAB_006ea36a;
  puStack_3c = (undefined1 *)0x6ea352;
  FUN_00405300(&local_28,3,puVar1);
  puStack_3c = (undefined1 *)0x6ea35a;
  FUN_004052dc(&local_14);
  puStack_3c = (undefined1 *)0x6ea362;
  FUN_004052dc(&local_8);
  return;
}

