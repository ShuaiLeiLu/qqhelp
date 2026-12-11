// rea decompile_all
// name: FUN_0055d9fc
// address: 0x55d9fc
// body: available
// range: 0x55d9fc-0x55dad8 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0055d9fc(void)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  HDC hdcSrc;
  int cy;
  int cx;
  int iVar5;
  HDC hdc;
  int iVar6;
  int in_stack_00000004;
  int x;
  int x1;
  DWORD rop;
  
  iVar2 = FUN_00406858(*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x788c));
  if (-1 < iVar2 + -1) {
    iVar6 = 0;
    do {
      piVar1 = (int *)(*(int *)(*(int *)(in_stack_00000004 + -4) + 0x788c) + iVar6 * 0x38);
      if ((*piVar1 == 0) && (*(short *)((int)piVar1 + 0x1e) == 1)) {
        rop = 0xcc0020;
        uVar3 = FUN_0055aa68(piVar1 + 3,0);
        iVar4 = (int)uVar3 >> 1;
        if (iVar4 < 0) {
          iVar4 = iVar4 + (uint)((uVar3 & 1) != 0);
        }
        iVar4 = iVar4 + piVar1[4];
        x1 = piVar1[3];
        FUN_0043b8dc(*(undefined4 *)(in_stack_00000004 + -8));
        hdcSrc = (HDC)FUN_00436ed0();
        uVar3 = FUN_0055aa68(piVar1 + 3,0);
        cy = (int)uVar3 >> 1;
        if (cy < 0) {
          cy = cy + (uint)((uVar3 & 1) != 0);
        }
        cx = FUN_0055aa54(piVar1 + 3,0);
        uVar3 = FUN_0055aa68(piVar1 + 3,0);
        iVar5 = (int)uVar3 >> 1;
        if (iVar5 < 0) {
          iVar5 = iVar5 + (uint)((uVar3 & 1) != 0);
        }
        iVar5 = iVar5 + piVar1[4];
        x = piVar1[3];
        FUN_0043b8dc(*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x7a80));
        hdc = (HDC)FUN_00436ed0();
        BitBlt(hdc,x,iVar5,cx,cy,hdcSrc,x1,iVar4,rop);
      }
      iVar6 = iVar6 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  return;
}

