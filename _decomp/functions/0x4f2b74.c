// rea decompile_all
// name: FUN_004f2b74
// address: 0x4f2b74
// body: available
// range: 0x4f2b74-0x4f2c98 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4f2b8f (push 0x4f2c99 followed by fs-segment stack chaining); handler 0x4f2c99 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f2b74(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined1 local_34 [8];
  undefined1 local_2c [16];
  undefined1 local_1c [4];
  int local_18;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_44 = local_1c + 0x18;
  local_c = 0;
  puStack_48 = &LAB_004f2c99;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  FUN_00406b60(&local_c,PTR_DAT_004d508c);
  FUN_004f2b28(param_1,local_1c);
  FUN_004f2e08(param_1,local_2c);
  iVar3 = FUN_0055aa68(local_2c,0);
  iVar4 = FUN_0055aa68(local_1c,0);
  local_8 = iVar3 - iVar4 >> 1;
  if (local_8 < 0) {
    local_8 = local_8 + (uint)((iVar3 - iVar4 & 1U) != 0);
  }
  local_8 = local_8 + 2;
  cVar2 = FUN_004f3174(param_1);
  if (cVar2 != '\0') {
    FUN_004f2e3c(param_1,&local_c);
    cVar2 = FUN_004f2de0(param_1);
    if ((byte)(cVar2 - 1U) < 2) {
      iVar3 = FUN_00406860(local_c);
      if (-1 < iVar3) {
        iVar3 = iVar3 + 1;
        iVar4 = 0;
        do {
          FUN_00407b80(*(undefined4 *)(local_c + iVar4 * 8),
                       (local_18 - local_8) - *(int *)(param_1 + 0x80),local_34);
          FUN_004f3194(param_1,local_34,1);
          iVar4 = iVar4 + 1;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
      }
    }
    cVar2 = FUN_004f2de0(param_1);
    if ((cVar2 == '\0') || (cVar2 == '\x02')) {
      iVar3 = FUN_00406860(local_c);
      if (-1 < iVar3) {
        iVar3 = iVar3 + 1;
        iVar4 = 0;
        do {
          FUN_00407b80(*(undefined4 *)(local_c + iVar4 * 8),local_10 + local_8,local_34);
          FUN_004f3194(param_1,local_34,1);
          iVar4 = iVar4 + 1;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
      }
    }
  }
  puVar1 = puStack_44;
  *in_FS_OFFSET = uStack_4c;
  puStack_44 = &LAB_004f2ca0;
  puStack_48 = (undefined1 *)0x4f2c98;
  FUN_00406b60(&local_c,PTR_DAT_004d508c,puVar1);
  return;
}

