// rea decompile_all
// name: FUN_004dadcc
// address: 0x4dadcc
// body: available
// range: 0x4dadcc-0x4daeee inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004dadcc(void)

{
  char cVar1;
  HDC pHVar2;
  undefined4 *puVar3;
  int in_stack_00000004;
  
  puVar3 = (undefined4 *)(in_stack_00000004 + -0x30);
  cVar1 = FUN_004d7e08(*(undefined4 *)(in_stack_00000004 + -0x24));
  if (cVar1 != '\0') {
    FUN_004da884(*(undefined4 *)(in_stack_00000004 + -0x24),in_stack_00000004 + -0x10);
    if (DAT_0077adb8 == 0) {
      DAT_0077adc0 = FUN_004da580(*(undefined4 *)(in_stack_00000004 + -0x24),
                                  in_stack_00000004 + -0x10,
                                  *(undefined4 *)(in_stack_00000004 + -0x2c),
                                  *(undefined4 *)(in_stack_00000004 + -0x28));
    }
    else {
      DAT_0077adc0 = FUN_004da678(*(undefined4 *)(in_stack_00000004 + -0x24),
                                  in_stack_00000004 + -0x10,
                                  *(undefined4 *)(in_stack_00000004 + -0x2c),
                                  *(undefined4 *)(in_stack_00000004 + -0x28));
    }
    GetWindowRect((HWND)*puVar3,(LPRECT)(in_stack_00000004 + -0x20));
    FUN_00407c24(in_stack_00000004 + -0x10,-*(int *)(in_stack_00000004 + -0x20),
                 -*(int *)(in_stack_00000004 + -0x1c));
    pHVar2 = GetWindowDC((HWND)*puVar3);
    *(HDC *)(in_stack_00000004 + -0x34) = pHVar2;
    FUN_004d9a50(*(undefined4 *)(in_stack_00000004 + -0x24),*puVar3,
                 *(undefined4 *)(in_stack_00000004 + -0x34),0xffffffff,DAT_0077adc0,
                 in_stack_00000004 + -0x10);
    ReleaseDC((HWND)*puVar3,*(HDC *)(in_stack_00000004 + -0x34));
    FUN_004dacd0(*puVar3,DAT_0077add4,DAT_0077adcc,0);
    DAT_0077adc0 = DAT_0077adcc;
    DAT_0077addc = SetTimer((HWND)*puVar3,0xfffd,300,(TIMERPROC)0x0);
  }
  return;
}

