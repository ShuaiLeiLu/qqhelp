// rea decompile_all
// name: FUN_004d753c
// address: 0x4d753c
// body: available
// range: 0x4d753c-0x4d76a9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004d753c(HWND param_1,char param_2,undefined1 param_3,int *param_4)

{
  int iVar1;
  int iVar2;
  char cVar3;
  LONG LVar4;
  BOOL BVar5;
  
  if (*param_4 != 0) {
    if (((*(char *)(*param_4 + 0x68) == '\0') && (*(int *)(*param_4 + 0x6c) != 0)) &&
       (*(int *)(*(int *)(*param_4 + 0x6c) + 0x44) != 0)) {
      if (*(short *)(*param_4 + 0x4a) == 0) {
        LVar4 = GetWindowLongA(param_1,-4);
        if (LVar4 == *(int *)(*param_4 + 0x70)) {
          SetWindowLongA(param_1,-4,*(LONG *)(*param_4 + 0x50));
        }
        if (*(int *)(*param_4 + 0x70) != 0) {
          FUN_00433440();
          *(undefined4 *)(*param_4 + 0x70) = 0;
        }
      }
      else {
        cVar3 = FUN_00404544(*(undefined4 *)(*(int *)(*param_4 + 0x6c) + 0x48),PTR_PTR_0052e690);
        if (cVar3 == '\0') {
          iVar1 = *(int *)(*(int *)(*param_4 + 0x6c) + 0x44);
          iVar2 = *param_4;
          *(undefined4 *)(iVar1 + 0x38) = *(undefined4 *)(iVar2 + 0x48);
          *(undefined4 *)(iVar1 + 0x3c) = *(undefined4 *)(iVar2 + 0x4c);
        }
        else {
          iVar1 = *(int *)(*(int *)(*(int *)(*param_4 + 0x6c) + 0x48) + 0x264);
          iVar2 = *param_4;
          *(undefined4 *)(iVar1 + 0x38) = *(undefined4 *)(iVar2 + 0x48);
          *(undefined4 *)(iVar1 + 0x3c) = *(undefined4 *)(iVar2 + 0x4c);
        }
      }
      RemovePropA(param_1,s_ACSBSC_004d76ac);
      (**(code **)(*(int *)*param_4 + 0xc))();
      if (*(int *)(*param_4 + 0x7c) != 0) {
        *(undefined4 *)(*(int *)(*param_4 + 0x7c) + 0x20) = 0;
        FUN_00414340(*param_4 + 0x7c);
      }
      if (*(int *)(*param_4 + 0x80) != 0) {
        *(undefined4 *)(*(int *)(*param_4 + 0x80) + 0x20) = 0;
        FUN_00414340(*param_4 + 0x80);
      }
      BVar5 = IsWindowVisible(param_1);
      if (BVar5 != 0) {
        FUN_004d7514(param_1,param_3);
      }
      *(undefined1 *)(*param_4 + 0x68) = 1;
    }
    if ((param_2 != '\0') && (*param_4 != 0)) {
      if (*(int *)(*param_4 + 0x50) != 0) {
        SetWindowLongA(*(HWND *)(*param_4 + 0x54),-4,*(LONG *)(*param_4 + 0x50));
        *(undefined4 *)(*param_4 + 0x50) = 0;
      }
      iVar1 = *param_4;
      *(undefined4 *)(iVar1 + 0x48) = 0;
      *(undefined4 *)(iVar1 + 0x4c) = 0;
      FUN_00414340(param_4);
    }
  }
  return;
}

