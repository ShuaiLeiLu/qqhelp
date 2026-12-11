// rea decompile_all
// name: FUN_005728d8
// address: 0x5728d8
// body: available
// range: 0x5728d8-0x5729ca inclusive
// range: 0x5729d5-0x572a26 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x572994 (push 0x5729cb followed by fs-segment stack chaining); handler 0x5729cb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005728d8(int param_1,HDC param_2,char param_3)

{
  int *piVar1;
  char cVar2;
  int bottom;
  int right;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_bc [128];
  undefined4 uVar3;
  tagPOINT local_1c;
  int local_14;
  char local_d;
  HDC local_c;
  int local_8;
  
  if (*(int *)(param_1 + 0x30) != 0) {
    local_d = param_3;
    local_c = param_2;
    local_8 = param_1;
    local_14 = SaveDC(param_2);
    GetViewportOrgEx(local_c,&local_1c);
    SetViewportOrgEx(local_c,local_1c.x - *(int *)(local_8 + 0x40),
                     local_1c.y - *(int *)(local_8 + 0x44),(LPPOINT)0x0);
    bottom = FUN_00459bf8(*(undefined4 *)(local_8 + 0x30));
    right = FUN_00459bb4(*(undefined4 *)(local_8 + 0x30));
    IntersectClipRect(local_c,0,0,right,bottom);
    if ((*(byte *)(local_8 + 0x1c) & 0x10) == 0) {
      FUN_0045b388(*(undefined4 *)(local_8 + 0x30),0x14,local_c);
      FUN_0045b388(*(undefined4 *)(local_8 + 0x30),0x318,local_c);
    }
    else {
      uVar3 = *in_FS_OFFSET;
      *in_FS_OFFSET = auStackY_bc + 0x88;
      FUN_0045b388(*(undefined4 *)(local_8 + 0x30),0x14,local_c,0);
      FUN_0045b388(*(undefined4 *)(local_8 + 0x30),0x318,local_c,4);
      *in_FS_OFFSET = uVar3;
    }
    RestoreDC(local_c,local_14);
    if (local_d != '\0') {
      piVar1 = *(int **)(local_8 + 0x30);
      cVar2 = FUN_00404544(piVar1,PTR_LAB_0045641c);
      if (cVar2 == '\0') {
        cVar2 = FUN_00404544(piVar1,PTR_PTR_0046fef8);
        if ((cVar2 == '\0') && ((*(byte *)(local_8 + 0x1c) & 0x10) == 0)) {
          (**(code **)(*piVar1 + 0x7c))();
        }
      }
    }
  }
  return;
}

