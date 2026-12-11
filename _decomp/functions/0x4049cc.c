// rea decompile_all
// name: FUN_004049cc
// address: 0x4049cc
// body: available
// range: 0x4049cc-0x404b2b inclusive
// range: 0x404b4c-0x404b51 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_004049cc(void)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  undefined4 uVar4;
  int *piVar5;
  int iVar6;
  int unaff_ESI;
  int iVar7;
  bool bVar8;
  int *in_stack_00000004;
  int in_stack_00000008;
  undefined4 in_stack_0000000c;
  int aiStackY_34 [2];
  int *piStackY_2c;
  undefined4 uStackY_28;
  int *piStackY_24;
  
  if ((in_stack_00000004[1] & 6U) == 0) {
    if (*in_stack_00000004 == 0xeedfade) {
      iVar2 = *(int *)in_stack_00000004[6];
    }
    else {
      FUN_004042d4();
      if (DAT_0078800c == (code *)0x0) {
        return 1;
      }
      iVar2 = (*DAT_0078800c)();
      if (iVar2 == 0) {
        return 1;
      }
    }
    iVar6 = *(int *)(*(int *)(in_stack_00000008 + 4) + 5);
    piVar5 = (int *)(*(int *)(in_stack_00000008 + 4) + 9);
    do {
      piVar3 = (int *)*piVar5;
      if (piVar3 == (int *)0x0) {
LAB_00404a65:
        if (*in_stack_00000004 == 0xeedfade) {
          if ((DAT_00775030 < 2) || ((char)PTR_LAB_00408cff_1_0077502c != '\0')) goto LAB_00404adf;
          piStackY_24 = (int *)0x404ad7;
          iVar2 = UnhandledExceptionFilter((_EXCEPTION_POINTERS *)(aiStackY_34 + 10));
        }
        else {
          uVar4 = (*DAT_00788010)();
          FUN_004047b8(uVar4,in_stack_0000000c);
          if ((DAT_00775030 == 0) || ((char)PTR_LAB_00408cff_1_0077502c != '\0')) goto LAB_00404adf;
          iVar2 = UnhandledExceptionFilter((_EXCEPTION_POINTERS *)(aiStackY_34 + 10));
        }
        if (iVar2 == 0) {
          return 1;
        }
LAB_00404adf:
        in_stack_00000004[1] = in_stack_00000004[1] | 2;
        uStackY_28 = 0;
        aiStackY_34[1] = 0x404b00;
        aiStackY_34[0] = in_stack_00000008;
        piStackY_2c = in_stack_00000004;
        piStackY_24 = piVar5;
        (*DAT_00788018)();
        iVar2 = aiStackY_34[0];
        aiStackY_34[0] = 0x404b0a;
        piVar5 = (int *)FUN_00407a64();
        aiStackY_34[0] = *piVar5;
        *piVar5 = (int)aiStackY_34;
        *(undefined1 **)(unaff_ESI + 4) = &LAB_00404b2c;
        FUN_004047f4(piStackY_2c);
                    /* WARNING: Could not recover jumptable at 0x00404b29. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        uVar4 = (**(code **)(iVar2 + 4))();
        return uVar4;
      }
      iVar7 = iVar2;
      while( true ) {
        iVar1 = *piVar3;
        if (iVar1 == iVar7) goto LAB_00404a65;
        if (*(int *)(iVar1 + -0x28) == *(int *)(iVar7 + -0x28)) {
          if (**(char **)(iVar1 + -0x2c) == **(char **)(iVar7 + -0x2c)) {
            bVar8 = *(char **)(iVar7 + -0x2c) == (char *)0xffffffff;
            FUN_00403a3c(*(char **)(iVar1 + -0x2c) + 1);
            if (bVar8) goto LAB_00404a65;
          }
        }
        piVar3 = (int *)*piVar5;
        if (*(int **)(iVar7 + -0x24) == (int *)0x0) break;
        iVar7 = **(int **)(iVar7 + -0x24);
      }
      piVar5 = piVar5 + 2;
      iVar6 = iVar6 + -1;
    } while (iVar6 != 0);
  }
  return 1;
}

