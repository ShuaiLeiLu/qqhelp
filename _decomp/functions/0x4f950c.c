// rea decompile_all
// name: FUN_004f950c
// address: 0x4f950c
// body: available
// range: 0x4f950c-0x4f95d9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f950c(int param_1,char param_2)

{
  BOOL BVar1;
  LRESULT LVar2;
  int x1;
  int y2;
  int x2;
  int iVar3;
  int iVar4;
  int iVar5;
  HRGN hRgn;
  
  BVar1 = IsIconic(*(HWND *)(param_1 + 0x54));
  if ((BVar1 != 0) || (*(char *)(param_1 + 0x1a1) != '\x02')) {
    LVar2 = SendMessageA(*(HWND *)(param_1 + 0x54),0xbc4d,0x41a2,0);
    if (LVar2 != 0x41a2) {
      PTR_LAB_00408cff_1_0077ae00._0_1_ = 1;
      if (*(int *)(param_1 + 0xbc) == 0) {
        hRgn = (HRGN)FUN_004f9450(param_1,0,0);
      }
      else {
        x1 = FUN_00530800(*(undefined4 *)(param_1 + 0x54),*(int *)(param_1 + 0xbc),0);
        y2 = *(int *)(param_1 + 0x19d) - x1;
        x2 = *(int *)(param_1 + 0x199) - x1;
        iVar3 = FUN_00530854(*(undefined4 *)(param_1 + 0x54),*(undefined4 *)(param_1 + 0xbc),0);
        iVar4 = FUN_004fadf0(param_1,0);
        iVar5 = FUN_00530800(*(undefined4 *)(param_1 + 0x54),*(undefined4 *)(param_1 + 0xbc),0);
        hRgn = CreateRectRgn(x1,iVar3 + iVar4 + iVar5,x2,y2);
      }
      SetWindowRgn(*(HWND *)(param_1 + 0x54),hRgn,-(uint)(param_2 != '\0'));
    }
  }
  return;
}

