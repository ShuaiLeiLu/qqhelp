// rea decompile_all
// name: FUN_004048a0
// address: 0x4048a0
// body: available
// range: 0x4048a0-0x4049a3 inclusive
// range: 0x4049c4-0x4049c9 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_004048a0(void)

{
  int iVar1;
  ULONG_PTR UVar2;
  LONG LVar3;
  PEXCEPTION_RECORD pEVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  PVOID pvVar7;
  int unaff_ESI;
  undefined4 *in_FS_OFFSET;
  _EXCEPTION_POINTERS _Stack00000004;
  undefined4 in_stack_0000000c;
  undefined4 uStackY_34;
  PCONTEXT pCStackY_30;
  undefined4 uStackY_2c;
  PEXCEPTION_RECORD pEStackY_28;
  undefined4 uStackY_24;
  PVOID pvStackY_20;
  ULONG_PTR UStackY_1c;
  PEXCEPTION_RECORD pEStackY_18;
  undefined4 uStackY_14;
  
  if (((_Stack00000004.ExceptionRecord)->ExceptionFlags & 6) != 0) {
    return 1;
  }
  UVar2 = (_Stack00000004.ExceptionRecord)->ExceptionInformation[1];
  pvVar7 = (PVOID)(_Stack00000004.ExceptionRecord)->ExceptionInformation[0];
  if ((_Stack00000004.ExceptionRecord)->ExceptionCode != 0xeedfade) {
    FUN_004042d4();
    if (DAT_00788010 == (code *)0x0) {
      return 1;
    }
    UVar2 = (*DAT_00788010)();
    if (UVar2 == 0) {
      return 1;
    }
    if ((((_Stack00000004.ExceptionRecord)->ExceptionCode != 0xeefface) &&
        (UVar2 = FUN_004047b8(UVar2,in_stack_0000000c), DAT_00775030 != 0)) &&
       ((char)PTR_LAB_00408cff_1_0077502c == '\0')) {
      LVar3 = UnhandledExceptionFilter(&_Stack00000004);
      if (LVar3 == 0) {
        return 1;
      }
      pvVar7 = (_Stack00000004.ExceptionRecord)->ExceptionAddress;
      pEVar4 = _Stack00000004.ExceptionRecord;
      goto LAB_00404954;
    }
    pvVar7 = (_Stack00000004.ExceptionRecord)->ExceptionAddress;
  }
  pEVar4 = _Stack00000004.ExceptionRecord;
  if ((1 < DAT_00775030) && ((char)PTR_LAB_00408cff_1_0077502c == '\0')) {
    uStackY_14 = 0x40494c;
    LVar3 = UnhandledExceptionFilter(&_Stack00000004);
    if (LVar3 == 0) {
      return 1;
    }
  }
LAB_00404954:
  pEVar4->ExceptionFlags = pEVar4->ExceptionFlags | 2;
  uStackY_14 = *in_FS_OFFSET;
  uStackY_24 = 0;
  uStackY_2c = 0x404978;
  pCStackY_30 = _Stack00000004.ContextRecord;
  uStackY_34 = 0x404978;
  pEStackY_28 = pEVar4;
  pvStackY_20 = pvVar7;
  UStackY_1c = UVar2;
  pEStackY_18 = pEVar4;
  (*DAT_00788018)();
  uStackY_34 = 0x404981;
  puVar5 = (undefined4 *)FUN_00407a64();
  uStackY_34 = *puVar5;
  *puVar5 = &uStackY_34;
  iVar1 = *(int *)(unaff_ESI + 4);
  *(undefined1 **)(unaff_ESI + 4) = &LAB_004049a4;
  FUN_00404808();
                    /* WARNING: Could not recover jumptable at 0x004049a2. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  uVar6 = (*(code *)(iVar1 + 5))();
  return uVar6;
}

