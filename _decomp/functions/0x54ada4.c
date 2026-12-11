// rea decompile_all
// name: FUN_0054ada4
// address: 0x54ada4
// body: available
// range: 0x54ada4-0x54ae57 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0054ada4(int *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  HRGN pHVar4;
  int x1;
  int iVar5;
  int y1;
  char local_c;
  char cStack_b;
  char cStack_a;
  int local_8;
  
  iVar1 = *param_1;
  y1 = param_1[1];
  iVar2 = param_1[2];
  if (y1 <= param_1[3]) {
    local_8 = (param_1[3] - y1) + 1;
    do {
      if (iVar1 <= iVar2) {
        iVar5 = (iVar2 - iVar1) + 1;
        x1 = iVar1;
        do {
          uVar3 = FUN_00522d20(*(undefined4 *)
                                (*(int *)(*(int *)(*(int *)(param_4 + 8) + -4) + 0x34) + 0x4c),x1,y1
                              );
          local_c = (char)uVar3;
          if (((local_c == '\0') && (cStack_b = (char)((uint)uVar3 >> 8), cStack_b == '\0')) &&
             (cStack_a = (char)((uint)uVar3 >> 0x10), cStack_a == '\0')) {
            pHVar4 = CreateRectRgn(x1,y1,x1 + 1,y1 + 1);
            *(HRGN *)(param_4 + -4) = pHVar4;
            CombineRgn(*(HRGN *)(*(int *)(param_4 + 8) + -8),*(HRGN *)(*(int *)(param_4 + 8) + -8),
                       *(HRGN *)(param_4 + -4),4);
            DeleteObject(*(HGDIOBJ *)(param_4 + -4));
          }
          x1 = x1 + 1;
          iVar5 = iVar5 + -1;
        } while (iVar5 != 0);
      }
      y1 = y1 + 1;
      local_8 = local_8 + -1;
    } while (local_8 != 0);
  }
  return;
}

