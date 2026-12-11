// rea decompile_all
// name: FUN_0040f660
// address: 0x40f660
// body: available
// range: 0x40f660-0x40f717 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x40f716 to 0x40f76e FUN_0040f76e (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0040f660(char *param_1,float10 *param_2,char param_3,int param_4)

{
  char cVar1;
  char cVar2;
  undefined4 uVar3;
  undefined3 uVar6;
  undefined3 extraout_var;
  uint uVar4;
  int iVar5;
  undefined2 extraout_var_00;
  char *extraout_ECX;
  char *extraout_ECX_00;
  char *pcVar7;
  uint uVar8;
  int extraout_EDX;
  int extraout_EDX_00;
  uint uVar9;
  int extraout_EDX_01;
  ushort in_FPUStatusWord;
  ushort uVar10;
  float10 fVar11;
  
  cVar1 = *(char *)(param_4 + 3);
  uVar10 = (in_FPUStatusWord >> 8 & 0x7f) << 8;
  fVar11 = (float10)0;
  FUN_0040f718();
  cVar2 = *param_1;
  if ((cVar2 == '+') || (cVar2 == '-')) {
    param_1 = param_1 + 1;
  }
  uVar3 = FUN_0040f723();
  uVar8 = 0;
  uVar6 = (undefined3)((uint)uVar3 >> 8);
  pcVar7 = extraout_ECX;
  if (*param_1 == cVar1) {
    param_1 = param_1 + 1;
    FUN_0040f723();
    uVar8 = -extraout_EDX;
    pcVar7 = extraout_ECX_00;
    uVar6 = extraout_var;
  }
  if (pcVar7 != param_1) {
    uVar4 = CONCAT31(uVar6,*param_1) & 0xffffffdf;
    uVar9 = uVar8;
    if ((char)uVar4 == 'E') {
      param_1 = param_1 + 1;
      FUN_0040f73f();
      uVar9 = extraout_EDX_00 + uVar8;
      uVar4 = uVar8;
    }
    FUN_0040f718(uVar4,uVar9);
    if (*param_1 == '\0') {
      iVar5 = extraout_EDX_01;
      if (param_3 == '\x01') {
        iVar5 = extraout_EDX_01 + 4;
      }
      thunk_FUN_00403ef4(iVar5);
      if (cVar2 == '-') {
        fVar11 = -fVar11;
      }
      if (param_3 == '\0') {
        *param_2 = fVar11;
      }
      else {
        *(longlong *)param_2 = (longlong)ROUND(fVar11);
      }
      if ((uVar10 & 9) == 0) {
        uVar3 = CONCAT31((int3)(CONCAT22(extraout_var_00,uVar10) >> 8),1);
        goto LAB_0040f70f;
      }
    }
  }
  uVar3 = 0;
LAB_0040f70f:
  FUN_0040f76e(uVar3);
  return;
}

