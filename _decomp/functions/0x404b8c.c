// rea decompile_all
// name: FUN_00404b8c
// address: 0x404b8c
// body: available
// range: 0x404b8c-0x404c4d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING (jumptable): Unable to track spacebase fully for stack */
/* WARNING: Unable to track spacebase fully for stack */

undefined4 FUN_00404b8c(void)

{
  int *piVar1;
  PEXCEPTION_RECORD pEVar2;
  LONG LVar3;
  int *unaff_EBP;
  undefined4 *unaff_EDI;
  undefined4 *in_FS_OFFSET;
  bool bVar4;
  _EXCEPTION_POINTERS _Stack00000004;
  undefined4 uVar5;
  
  if (((_Stack00000004.ExceptionRecord)->ExceptionFlags & 6) != 0) {
    return 1;
  }
  bVar4 = (_Stack00000004.ExceptionRecord)->ExceptionCode == 0xeedfade;
  pEVar2 = (PEXCEPTION_RECORD)FUN_004042d4();
  if ((((!bVar4) && (DAT_00775030 != 0)) && ((char)PTR_LAB_00408cff_1_0077502c == '\0')) ||
     ((1 < DAT_00775030 && ((char)PTR_LAB_00408cff_1_0077502c == '\0')))) {
    LVar3 = UnhandledExceptionFilter(&_Stack00000004);
    if (LVar3 == 0) {
      return 1;
    }
    pEVar2 = _Stack00000004.ExceptionRecord;
  }
  pEVar2->ExceptionFlags = pEVar2->ExceptionFlags | 2;
  uVar5 = 0;
  (*DAT_00788018)();
  if (*unaff_EBP == 0xeedfade) {
    piVar1 = (int *)unaff_EDI[3];
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + -0x20))(piVar1,unaff_EBP[6],unaff_EBP[5],uVar5);
    }
    FUN_004043ac(unaff_EBP[6]);
  }
  *in_FS_OFFSET = *unaff_EDI;
                    /* WARNING: Could not recover jumptable at 0x00404c46. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  uVar5 = (*(code *)(unaff_EDI[1] + 5))(0,(code *)(unaff_EDI[1] + 5),unaff_EDI[3]);
  return uVar5;
}

