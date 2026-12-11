// rea decompile_all
// name: FUN_00711a5c
// address: 0x711a5c
// body: available
// range: 0x711a5c-0x711b13 inclusive
// range: 0x711b1e-0x711b27 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x711a82 (push 0x711b14 followed by fs-segment stack chaining); handler 0x711b14 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_00711a5c(int param_1)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_14;
  undefined4 uStack_10;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  uStack_10 = 0;
  local_8 = 0;
  puStack_2c = &LAB_00711b14;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  iVar3 = *(int *)(*(int *)PTR_DAT_007876d8 + 8) + -1;
  if (-1 < iVar3) {
    do {
      puVar1 = (undefined4 *)FUN_00428d5c(*(undefined4 *)PTR_DAT_007876d8,iVar3);
      if ((*(int *)(param_1 + 0x19c) < (int)puVar1[7]) ||
         (*(double *)(puVar1 + 10) <= (double)CONCAT44(uStack_10,local_14))) goto LAB_00711b04;
      iVar2 = FUN_0071057c(param_1,*puVar1);
      if (iVar2 == 0) {
        iVar2 = (int)puVar1[1] >> 0x1f;
        if (*(int *)(param_1 + 0x44) == iVar2) {
          if ((uint)puVar1[1] <= *(uint *)(param_1 + 0x40)) goto LAB_00711aef;
        }
        else if (iVar2 <= *(int *)(param_1 + 0x44)) goto LAB_00711aef;
      }
      else {
LAB_00711aef:
        local_14 = puVar1[10];
        uStack_10 = puVar1[0xb];
        local_8 = *puVar1;
      }
LAB_00711b04:
      iVar3 = iVar3 + -1;
    } while (iVar3 != -1);
  }
  *in_FS_OFFSET = uStack_30;
  return local_8;
}

