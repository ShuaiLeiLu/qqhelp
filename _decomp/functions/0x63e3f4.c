// rea decompile_all
// name: FUN_0063e3f4
// address: 0x63e3f4
// body: available
// range: 0x63e3f4-0x63e4ae inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x63e410 (push 0x63e4af followed by fs-segment stack chaining); handler 0x63e4af lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0063e3f4(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  puStack_18 = &LAB_0063e4af;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  local_8 = param_1;
  cVar2 = FUN_00404544(param_2,PTR_LAB_0063355c);
  if (cVar2 == '\0') {
    cVar2 = FUN_00404544(param_2,PTR_PTR_0062f640);
    if (cVar2 == '\0') {
      cVar2 = FUN_00404544(param_2,PTR_PTR_00426614);
      if (cVar2 == '\0') {
        uVar3 = FUN_00407300(&local_c);
        cVar2 = FUN_00414374(param_2,&LAB_0063e4bc,uVar3);
        if (cVar2 == '\0') {
          FUN_0042947c(local_8,param_2);
        }
        else {
          FUN_0063e344(local_c);
        }
      }
      else {
        FUN_0063e3a4(param_2);
      }
    }
    else {
      FUN_0063e614(local_8,param_2);
    }
  }
  else {
    FUN_0063e500(local_8,param_2);
  }
  puVar1 = puStack_14;
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0063e4b6;
  puStack_18 = (undefined1 *)0x63e4ae;
  FUN_00407300(&local_c,uStack_1c,puVar1);
  return;
}

