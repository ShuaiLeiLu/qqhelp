// rea decompile_all
// name: FUN_0052ccb0
// address: 0x52ccb0
// body: available
// range: 0x52ccb0-0x52ce3f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0052ccb0(int param_1,undefined4 param_2,undefined1 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  undefined4 uVar1;
  HWND hWnd;
  int iVar2;
  int iVar3;
  int iVar4;
  tagRECT *lpRect;
  tagRECT local_1d;
  int local_d;
  int local_9;
  undefined1 local_5;
  
  if ((*(char *)(param_1 + 0xb8) == '\0') && (*(char *)(param_1 + 0x14) != '\0')) {
    *(undefined1 *)(param_1 + 0xb8) = 1;
    local_5 = param_3;
    if (*(short *)(param_1 + 0x42) != 0) {
      (**(code **)(param_1 + 0x40))
                (*(undefined4 *)(param_1 + 0x44),param_1,param_2,param_4,param_5,param_3);
    }
    if (*(byte *)(param_1 + 0x30) < 2) {
      if ((*(int *)(param_1 + 100) != 0) &&
         (iVar2 = FUN_0046c608(*(undefined4 *)(*(int *)(param_1 + 100) + 0x34)), 0 < iVar2)) {
        uVar1 = FUN_00460b1c(*(undefined4 *)(*(int *)(*(int *)(param_1 + 4) + 0x18) + 0x34));
        FUN_0046e25c(*(undefined4 *)(param_1 + 100),uVar1);
        local_d = *(int *)(param_1 + 0xc0);
        local_9 = *(int *)(param_1 + 0xcc);
        iVar2 = *(int *)(param_1 + 0xd8);
        if (iVar2 == 0) {
          lpRect = &local_1d;
          hWnd = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(*(int *)(param_1 + 4) + 0x18) + 0x34));
          GetWindowRect(hWnd,lpRect);
          local_9 = local_9 + local_1d.top;
          local_d = local_d + local_1d.left;
        }
        else {
          local_d = local_d + *(int *)(iVar2 + 0x40);
          local_9 = local_9 + *(int *)(iVar2 + 0x44);
        }
        *(undefined1 *)(param_1 + 0x80) = 1;
        (**(code **)(**(int **)(param_1 + 100) + 0x40))(*(int **)(param_1 + 100),local_d,local_9);
        *(undefined1 *)(param_1 + 0x80) = 0;
        *(undefined4 *)(param_1 + 0xb4) = 0;
        if (*(int *)(param_1 + 0xd4) != 0) {
          FUN_00414340(param_1 + 0xd4);
        }
        FUN_0052cf9c(param_1,0);
        FUN_0046e25c(*(undefined4 *)(param_1 + 100),0);
        FUN_0052cc8c(param_1);
      }
    }
    else if ((*(byte *)(param_1 + 0x30) == 2) && (*(char *)(param_1 + 0xb0) == '\0')) {
      FUN_0052cc8c(param_1);
      iVar2 = FUN_00429bc8(*(undefined4 *)(param_1 + 4));
      if (-1 < iVar2 + -1) {
        iVar4 = 0;
        do {
          iVar3 = FUN_00429bd0(*(undefined4 *)(param_1 + 4),iVar4);
          if (((*(char *)(iVar3 + 0x1c) != '\0') &&
              (*(int *)(iVar3 + 0x24) == *(int *)(param_1 + 0x24))) &&
             (*(char *)(iVar3 + 0xb0) != '\0')) {
            FUN_0052d068(iVar3,0);
          }
          iVar4 = iVar4 + 1;
          iVar2 = iVar2 + -1;
        } while (iVar2 != 0);
      }
      FUN_0052d068(param_1,1);
    }
  }
  return;
}

