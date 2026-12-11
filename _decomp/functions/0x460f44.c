// rea decompile_all
// name: FUN_00460f44
// address: 0x460f44
// body: available
// range: 0x460f44-0x461039 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x460f74 (push 0x46103a followed by fs-segment stack chaining); handler 0x46103a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00460f44(int param_1,undefined4 param_2,char param_3,char param_4,char param_5)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  int local_14;
  int local_10;
  undefined1 auStack_c [8];
  
  local_10 = 0;
  puStack_28 = (undefined1 *)0x460f66;
  iVar3 = FUN_0040437c(PTR_PTR_004260e0,1);
  puStack_2c = &LAB_0046103a;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_28 = auStack_c + 8;
  FUN_004045b4(param_1,iVar3);
  if (0 < *(int *)(iVar3 + 8)) {
    local_14 = FUN_00428dc0(iVar3,param_2);
    if (local_14 == -1) {
      if (param_3 == '\0') {
        local_14 = 0;
      }
      else {
        local_14 = *(int *)(iVar3 + 8) + -1;
      }
    }
    iVar5 = local_14;
    do {
      if (param_3 == '\0') {
        if (iVar5 == 0) {
          iVar5 = *(int *)(iVar3 + 8);
        }
        iVar5 = iVar5 + -1;
      }
      else {
        iVar5 = iVar5 + 1;
        if (iVar5 == *(int *)(iVar3 + 8)) {
          iVar5 = 0;
        }
      }
      iVar4 = FUN_00428d5c(iVar3,iVar5);
      cVar2 = FUN_004045b4(iVar4);
      if (((cVar2 != '\0') && ((param_5 == '\0' || (*(char *)(iVar4 + 0x1a4) != '\0')))) &&
         ((param_4 == '\0' || (*(int *)(iVar4 + 0x30) == param_1)))) {
        local_10 = iVar4;
      }
    } while ((local_10 == 0) && (iVar5 != local_14));
  }
  puVar1 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_00461041;
  puStack_2c = (undefined1 *)0x461039;
  FUN_004043ac(iVar3,uStack_30,puVar1);
  return;
}

