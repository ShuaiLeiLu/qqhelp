// rea decompile_all
// name: FUN_00656fa0
// address: 0x656fa0
// body: available
// range: 0x656fa0-0x6570d2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00656fa0(int param_1)

{
  char *cp;
  ulong uVar1;
  char local_88 [128];
  
  cp = (char *)FUN_0040de54(local_88,*(undefined4 *)(param_1 + 0x1cc));
  uVar1 = inet_addr(cp);
  *(ulong *)(param_1 + 0x224) = uVar1;
  if (uVar1 == 0xffffffff) {
    *(undefined4 *)(param_1 + 0x224) = 0;
    *(undefined1 *)(param_1 + 0x231) = 0;
    WSAAsyncGetHostByName
              (*(HWND *)(param_1 + 0x38),0x465,local_88,*(char **)(param_1 + 0x21c),0x400);
    do {
      FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0);
      if (*(char *)(param_1 + 0x231) != '\0') break;
    } while (*(char *)(param_1 + 0x1d8) == '\0');
    if (*(char *)(param_1 + 0x1d8) != '\0') {
      FUN_004124e0(PTR_DAT_00656c4c,1,s_Operation_aborted_006570dc);
      FUN_00404c50();
    }
    if ((*(char *)(param_1 + 0x231) == '\0') || (*(char *)(param_1 + 0x230) == '\0')) {
      if (*(short *)(param_1 + 0x1ea) != 0) {
        (**(code **)(param_1 + 0x1e8))(*(undefined4 *)(param_1 + 0x1ec),param_1);
      }
      FUN_004124e0(PTR_DAT_00656c4c,1,s_Host_lookup_failed_006570f8);
      FUN_00404c50();
    }
    else {
      *(undefined1 *)(param_1 + 0x224) =
           *(undefined1 *)**(undefined4 **)(*(int *)(param_1 + 0x21c) + 0xc);
      *(undefined1 *)(param_1 + 0x225) =
           *(undefined1 *)(**(int **)(*(int *)(param_1 + 0x21c) + 0xc) + 1);
      *(undefined1 *)(param_1 + 0x226) =
           *(undefined1 *)(**(int **)(*(int *)(param_1 + 0x21c) + 0xc) + 2);
      *(undefined1 *)(param_1 + 0x227) =
           *(undefined1 *)(**(int **)(*(int *)(param_1 + 0x21c) + 0xc) + 3);
    }
  }
  *(undefined4 *)(param_1 + 0x218) = *(undefined4 *)(param_1 + 0x224);
  return;
}

