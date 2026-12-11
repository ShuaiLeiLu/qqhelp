// rea decompile_all
// name: FUN_00711928
// address: 0x711928
// body: available
// range: 0x711928-0x711a42 inclusive
// range: 0x711a51-0x711a5a inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x711947 (push 0x711a43 followed by fs-segment stack chaining); handler 0x711a43 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1 FUN_00711928(int param_1,int param_2,int param_3)

{
  longlong lVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined1 local_9;
  undefined1 local_8 [4];
  
  puStack_2c = local_8 + 4;
  local_9 = 1;
  puStack_30 = &LAB_00711a43;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  if (param_2 == 0) {
    *in_FS_OFFSET = uStack_34;
    return 0;
  }
  iVar2 = FUN_0070c0e4(param_1,param_2);
  iVar3 = FUN_0071057c(param_1,param_2);
  if (iVar3 != 0) goto LAB_007119ac;
  if (*(int *)(iVar2 + 0x1c) <= *(int *)(param_1 + 0x19c)) {
    iVar3 = (int)*(uint *)(iVar2 + 4) >> 0x1f;
    if (iVar3 == *(int *)(param_1 + 0x44)) {
      if (*(uint *)(iVar2 + 4) <= *(uint *)(param_1 + 0x40)) {
LAB_007119ac:
        FUN_006dbe28(PTR_DAT_006cc754,2);
        iVar3 = FUN_00406858(*(undefined4 *)(iVar2 + 0x30));
        if (-1 < iVar3 + -1) {
          iVar6 = 0;
          do {
            iVar4 = FUN_007087d8(param_1,*(undefined4 *)(*(int *)(iVar2 + 0x30) + iVar6 * 0xc));
            if ((iVar4 == 0) ||
               (lVar1 = (longlong)*(int *)(*(int *)(iVar2 + 0x30) + 4 + iVar6 * 0xc) *
                        (longlong)param_3,
               iVar5 = FUN_0043d9a8((int)lVar1,(int)((ulonglong)lVar1 >> 0x20)),
               *(int *)(iVar4 + 8) < iVar5)) {
              local_9 = 0;
              break;
            }
            iVar6 = iVar6 + 1;
            iVar3 = iVar3 + -1;
          } while (iVar3 != 0);
        }
        *in_FS_OFFSET = uStack_34;
        return local_9;
      }
    }
    else if (iVar3 <= *(int *)(param_1 + 0x44)) goto LAB_007119ac;
  }
  *in_FS_OFFSET = uStack_34;
  return 0;
}

